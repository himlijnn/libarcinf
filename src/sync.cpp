// 资源热更新：启动时在独立线程中解析自身 APK 根目录 sync/，
// 若 sync/songs/songlist 与本地 ASSETS_DIR/songs/songlist 大小不一致，
// 则先将 sync/ 下其余文件全部递归覆盖到 ASSETS_DIR，最后再覆盖 songs/songlist。

#include <cerrno>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <fcntl.h>
#include <jni.h>
#include <pthread.h>
#include <string>
#include <sys/stat.h>
#include <unistd.h>
#include <vector>
#include <zlib.h>

#include "hook.hpp"
#include "offset.hpp"

namespace
{
    constexpr const char *kSyncPrefix = "sync/";
    constexpr size_t kSyncPrefixLen = 5;
    constexpr const char *kSonglistEntry = "sync/songs/songlist";
    constexpr const char *kLocalSonglistPath = ASSETS_DIR "songs/songlist";

    struct ZipEntry
    {
        std::string relPath; // 去掉 "sync/" 前缀后的相对路径
        uint16_t method = 0;
        uint32_t compSize = 0;
        uint32_t uncompSize = 0;
        uint32_t localHeaderOffset = 0;
    };

    static uint16_t readU16(const uint8_t *p)
    {
        return static_cast<uint16_t>(p[0]) | (static_cast<uint16_t>(p[1]) << 8);
    }

    static uint32_t readU32(const uint8_t *p)
    {
        return static_cast<uint32_t>(p[0]) |
               (static_cast<uint32_t>(p[1]) << 8) |
               (static_cast<uint32_t>(p[2]) << 16) |
               (static_cast<uint32_t>(p[3]) << 24);
    }

    static bool readExactAt(int fd, off_t offset, void *buf, size_t size)
    {
        uint8_t *dst = static_cast<uint8_t *>(buf);
        size_t done = 0;
        while (done < size)
        {
            ssize_t n = pread(fd, dst + done, size - done, offset + static_cast<off_t>(done));
            if (n < 0)
            {
                if (errno == EINTR)
                    continue;
                return false;
            }
            if (n == 0)
                return false;
            done += static_cast<size_t>(n);
        }
        return true;
    }

    static bool writeExact(int fd, const void *buf, size_t size)
    {
        const uint8_t *src = static_cast<const uint8_t *>(buf);
        size_t done = 0;
        while (done < size)
        {
            ssize_t n = write(fd, src + done, size - done);
            if (n < 0)
            {
                if (errno == EINTR)
                    continue;
                return false;
            }
            done += static_cast<size_t>(n);
        }
        return true;
    }

    // 校验 ZIP 内相对路径，防止路径穿越（../）、空段、反斜杠、空字节等异常路径。
    static bool isSafeRelPath(const char *name, size_t len)
    {
        if (!name || len == 0)
            return false;
        if (name[0] == '/' || name[len - 1] == '/')
            return false;

        size_t segStart = 0;
        for (size_t i = 0; i <= len; ++i)
        {
            const char c = (i < len) ? name[i] : '/';
            if (c == '\0' || c == '\\')
                return false;
            if (c == '/')
            {
                const size_t segLen = i - segStart;
                if (segLen == 0)
                    return false; // 连续 '//'
                if (segLen == 1 && name[segStart] == '.')
                    return false;
                if (segLen == 2 && name[segStart] == '.' && name[segStart + 1] == '.')
                    return false;
                segStart = i + 1;
            }
        }
        return true;
    }

    static bool ensureDirExists(const char *dirPath)
    {
        if (mkdir(dirPath, 0755) == 0)
            return true;
        if (errno != EEXIST)
            return false;

        struct stat st{};
        return stat(dirPath, &st) == 0 && S_ISDIR(st.st_mode);
    }

    static bool ensureParentDirs(const std::string &filePath)
    {
        if (filePath.empty())
            return false;

        std::string cur;
        cur.reserve(filePath.size());

        for (size_t i = 0; i < filePath.size(); ++i)
        {
            const char c = filePath[i];
            cur.push_back(c);
            if (c == '/' && cur.size() > 1)
            {
                // 去掉末尾 '/' 再 stat/mkdir，避免部分文件系统对尾部斜杠的差异处理
                std::string dir(cur.data(), cur.size() - 1);
                if (!ensureDirExists(dir.c_str()))
                    return false;
            }
        }
        return true;
    }

    static std::string getApkPathViaJni(JavaVM *vm)
    {
        if (!vm)
            return {};

        JNIEnv *env = nullptr;
        bool attached = false;
        const jint getEnvRes = vm->GetEnv(reinterpret_cast<void **>(&env), JNI_VERSION_1_6);
        if (getEnvRes == JNI_EDETACHED)
        {
            if (vm->AttachCurrentThread(&env, nullptr) != JNI_OK || !env)
                return {};
            attached = true;
        }
        else if (getEnvRes != JNI_OK || !env)
        {
            return {};
        }

        std::string result;
        if (env->PushLocalFrame(16) == JNI_OK)
        {
            jclass atCls = env->FindClass("android/app/ActivityThread");
            if (atCls)
            {
                jmethodID curAppMid = env->GetStaticMethodID(
                    atCls, "currentApplication", "()Landroid/app/Application;");
                if (curAppMid)
                {
                    jobject app = env->CallStaticObjectMethod(atCls, curAppMid);
                    if (app)
                    {
                        jclass ctxCls = env->GetObjectClass(app);
                        jmethodID getCodePathMid = ctxCls
                                                       ? env->GetMethodID(ctxCls, "getPackageCodePath", "()Ljava/lang/String;")
                                                       : nullptr;
                        if (getCodePathMid)
                        {
                            auto jPath = static_cast<jstring>(env->CallObjectMethod(app, getCodePathMid));
                            if (jPath)
                            {
                                const char *utf = env->GetStringUTFChars(jPath, nullptr);
                                if (utf)
                                {
                                    result = utf;
                                    env->ReleaseStringUTFChars(jPath, utf);
                                }
                            }
                        }
                    }
                }
            }
            if (env->ExceptionCheck())
                env->ExceptionClear();
            env->PopLocalFrame(nullptr);
        }

        if (attached)
            vm->DetachCurrentThread();

        return result;
    }

    static bool isSystemApkPath(const std::string &path)
    {
        return path.rfind("/system/", 0) == 0 ||
               path.rfind("/apex/", 0) == 0 ||
               path.rfind("/vendor/", 0) == 0 ||
               path.rfind("/product/", 0) == 0 ||
               path.rfind("/system_ext/", 0) == 0;
    }

    static void pushUniqueApk(std::vector<std::string> &out, const std::string &path)
    {
        if (path.empty())
            return;
        for (const auto &existing : out)
        {
            if (existing == path)
                return;
        }
        out.push_back(path);
    }

    static void collectMappedApks(std::vector<std::string> &out)
    {
        FILE *fp = fopen("/proc/self/maps", "r");
        if (!fp)
            return;

        char line[1024];
        while (fgets(line, sizeof(line), fp))
        {
            const char *slash = strchr(line, '/');
            if (!slash)
                continue;

            size_t len = strlen(slash);
            while (len > 0 && (slash[len - 1] == '\n' || slash[len - 1] == '\r'))
                --len;
            if (len < 4 || memcmp(slash + len - 4, ".apk", 4) != 0)
                continue;

            std::string path(slash, len);
            if (!isSystemApkPath(path))
                pushUniqueApk(out, path);
        }
        fclose(fp);
    }

    static bool parseZipSyncEntries(int fd, std::vector<ZipEntry> &entries, size_t &songlistIdx)
    {
        entries.clear();
        songlistIdx = static_cast<size_t>(-1);

        struct stat st{};
        if (fstat(fd, &st) != 0 || st.st_size < 22)
            return false;

        const off_t fileSize = st.st_size;
        const size_t tailSize = static_cast<size_t>(fileSize > 65558 ? 65558 : fileSize);
        const off_t tailOff = fileSize - static_cast<off_t>(tailSize);

        std::vector<uint8_t> tail(tailSize);
        if (!readExactAt(fd, tailOff, tail.data(), tailSize))
            return false;

        size_t eocdPos = static_cast<size_t>(-1);
        for (size_t i = tailSize - 22 + 1; i-- > 0;)
        {
            if (tail[i] == 0x50 && tail[i + 1] == 0x4B && tail[i + 2] == 0x05 && tail[i + 3] == 0x06)
            {
                const uint16_t commentLen = readU16(&tail[i + 20]);
                if (i + 22 + commentLen == tailSize)
                {
                    eocdPos = i;
                    break;
                }
            }
        }
        if (eocdPos == static_cast<size_t>(-1))
            return false;

        const uint32_t cdSize = readU32(&tail[eocdPos + 12]);
        const uint32_t cdOffset = readU32(&tail[eocdPos + 16]);
        if (cdSize == 0 || static_cast<off_t>(cdOffset) + static_cast<off_t>(cdSize) > fileSize)
            return false;

        std::vector<uint8_t> cd(cdSize);
        if (!readExactAt(fd, static_cast<off_t>(cdOffset), cd.data(), cdSize))
            return false;

        size_t pos = 0;
        while (pos + 46 <= cdSize)
        {
            if (readU32(&cd[pos]) != 0x02014B50u)
                break;

            const uint16_t method = readU16(&cd[pos + 10]);
            const uint32_t compSize = readU32(&cd[pos + 20]);
            const uint32_t uncompSize = readU32(&cd[pos + 24]);
            const uint16_t nameLen = readU16(&cd[pos + 28]);
            const uint16_t extraLen = readU16(&cd[pos + 30]);
            const uint16_t commentLen = readU16(&cd[pos + 32]);
            const uint32_t localOffset = readU32(&cd[pos + 42]);

            const size_t nextPos = pos + 46 + nameLen + extraLen + commentLen;
            if (nextPos > cdSize)
                break;

            const char *name = reinterpret_cast<const char *>(&cd[pos + 46]);
            if (nameLen > kSyncPrefixLen && memcmp(name, kSyncPrefix, kSyncPrefixLen) == 0)
            {
                const char *rel = name + kSyncPrefixLen;
                const size_t relLen = nameLen - kSyncPrefixLen;
                if (isSafeRelPath(rel, relLen))
                {
                    ZipEntry entry;
                    entry.relPath.assign(rel, relLen);
                    entry.method = method;
                    entry.compSize = compSize;
                    entry.uncompSize = uncompSize;
                    entry.localHeaderOffset = localOffset;

                    if (nameLen == strlen(kSonglistEntry) &&
                        memcmp(name, kSonglistEntry, nameLen) == 0)
                    {
                        songlistIdx = entries.size();
                    }
                    entries.push_back(entry);
                }
            }

            pos = nextPos;
        }

        return songlistIdx != static_cast<size_t>(-1);
    }

    static bool extractZipEntry(int apkFd, off_t apkSize, const ZipEntry &entry)
    {
        if (static_cast<off_t>(entry.localHeaderOffset) + 30 > apkSize)
            return false;

        uint8_t lfh[30];
        if (!readExactAt(apkFd, static_cast<off_t>(entry.localHeaderOffset), lfh, sizeof(lfh)))
            return false;
        if (readU32(lfh) != 0x04034B50u)
            return false;

        const uint16_t lfhNameLen = readU16(&lfh[26]);
        const uint16_t lfhExtraLen = readU16(&lfh[28]);
        const off_t dataOffset = static_cast<off_t>(entry.localHeaderOffset) + 30 + lfhNameLen + lfhExtraLen;
        if (dataOffset + static_cast<off_t>(entry.compSize) > apkSize)
            return false;

        const std::string targetPath = std::string(ASSETS_DIR) + entry.relPath;
        if (!ensureParentDirs(targetPath))
            return false;

        // 若目标路径恰好是一个同名目录，先安全跳过避免 rename 失败
        struct stat targetSt{};
        if (stat(targetPath.c_str(), &targetSt) == 0 && S_ISDIR(targetSt.st_mode))
            return false;

        const std::string tmpPath = targetPath + ".tmp";
        int outFd = open(tmpPath.c_str(), O_WRONLY | O_CREAT | O_TRUNC, 0644);
        if (outFd < 0)
            return false;

        constexpr size_t kBufSize = 65536;
        std::vector<uint8_t> inBuf(kBufSize);
        bool ok = false;

        if (entry.method == 0)
        {
            ok = true;
            uint32_t left = entry.compSize;
            off_t curOff = dataOffset;
            while (left > 0)
            {
                const size_t chunk = left > kBufSize ? kBufSize : left;
                if (!readExactAt(apkFd, curOff, inBuf.data(), chunk) ||
                    !writeExact(outFd, inBuf.data(), chunk))
                {
                    ok = false;
                    break;
                }
                curOff += static_cast<off_t>(chunk);
                left -= static_cast<uint32_t>(chunk);
            }
        }
        else if (entry.method == 8)
        {
            std::vector<uint8_t> outBuf(kBufSize);
            z_stream zs{};
            if (inflateInit2(&zs, -MAX_WBITS) == Z_OK)
            {
                ok = true;
                uint32_t left = entry.compSize;
                off_t curOff = dataOffset;
                int zret = Z_OK;

                while (left > 0 && zret != Z_STREAM_END)
                {
                    const size_t chunk = left > kBufSize ? kBufSize : left;
                    if (!readExactAt(apkFd, curOff, inBuf.data(), chunk))
                    {
                        ok = false;
                        break;
                    }
                    curOff += static_cast<off_t>(chunk);
                    left -= static_cast<uint32_t>(chunk);

                    zs.next_in = inBuf.data();
                    zs.avail_in = static_cast<uInt>(chunk);

                    do
                    {
                        zs.next_out = outBuf.data();
                        zs.avail_out = static_cast<uInt>(kBufSize);
                        zret = inflate(&zs, Z_NO_FLUSH);
                        if (zret != Z_OK && zret != Z_STREAM_END)
                        {
                            ok = false;
                            break;
                        }
                        const size_t have = kBufSize - zs.avail_out;
                        if (have > 0 && !writeExact(outFd, outBuf.data(), have))
                        {
                            ok = false;
                            break;
                        }
                    } while (zs.avail_out == 0 && ok);

                    if (!ok)
                        break;
                }

                if (ok && zret != Z_STREAM_END)
                    ok = false;

                inflateEnd(&zs);
            }
        }

        close(outFd);

        if (!ok)
        {
            unlink(tmpPath.c_str());
            return false;
        }

        if (rename(tmpPath.c_str(), targetPath.c_str()) != 0)
        {
            unlink(tmpPath.c_str());
            return false;
        }
        return true;
    }

    static void *syncWorker(void *arg)
    {
        JavaVM *vm = static_cast<JavaVM *>(arg);

        std::vector<std::string> apks;
        // 1. 优先通过 JNI getPackageCodePath() 拿 APK 路径（兼容模拟器/虚拟机）
        pushUniqueApk(apks, getApkPathViaJni(vm));
        // 2. 兜底扫描 /proc/self/maps（兼容 split APK 等场景）
        collectMappedApks(apks);

        for (const auto &apkPath : apks)
        {
            const int fd = open(apkPath.c_str(), O_RDONLY);
            if (fd < 0)
                continue;

            struct stat apkSt{};
            if (fstat(fd, &apkSt) != 0)
            {
                close(fd);
                continue;
            }

            std::vector<ZipEntry> entries;
            size_t songlistIdx = static_cast<size_t>(-1);
            const bool hasSync = parseZipSyncEntries(fd, entries, songlistIdx);
            if (!hasSync)
            {
                close(fd);
                continue;
            }

            struct stat localSt{};
            const bool sameSize =
                (stat(kLocalSonglistPath, &localSt) == 0) &&
                S_ISREG(localSt.st_mode) &&
                (localSt.st_size >= 0) &&
                (static_cast<uint64_t>(localSt.st_size) == entries[songlistIdx].uncompSize);

            if (!sameSize)
            {
                // 先覆盖除 songlist 外的全部文件，全部成功后再最后覆盖 songlist 作为提交点
                bool allOthersOk = true;
                for (size_t i = 0; i < entries.size(); ++i)
                {
                    if (i == songlistIdx)
                        continue;
                    if (!extractZipEntry(fd, apkSt.st_size, entries[i]))
                        allOthersOk = false;
                }
                if (allOthersOk)
                    (void)extractZipEntry(fd, apkSt.st_size, entries[songlistIdx]);
            }

            close(fd);
            break;
        }

        return nullptr;
    }
} // namespace

void startSyncAssets(JavaVM *vm)
{
    pthread_t tid{};
    if (pthread_create(&tid, nullptr, &syncWorker, vm) == 0)
        pthread_detach(tid);
}
