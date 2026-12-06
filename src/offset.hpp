#pragma once
#include <cstdint>

// 7.3.0c

/* 编译选项 */

#define enableSecurityHook true
#define enableKonzetsuSecurityHook true

/* 常用字符串 */

#define TARGET "libcocos2dcpp.so"
#define ASSETS_DIR "/sdcard/arcinf/assets/"
#define PACKAGE_NAME "moe.inf.arc"
#define CHAR101USERNAME " " // 101 号角色技能显示的用户名

/* 基础功能 */

#define OFF_PATH_TRAMP 0xDB4440

/* 明日方舟 intro */

#define OFF_BuildDiskPath 0x103DB78
#define OFF_FileUtilsInstance 0xF9AD6C // FileUtils::getInstance()

/* 角色与技能 */

#define OFF_StringCtor 0x171F9E4
#define OFF_FileNameCtor 0x108DD7C
#define OFF_RefAdd 0x13B75B0

#define OFF_Init 0x960EE0
#define OFF_OnlineSkill 0xF8CD64

#define OFF_RenderCharUI 0x18079B4
#define OFF_AwakenCheck 0xBB1138
#define OFF_RefreshCharState 0x184D740
#define OFF_ModifyCharState 0x14121D8

#define OFF_AWAKEN_CALL 0x141223C
#define OFF_AWAKEN_CALLER 0xAD6140

#define OFF_CHAR101USERNAME_ADD 0x109AE88

/* SharedPreferences */

#define OFF_UserDefaultSetString 0x1241248
#define OFF_UserDefaultGetString 0x1560648
#define OFF_UserDefaultSetBool 0xD161B0
#define OFF_UserDefaultGetBool 0xF949A8

/* 设置界面 */

// Stamina Notification 行（→ autoPlay）
#define OFF_SET_AUTOPLAY_TBZ_BYTE 0x159C844
#define OFF_SET_AUTOPLAY_TBZ_VIRT 0x159C850
#define OFF_SET_AUTOPLAY_OFFLINE 0x159C958 // Unavailable Offline 分支
#define OFF_SET_AUTOPLAY_GET 0x9ACD24      // 读 staminaNotification（cfg[0x11]）
#define OFF_SET_AUTOPLAY_TAP 0x1024250     // 原实现走网络提交

// Show Potential 行（→ showPotential）
#define OFF_SET_PTT_TBZ_BYTE 0x159C45C
#define OFF_SET_PTT_TBZ_VIRT 0x159C468
#define OFF_SET_PTT_OFFLINE 0x159C570 // Unavailable Offline 分支
#define OFF_SET_PTT_GET 0x19BF1E8     // 读 showPotential（cfg[0x10]）
#define OFF_SET_PTT_TAP 0x18FB798     // 原实现走网络提交

// SettingsDialog（Challenge 分类与选项行构造）
#define OFF_SettingsDialog_createMainContentBase 0x159BFB4
#define OFF_SettingsDialog_addCategoryHeader 0x99BE58
#define OFF_SettingsOptionRow_create 0xF2F6A8
#define OFF_SettingsGroup_create 0x13DAF84
#define OFF_ListView_pushBackCustomItem 0xA14348
#define OFF_I18n 0x1A8458C

/* Konzetsu Challenge */

#define OFF_Konzetsu_ObscurePath 0x1633B50                  // bl #0x149c80c (challenge == 1)
#define OFF_LogicChart_setupNotesFromParsed_Warp 0x1765A1C  // bl #0x149c80c (challenge == 2)
#define OFF_LogicChart_setupNotesFromParsed_Bound 0x1766698 // mov w26, w0 (challenge == 3)

/* Credits */

#define OFF_CREDITS_LINE 0xA990B4
#define OFF_CREATE_UI_NODE 0x1747484

/* 存档 */

#define OFF_SEC_NOTSAVED_SET 0xBE2D2C

/* 自动游玩 */

#define OFF_AP_SCAN 0xE094D4
#define OFF_AP_SKIP_NOTE 0xE09564
#define OFF_AP_MISS_NOTE 0xE09AD8
#define OFF_AP_SKIP_ARC_CHILD 0xE099FC
#define OFF_AP_MISS_ARC_CHILD 0xE09A88
#define OFF_AP_HIT_FN 0x18B2904
#define OFF_AP_MISS_HANDLER 0x18B5FFC
#define OFF_AP_WINDOW_NOTE 0xE09AC4
#define OFF_AP_WINDOW_ARCTAP 0xE09A74
#define OFF_AP_WINDOW_TAP 0xE099BC

#define OFF_AP_VT_ARC 0x1B26E38
#define OFF_AP_VT_HOLD 0x1BEC038

/* 潜力值 */

#define OFF_RatingPanel 0x155E1AC
#define OFF_OfflineResult 0x1653770

/* 潜力值动画系统 */

#define OFF_NodeUpdateTree 0xC5491C         // 结算动画：加载 csb 后必须更新一遍节点树
#define OFF_LabelSetString 0x15187A0        // Label setString(node, std::string*)
#define OFF_LabelSetColor 0x148F23C         // setColor(node, Color4B*, flag)
#define OFF_MakeFadeIn 0x17591FC            // FadeIn(float sec)：目标 opacity 写死 255
#define OFF_MakeMoveBy 0x9D5948             // MoveBy::create(const Vec2*, float)
#define OFF_WrapAction 0x12AB874            // 动作包装（把 MoveBy 包成可参与 Spawn）
#define OFF_SpawnCreate 0xCE07E4            // Spawn::create(FiniteTimeAction*, ...)
#define OFF_GetVisibleSize 0xE649F4         // getVisibleSize —— ABI 是 void f(Size *sret /*x8*/)，必须用 naked 垫片
#define OFF_TopBarInit 0xC80A3C             // TopBar::init(std::string, bool, bool, TopBarDelegate*, bool)：x0 = TopBar 实例
#define OFF_UserCellAnimateRating 0x1356220 // UserCell::animateRatingUpdate(int)：淡出 → 重跑 setupRating → 淡入

/* Cocos Node 虚表槽（字节偏移） */
#define OFF_VT_SET_POSITION 0x98
#define OFF_VT_SET_SCALE 0x80
#define OFF_VT_SET_VISIBLE 0x150
#define OFF_VT_ADD_CHILD_NAMED 0x200
#define OFF_VT_GET_CHILD 0x210
#define OFF_VT_GET_CONTENT_SIZE 0x148
#define OFF_VT_RUN_ACTION 0x388
#define OFF_VT_SET_OPACITY 0x470
#define OFF_VT_SET_CASCADE_OPACITY 0x488
#define OFF_VT_SET_TEXTURE 0x518

/* 曲目预览覆盖 */

#define OFF_PlaySongPreview 0x8C4C08

struct PreviewOverride
{
    const char *songId;
    uint8_t ratingClass;
    uint32_t audioPreview;
    uint32_t audioPreviewEnd;
};

inline constexpr PreviewOverride kPreviewOverrides[] = {
    {"axiumcrisis", 3, 45880, 68470},
    {"dropdead", 3, 20080, 38440},
    {"ignotus", 3, 82940, 103050},
    {"pragmatism", 3, 115860, 133790},
    {"redandblue", 3, 94500, 112500},
    {"singularity", 3, 87770, 106970},
    {"viciousheroism", 3, 16820, 36310},
};

/* 定数表 */

struct SongConstant
{
    const char *songId;
    uint8_t pst, prs, ftr, byd, etr; // 0 ~ 255
};

inline constexpr SongConstant kSongConstants[] = {
    {"abstrusedilemma", 55, 89, 113, 0, 0},
    {"acheron", 35, 75, 97, 0, 0},
    {"acidgod", 45, 78, 99, 0, 109},
    {"aegleseeker", 55, 91, 112, 0, 0},
    {"aethercrest", 60, 89, 106, 0, 115},
    {"aidrew", 35, 65, 98, 0, 0},
    {"aishite", 35, 65, 87, 0, 105},
    {"aiueoon", 35, 65, 94, 0, 0},
    {"akinokagerou", 35, 70, 98, 0, 0},
    {"alephzero", 55, 88, 105, 0, 0},
    {"alexandrite", 45, 75, 100, 0, 0},
    {"alicealamode", 25, 65, 92, 0, 0},
    {"alicessuitcase", 35, 60, 91, 0, 0},
    {"alive", 45, 78, 102, 0, 0},
    {"aloneandlorn", 30, 65, 96, 0, 0},
    {"altair", 25, 60, 85, 0, 0},
    {"altale", 25, 55, 98, 100, 0},
    {"alterale", 30, 60, 97, 0, 0},
    {"alterego", 65, 92, 105, 0, 113},
    {"altergate", 55, 87, 107, 0, 0},
    {"altersist", 25, 60, 84, 0, 98},
    {"amazingmightyyyy", 45, 78, 107, 0, 0},
    {"amekagura", 40, 75, 99, 0, 0},
    {"amygdata", 40, 75, 97, 0, 0},
    {"andorxor", 45, 78, 99, 0, 108},
    {"andrevivemelody", 55, 85, 109, 0, 0},
    {"angelsboundary", 50, 85, 102, 0, 0},
    {"anokumene", 25, 65, 92, 99, 0},
    {"antagonism", 45, 78, 99, 0, 0},
    {"antithese", 20, 50, 88, 96, 0},
    {"aprilshowers", 20, 55, 86, 0, 0},
    {"arcahv", 45, 78, 99, 0, 0},
    {"arcanaeden", 55, 87, 105, 116, 0},
    {"arghena", 75, 96, 113, 0, 0},
    {"ascent", 30, 60, 98, 0, 0},
    {"asgore", 45, 75, 88, 0, 102},
    {"ashenboundary", 45, 78, 99, 0, 0},
    {"astralexe", 30, 60, 95, 0, 0},
    {"astralquant", 50, 81, 106, 0, 0},
    {"astraltale", 45, 70, 96, 0, 0},
    {"astrawalkthrough", 45, 78, 99, 0, 0},
    {"aterlbus", 40, 75, 102, 0, 0},
    {"attraqtia", 40, 83, 106, 0, 0},
    {"aurgelmir", 45, 85, 105, 0, 0},
    {"auxesia", 35, 65, 93, 0, 0},
    {"avantraze", 35, 65, 96, 0, 0},
    {"avril", 30, 60, 83, 0, 0},
    {"awakening", 25, 55, 75, 0, 87},
    {"awakeninruins", 35, 75, 97, 0, 0},
    {"axiumcrisis", 55, 85, 106, 113, 0},
    {"azalea", 40, 70, 94, 0, 100},
    {"babaroque", 30, 65, 85, 0, 0},
    {"backtobasics", 50, 87, 106, 0, 0},
    {"badtek", 40, 70, 97, 0, 0},
    {"balor", 35, 75, 95, 0, 101},
    {"bassline", 30, 65, 93, 0, 0},
    {"battlenoone", 35, 65, 97, 0, 0},
    {"bbkkbkk", 45, 70, 97, 0, 0},
    {"beautifuldreamer", 40, 78, 99, 0, 0},
    {"besideyou", 25, 60, 87, 0, 0},
    {"bethere", 40, 75, 94, 105, 0},
    {"blacklotus", 30, 65, 97, 0, 0},
    {"blackmind", 50, 80, 108, 0, 0},
    {"blackmirror", 35, 65, 86, 0, 97},
    {"blackterritory", 30, 75, 98, 0, 0},
    {"blaster", 40, 70, 93, 0, 0},
    {"blazingair", 35, 65, 89, 0, 101},
    {"blockedlibrary", 35, 65, 93, 0, 0},
    {"blossoms", 10, 40, 70, 0, 0},
    {"blrink", 35, 78, 97, 0, 0},
    {"bluecomet", 35, 50, 82, 0, 0},
    {"bluerose", 20, 60, 91, 0, 0},
    {"blythe", 30, 75, 94, 0, 105},
    {"bookmaker", 45, 65, 83, 100, 0},
    {"brandnewworld", 20, 40, 78, 0, 0},
    {"breachoffaith", 55, 84, 103, 109, 0},
    {"breakbreak", 35, 65, 88, 0, 103},
    {"buchigireberserker", 50, 86, 108, 0, 0},
    {"bulletwaiting", 25, 45, 81, 0, 0},
    {"callimakarma", 35, 75, 98, 0, 0},
    {"callmyname", 35, 60, 87, 0, 0},
    {"capella", 45, 78, 102, 0, 0},
    {"caramelpop", 25, 55, 81, 0, 91},
    {"carminescythe", 40, 78, 96, 0, 0},
    {"cataclysmcry", 65, 88, 106, 118, 0},
    {"chaintonite", 40, 65, 86, 0, 99},
    {"chaos", 55, 75, 109, 0, 0},
    {"chaosblast", 45, 78, 96, 0, 105},
    {"chateaudecartes", 45, 78, 94, 0, 103},
    {"chelsea", 30, 60, 89, 0, 0},
    {"chromafill", 40, 70, 100, 0, 0},
    {"chronicle", 50, 89, 105, 0, 0},
    {"chronologia", 45, 78, 98, 0, 108},
    {"chronostasis", 35, 75, 89, 0, 0},
    {"climax", 45, 78, 104, 0, 0},
    {"clotho", 20, 50, 78, 0, 88},
    {"coastalhighway", 30, 60, 91, 0, 0},
    {"cocorocosmetic", 30, 70, 92, 0, 0},
    {"codeoblivion", 55, 83, 99, 0, 109},
    {"conflict", 45, 75, 102, 0, 0},
    {"corpssansorganes", 45, 78, 106, 0, 0},
    {"corruption", 30, 65, 98, 0, 0},
    {"cosmica", 25, 50, 88, 0, 0},
    {"cosmogyral", 25, 55, 86, 0, 98},
    {"cosmopop", 25, 60, 88, 0, 0},
    {"crimsonquartz", 30, 60, 88, 0, 98},
    {"crimsonthrone", 40, 80, 106, 0, 0},
    {"crossover", 40, 65, 94, 0, 0},
    {"crosssoul", 40, 70, 94, 0, 0},
    {"cryogenic", 50, 75, 92, 0, 101},
    {"crystalgravity", 35, 65, 94, 0, 0},
    {"csqn", 40, 75, 96, 0, 103},
    {"cyaegha", 55, 84, 107, 0, 0},
    {"cyanine", 40, 78, 106, 0, 0},
    {"cyberneciacatharsis", 40, 70, 95, 98, 0},
    {"cycles", 20, 50, 88, 0, 0},
    {"daat", 55, 84, 109, 0, 0},
    {"dandelion", 25, 60, 85, 0, 0},
    {"dantalion", 50, 82, 108, 0, 0},
    {"darakunosono", 20, 70, 95, 0, 0},
    {"dataerror", 30, 70, 95, 0, 0},
    {"dazzlehop", 35, 65, 97, 0, 0},
    {"ddd", 25, 65, 85, 0, 0},
    {"deathbyglamour", 25, 50, 78, 0, 94},
    {"defection", 35, 65, 98, 0, 0},
    {"deinosphainein", 75, 96, 109, 120, 0},
    {"dematerialized", 15, 45, 75, 0, 83},
    {"dement", 35, 60, 78, 99, 0},
    {"desertrealm", 45, 85, 106, 0, 0},
    {"designant", 75, 96, 109, 119, 0},
    {"desive", 50, 80, 99, 0, 108},
    {"devillicsphere", 40, 78, 99, 0, 0},
    {"dialnote", 30, 60, 88, 0, 0},
    {"diein", 50, 83, 103, 0, 111},
    {"diesirae", 45, 75, 95, 0, 106},
    {"diode", 25, 55, 81, 0, 0},
    {"disintegration", 40, 65, 83, 0, 98},
    {"distortedfate", 45, 78, 96, 0, 108},
    {"distortionhuman", 30, 65, 99, 0, 0},
    {"divinelight", 45, 78, 108, 0, 0},
    {"dontdie", 35, 70, 94, 0, 101},
    {"dontfightmusic", 45, 78, 93, 0, 107},
    {"dottodot", 30, 60, 83, 0, 0},
    {"dreadarea", 55, 83, 103, 114, 0},
    {"dreadnought", 40, 70, 97, 0, 0},
    {"dreamgoeson", 15, 50, 78, 0, 0},
    {"dreaminattraction", 45, 70, 94, 0, 0},
    {"drg", 35, 70, 94, 0, 0},
    {"dropdead", 15, 95, 91, 105, 0},
    {"dualdependency", 45, 78, 95, 0, 104},
    {"dualdoom", 35, 65, 89, 0, 103},
    {"dullblade", 45, 80, 105, 0, 0},
    {"dxfullmetal", 30, 60, 97, 0, 0},
    {"dynitikos", 40, 75, 95, 0, 0},
    {"eccentrictale", 20, 55, 84, 99, 0},
    {"edenwacca", 45, 82, 105, 0, 0},
    {"egoeimi", 55, 86, 105, 0, 0},
    {"eightem", 45, 78, 95, 0, 103},
    {"einherjar", 40, 70, 98, 109, 0},
    {"ember", 50, 81, 99, 0, 0},
    {"empireofwinter", 35, 65, 91, 0, 0},
    {"enchantedlove", 20, 45, 86, 0, 0},
    {"endmoonlight", 30, 55, 95, 0, 0},
    {"energysynergymatrix", 35, 70, 96, 103, 0},
    {"epicurus", 25, 55, 75, 0, 88},
    {"epitaxy", 30, 60, 86, 0, 96},
    {"equilibrium", 35, 65, 94, 0, 0},
    {"espebranch", 35, 60, 96, 0, 0},
    {"essenceoftwilight", 45, 70, 91, 0, 0},
    {"eternitybreak", 35, 75, 96, 0, 104},
    {"etherdrive", 35, 65, 88, 0, 103},
    {"etherstrike", 55, 83, 103, 0, 0},
    {"eveninginscarlet", 40, 70, 95, 0, 0},
    {"evoltex", 20, 70, 89, 0, 0},
    {"extradimensional", 65, 88, 106, 0, 113},
    {"factorder", 25, 65, 86, 0, 96},
    {"fadingsky", 35, 65, 85, 0, 98},
    {"faintlight", 30, 60, 91, 0, 0},
    {"fairytale", 10, 35, 70, 95, 0},
    {"fallensquare", 30, 75, 97, 0, 0},
    {"fantasy", 30, 70, 94, 0, 0},
    {"farawaylight", 45, 78, 98, 0, 0},
    {"fatality", 45, 78, 95, 0, 104},
    {"feelssoright", 35, 65, 93, 0, 0},
    {"felis", 40, 75, 104, 0, 0},
    {"felys", 30, 65, 95, 0, 0},
    {"filament", 45, 78, 97, 0, 0},
    {"finalstep", 35, 65, 94, 0, 0},
    {"firstsnow", 25, 45, 78, 0, 0},
    {"flashback", 20, 50, 89, 0, 0},
    {"flexidefine", 20, 60, 99, 0, 0},
    {"floatingworld", 30, 70, 93, 0, 0},
    {"fluffyflash", 35, 65, 98, 0, 0},
    {"flyburg", 30, 60, 90, 0, 0},
    {"fractureray", 60, 95, 111, 0, 0},
    {"freefall", 40, 70, 86, 98, 0},
    {"freemyself", 45, 75, 100, 0, 0},
    {"furetemitai", 25, 60, 84, 0, 94},
    {"galacticlove", 30, 65, 90, 0, 0},
    {"galaxyfriends", 35, 60, 99, 0, 0},
    {"garakuta", 45, 65, 104, 0, 0},
    {"gekka", 40, 65, 86, 0, 0},
    {"genesis", 20, 55, 82, 0, 0},
    {"genesischunithm", 40, 70, 98, 0, 0},
    {"gengaozo", 40, 81, 101, 0, 0},
    {"genocider", 45, 89, 108, 0, 0},
    {"gensounosatellite", 25, 65, 87, 0, 101},
    {"gimmedablood", 35, 75, 105, 0, 0},
    {"gimmick", 25, 65, 95, 0, 0},
    {"givemeanightmare", 35, 55, 89, 0, 0},
    {"gloryroad", 45, 70, 105, 0, 0},
    {"glow", 40, 75, 93, 0, 0},
    {"goldenslaughterer", 40, 65, 97, 0, 0},
    {"goodbyemerry", 45, 75, 106, 0, 0},
    {"goodrage", 45, 78, 93, 0, 102},
    {"goodtek", 40, 65, 93, 98, 0},
    {"gothiveofra", 30, 65, 98, 0, 0},
    {"gou", 55, 85, 109, 0, 0},
    {"grandspell", 45, 84, 102, 0, 0},
    {"grievouslady", 65, 93, 111, 0, 0},
    {"grimheart", 25, 50, 87, 0, 0},
    {"guardina", 40, 80, 104, 0, 0},
    {"hailstone", 35, 70, 97, 0, 0},
    {"halcyon", 55, 82, 105, 0, 0},
    {"hallofmirrors", 30, 55, 82, 0, 0},
    {"harutopia", 10, 45, 85, 0, 0},
    {"hascome", 40, 75, 92, 0, 101},
    {"headbonkache", 40, 70, 94, 0, 0},
    {"hearditsaid", 35, 60, 81, 0, 0},
    {"heartache", 15, 45, 75, 0, 87},
    {"heartjackin", 30, 55, 97, 0, 0},
    {"heavenlycaress", 35, 75, 98, 109, 0},
    {"heavensdoor", 45, 75, 99, 108, 0},
    {"hellohell", 25, 50, 75, 0, 93},
    {"hiirogekka", 35, 65, 103, 0, 0},
    {"hikari", 25, 60, 81, 0, 0},
    {"hivemind", 40, 86, 100, 0, 0},
    {"hotarubinoyuki", 35, 70, 97, 0, 0},
    {"hybris", 45, 78, 98, 0, 0},
    {"hypervision", 45, 75, 98, 0, 0},
    {"hypnotize", 35, 70, 89, 0, 99},
    {"ichirin", 25, 65, 95, 0, 0},
    {"iconoclast", 40, 70, 91, 0, 0},
    {"ifi", 55, 92, 111, 0, 0},
    {"ignition", 35, 60, 98, 0, 0},
    {"ignotus", 35, 65, 93, 99, 0},
    {"ii", 50, 89, 108, 0, 0},
    {"ikazuchi", 35, 75, 103, 0, 0},
    {"impact", 35, 78, 96, 104, 0},
    {"impurebird", 20, 55, 94, 0, 0},
    {"incarnator", 35, 65, 89, 0, 104},
    {"incompleteone", 35, 75, 88, 0, 99},
    {"infinitedim", 25, 60, 86, 0, 101},
    {"infinitestrife", 40, 75, 99, 109, 0},
    {"infinity", 45, 78, 106, 0, 0},
    {"infinityheaven", 15, 55, 78, 96, 0},
    {"init", 40, 75, 98, 0, 0},
    {"inkarusi", 20, 40, 78, 94, 0},
    {"innocence", 30, 65, 85, 0, 97},
    {"internetoverdose", 30, 65, 84, 0, 0},
    {"internetyamero", 45, 78, 100, 0, 0},
    {"invain", 35, 65, 95, 0, 0},
    {"invertedworld", 30, 70, 95, 0, 107},
    {"ionostream", 35, 60, 87, 0, 97},
    {"iwantyou", 30, 55, 83, 0, 94},
    {"izana", 50, 83, 103, 0, 0},
    {"jingle", 25, 55, 78, 0, 95},
    {"journey", 30, 60, 91, 0, 0},
    {"judgement", 55, 86, 105, 0, 0},
    {"jump", 40, 60, 90, 0, 0},
    {"kamippoi", 35, 70, 93, 0, 100},
    {"kanagawa", 10, 55, 90, 98, 0},
    {"kissinglucifer", 45, 78, 104, 0, 0},
    {"kokoro", 10, 50, 96, 0, 0},
    {"kyogenkigo", 35, 65, 93, 99, 0},
    {"kyorenromance", 40, 78, 107, 0, 0},
    {"ladymadestar", 25, 65, 84, 0, 92},
    {"lamentrain", 65, 88, 106, 114, 0},
    {"lamia", 50, 85, 110, 0, 0},
    {"lapis", 20, 60, 94, 0, 0},
    {"laqryma", 35, 65, 91, 100, 0},
    {"last", 40, 70, 90, 96, 0},
    {"lastcelebration", 35, 65, 104, 0, 0},
    {"lastendconductor", 35, 75, 94, 102, 0},
    {"lasteternity", 0, 0, 0, 97, 0},
    {"lastgoodbye", 25, 65, 82, 0, 97},
    {"lavie", 35, 60, 88, 0, 99},
    {"lawlesspoint", 30, 60, 90, 0, 0},
    {"lazyaddiction", 25, 60, 96, 0, 0},
    {"leaveallbehind", 20, 55, 92, 0, 0},
    {"lethaeus", 35, 65, 97, 0, 0},
    {"lethalvoltage", 45, 78, 104, 0, 0},
    {"letsrock", 30, 70, 97, 0, 0},
    {"letyoudivermx", 30, 65, 94, 0, 0},
    {"liar", 45, 78, 100, 0, 0},
    {"libertas", 35, 55, 92, 105, 0},
    {"lifeispiano", 35, 60, 91, 0, 0},
    {"liftoff", 30, 65, 82, 0, 98},
    {"lightmyway", 45, 75, 98, 0, 0},
    {"lightningscrew", 45, 78, 105, 0, 0},
    {"lightsofmuse", 25, 60, 89, 0, 0},
    {"lilly", 50, 84, 99, 0, 108},
    {"linearaccelerator", 25, 65, 98, 0, 0},
    {"livefastdieyoung", 45, 85, 106, 0, 0},
    {"logos", 40, 78, 102, 0, 0},
    {"loschen", 35, 70, 102, 0, 0},
    {"lostcivilization", 40, 70, 92, 98, 0},
    {"lostdesire", 40, 78, 98, 0, 0},
    {"lostemotion", 35, 70, 93, 0, 0},
    {"lostintheabyss", 35, 65, 97, 0, 0},
    {"lovelessdress", 35, 65, 97, 0, 0},
    {"lucidtraveler", 45, 89, 105, 0, 0},
    {"lucifer", 35, 55, 82, 0, 0},
    {"lumia", 25, 55, 84, 95, 0},
    {"lunarossa", 30, 60, 97, 0, 0},
    {"macromod", 40, 78, 98, 0, 0},
    {"magnolia", 45, 78, 102, 0, 0},
    {"mahoroba", 30, 65, 95, 0, 0},
    {"maliciousmischance", 40, 78, 102, 0, 0},
    {"manicjeer", 40, 78, 106, 0, 0},
    {"mantis", 30, 70, 94, 0, 0},
    {"marenyx", 45, 78, 95, 0, 108},
    {"mask", 45, 80, 99, 0, 0},
    {"masqueradelegion", 35, 65, 100, 0, 0},
    {"matenrou", 35, 65, 98, 0, 0},
    {"maxrage", 35, 65, 99, 0, 0},
    {"mazenine", 30, 35, 89, 0, 0},
    {"mazymetroplex", 30, 78, 98, 0, 0},
    {"medusa", 45, 70, 101, 0, 0},
    {"megalovania", 45, 75, 95, 0, 105},
    {"megalovaniarmx", 55, 84, 98, 0, 109},
    {"melodyoflove", 35, 75, 96, 0, 0},
    {"meltyrhapsody", 35, 75, 96, 0, 104},
    {"memoryfactory", 25, 55, 89, 0, 0},
    {"memoryforest", 35, 60, 98, 0, 0},
    {"merlin", 30, 55, 89, 94, 0},
    {"metallicpunisher", 30, 70, 103, 0, 0},
    {"metamysteria", 50, 78, 108, 0, 0},
    {"miles", 35, 65, 82, 0, 98},
    {"mirinae", 45, 83, 104, 0, 0},
    {"mirrorrmx", 40, 70, 99, 0, 0},
    {"mirzam", 40, 75, 99, 0, 0},
    {"missyou", 20, 55, 84, 0, 0},
    {"mod", 35, 65, 94, 0, 0},
    {"modelista", 35, 75, 99, 0, 0},
    {"monochromeprincess", 45, 78, 97, 0, 0},
    {"moonheart", 25, 55, 84, 97, 0},
    {"moonlightofsandcastle", 15, 50, 78, 0, 0},
    {"morningloom", 30, 65, 88, 0, 98},
    {"mu", 35, 75, 97, 0, 0},
    {"mukishitsu", 40, 65, 94, 0, 0},
    {"mvurbd", 45, 78, 106, 0, 0},
    {"mylifeismine", 25, 55, 88, 0, 101},
    {"namelesspassion", 30, 70, 98, 0, 0},
    {"nekonote", 30, 60, 92, 0, 0},
    {"neokosmo", 40, 78, 97, 0, 0},
    {"neowings", 40, 75, 102, 0, 0},
    {"newyorkbackraise", 45, 70, 99, 0, 0},
    {"nexttoyou", 45, 70, 88, 96, 0},
    {"nhelv", 30, 65, 99, 109, 0},
    {"nightmare", 45, 78, 98, 0, 108},
    {"nirvluce", 25, 70, 102, 0, 0},
    {"nnglooms", 40, 78, 103, 0, 0},
    {"nowayback", 45, 75, 89, 0, 104},
    {"nulctrl", 30, 75, 95, 0, 0},
    {"nullapophenia", 45, 88, 107, 0, 0},
    {"oblivia", 35, 50, 83, 97, 0},
    {"oblivion", 40, 70, 95, 0, 101},
    {"odysseia", 40, 78, 95, 0, 0},
    {"oldschoolsalvage", 40, 78, 98, 0, 0},
    {"omajinai", 25, 70, 94, 0, 0},
    {"omakeno", 30, 65, 95, 103, 0},
    {"omegafour", 35, 78, 108, 0, 0},
    {"onandon", 30, 70, 95, 0, 0},
    {"onefr", 25, 65, 82, 0, 0},
    {"onelastdrive", 25, 55, 82, 0, 0},
    {"onestepcloser", 35, 70, 95, 0, 0},
    {"opspectheme", 40, 70, 96, 0, 108},
    {"oracle", 30, 55, 93, 0, 0},
    {"oshamascramble", 35, 65, 100, 0, 0},
    {"ouroboros", 45, 75, 107, 0, 0},
    {"ouverture", 25, 75, 98, 0, 0},
    {"overdrive", 40, 75, 101, 0, 0},
    {"override", 40, 75, 95, 0, 102},
    {"overwhelm", 50, 85, 106, 0, 0},
    {"paperwitch", 20, 50, 87, 0, 0},
    {"paradise", 10, 40, 78, 0, 0},
    {"paradoxpalette", 40, 75, 88, 0, 99},
    {"parallax", 55, 84, 99, 0, 113},
    {"paranoidarc", 45, 78, 96, 0, 105},
    {"particle", 35, 60, 95, 0, 97},
    {"partyvinyl", 40, 78, 94, 103, 0},
    {"pentiment", 70, 87, 104, 115, 0},
    {"phantasia", 40, 55, 92, 0, 0},
    {"picopicotranslation", 20, 60, 94, 0, 0},
    {"placebobattler", 55, 83, 104, 0, 0},
    {"pragmatism", 45, 86, 101, 112, 0},
    {"prayer", 25, 55, 82, 0, 91},
    {"primevaltexture", 30, 75, 90, 0, 0},
    {"primitivelights", 55, 88, 108, 0, 0},
    {"prism", 20, 50, 80, 0, 0},
    {"protoflicker", 30, 70, 98, 0, 0},
    {"pupa", 40, 78, 104, 0, 0},
    {"purgatorium", 25, 60, 84, 96, 0},
    {"purpleverse", 40, 75, 96, 106, 0},
    {"qovat", 45, 82, 104, 0, 0},
    {"qualia", 45, 70, 91, 98, 0},
    {"quon", 40, 65, 96, 0, 0},
    {"quonwacca", 25, 60, 87, 102, 0},
    {"rabbitintheblackroom", 25, 55, 84, 0, 0},
    {"radiant", 35, 65, 88, 0, 100},
    {"rainofconflict", 50, 78, 95, 0, 105},
    {"ran", 35, 65, 89, 0, 98},
    {"ravenspride", 30, 70, 94, 0, 0},
    {"raysofremnant", 45, 75, 97, 104, 0},
    {"reconstruction", 25, 60, 84, 0, 0},
    {"redandblue", 40, 78, 94, 102, 0},
    {"redolentshape", 45, 75, 102, 0, 0},
    {"reinvent", 25, 65, 85, 0, 0},
    {"rekkaresonance", 50, 89, 107, 0, 0},
    {"relentless", 45, 65, 80, 0, 0},
    {"remindthesouls", 35, 70, 96, 0, 0},
    {"renegade", 45, 78, 96, 102, 0},
    {"renegadeark", 25, 50, 78, 0, 90},
    {"revixy", 30, 70, 91, 0, 0},
    {"rgb", 40, 78, 98, 0, 0},
    {"ringedgenesis", 55, 84, 108, 0, 0},
    {"riotsystem", 45, 75, 95, 0, 101},
    {"rise", 25, 40, 78, 0, 0},
    {"riseoftheworld", 45, 81, 105, 0, 0},
    {"rivenpilgrim", 55, 85, 104, 115, 0},
    {"romancewars", 10, 40, 78, 0, 0},
    {"rostpagegene", 50, 82, 103, 0, 0},
    {"rugie", 30, 60, 92, 0, 0},
    {"sacrifice", 35, 75, 97, 0, 0},
    {"sacrosanct", 65, 96, 107, 0, 0},
    {"saikyostronger", 55, 94, 110, 0, 0},
    {"saintorsinner", 30, 60, 88, 104, 0},
    {"sakurafubuki", 35, 65, 94, 0, 0},
    {"sanskia", 35, 60, 83, 0, 0},
    {"satisfaction", 35, 65, 85, 0, 95},
    {"sayonarahatsukoi", 15, 45, 70, 0, 85},
    {"scarletcage", 40, 75, 98, 0, 0},
    {"scarletlance", 40, 70, 100, 0, 0},
    {"scarletlunar", 35, 70, 98, 0, 0},
    {"schrago", 45, 75, 94, 0, 102},
    {"seclusion", 40, 75, 106, 0, 0},
    {"seethelights", 35, 65, 86, 0, 96},
    {"senkyou", 30, 55, 87, 0, 0},
    {"seventhsense", 30, 78, 99, 0, 0},
    {"shadesoflight", 30, 60, 83, 91, 0},
    {"sheriruth", 55, 75, 100, 0, 0},
    {"sheriruthrmx", 40, 78, 105, 0, 0},
    {"shinchoku", 35, 75, 88, 0, 99},
    {"shinoukyoseki", 35, 65, 97, 0, 0},
    {"shrink", 35, 70, 98, 0, 0},
    {"signal", 40, 78, 98, 0, 107},
    {"signof", 30, 65, 92, 0, 0},
    {"silentrush", 25, 50, 86, 0, 0},
    {"singularity", 45, 78, 105, 104, 0},
    {"smallcloud", 30, 65, 93, 103, 0},
    {"snowwhite", 25, 50, 84, 97, 0},
    {"solitarydream", 40, 70, 88, 0, 0},
    {"someday", 30, 60, 95, 0, 0},
    {"somniomancer", 50, 82, 99, 0, 109},
    {"soundwitch", 35, 65, 98, 0, 0},
    {"spearofjustice", 35, 65, 86, 0, 99},
    {"specta", 35, 65, 94, 0, 0},
    {"speedoflight", 25, 50, 78, 0, 93},
    {"spiderdance", 25, 55, 78, 0, 95},
    {"spidersthread", 45, 78, 108, 0, 0},
    {"spiritdauntless", 45, 78, 105, 0, 0},
    {"stager", 30, 65, 95, 0, 0},
    {"stargateextreme", 40, 60, 93, 0, 99},
    {"stasis", 45, 70, 108, 0, 0},
    {"straightintolights", 40, 75, 95, 0, 105},
    {"stratoliner", 35, 65, 96, 0, 0},
    {"strongholds", 25, 50, 92, 0, 0},
    {"subsphere", 50, 81, 96, 0, 106},
    {"sucromania", 30, 65, 91, 0, 101},
    {"sulfur", 40, 60, 97, 0, 0},
    {"summerfireworks", 30, 65, 99, 0, 0},
    {"suomi", 20, 50, 78, 0, 89},
    {"superambulance", 45, 75, 103, 0, 0},
    {"supernova", 30, 60, 97, 0, 0},
    {"surrender", 30, 65, 88, 0, 0},
    {"swansong", 30, 75, 99, 0, 0},
    {"synthesis", 40, 82, 97, 0, 105},
    {"syriana", 45, 75, 99, 0, 0},
    {"syro", 35, 65, 93, 0, 0},
    {"syuten", 20, 50, 85, 0, 0},
    {"tabootears", 30, 65, 84, 0, 98},
    {"take", 30, 65, 100, 0, 0},
    {"tasogare", 45, 78, 95, 0, 105},
    {"tau", 45, 78, 97, 0, 0},
    {"technicolour", 35, 70, 98, 0, 0},
    {"telepathy", 45, 78, 96, 0, 104},
    {"tempestissimo", 70, 95, 107, 117, 0},
    {"temptation", 50, 82, 109, 0, 0},
    {"temptationgc", 40, 78, 98, 0, 105},
    {"teravolt", 50, 89, 108, 0, 0},
    {"teriqma", 30, 65, 94, 97, 0},
    {"testify", 78, 94, 109, 120, 0},
    {"theformula", 30, 60, 93, 0, 0},
    {"themessage", 30, 65, 97, 0, 0},
    {"theraft", 45, 75, 95, 0, 104},
    {"thesurvivor", 35, 65, 99, 0, 0},
    {"theultimacy", 30, 70, 98, 0, 0},
    {"thirdavenue", 30, 81, 92, 0, 0},
    {"thirdsun", 35, 70, 94, 0, 100},
    {"tictactoe", 35, 75, 88, 0, 99},
    {"tiemedowngently", 30, 55, 83, 0, 0},
    {"tiferet", 45, 78, 103, 0, 0},
    {"toaliceliddell", 40, 75, 103, 0, 0},
    {"tothefurthestdream", 45, 85, 98, 0, 0},
    {"tothemilkyway", 50, 89, 104, 0, 0},
    {"transientspace", 25, 70, 95, 0, 0},
    {"trapcrow", 45, 78, 99, 0, 0},
    {"trappola", 30, 60, 99, 106, 0},
    {"trickmaster", 45, 78, 96, 0, 105},
    {"trpno", 45, 78, 100, 0, 0},
    {"trrricksters", 45, 75, 101, 0, 0},
    {"tsukinimurakumo", 30, 60, 87, 0, 0},
    {"turbocharger", 25, 60, 90, 0, 0},
    {"uad", 35, 65, 87, 0, 98},
    {"ultimatetaste", 35, 65, 99, 0, 0},
    {"ultradiaxon", 45, 85, 103, 0, 0},
    {"un", 45, 78, 99, 0, 109},
    {"undefined", 35, 60, 94, 0, 0},
    {"undyingmacula", 55, 87, 101, 0, 110},
    {"unknownlevels", 40, 81, 106, 0, 0},
    {"unknownnum", 40, 70, 97, 0, 0},
    {"usedtobe", 40, 65, 92, 0, 0},
    {"vainspire", 35, 70, 84, 0, 99},
    {"valhallazero", 45, 75, 102, 0, 0},
    {"vallista", 45, 78, 97, 0, 0},
    {"vandalism", 35, 70, 97, 0, 0},
    {"vector", 30, 70, 94, 0, 0},
    {"vexaria", 25, 50, 70, 90, 0},
    {"viciousheroism", 40, 75, 100, 112, 0},
    {"vindication", 40, 65, 96, 0, 0},
    {"violaillyria", 25, 65, 95, 0, 0},
    {"virtus", 55, 86, 99, 0, 109},
    {"vividtheory", 20, 50, 88, 0, 0},
    {"viyella", 35, 60, 87, 0, 0},
    {"viyellastears", 40, 78, 103, 0, 0},
    {"voyagetofuture", 25, 55, 78, 0, 94},
    {"vulcanus", 55, 85, 109, 0, 0},
    {"waitfordawn", 25, 78, 87, 0, 0},
    {"waltzforlorelei", 25, 55, 88, 0, 98},
    {"welcomequeen", 50, 85, 101, 0, 109},
    {"wereallgonnadie", 55, 80, 101, 0, 109},
    {"wishuponasnow", 45, 75, 105, 0, 0},
    {"withu", 25, 65, 94, 0, 0},
    {"wontbackdown", 35, 65, 98, 0, 0},
    {"worldender", 40, 78, 100, 111, 0},
    {"worldexecuteme", 35, 50, 80, 0, 0},
    {"worldfragments", 35, 70, 98, 0, 0},
    {"worldvanquisher", 25, 55, 107, 0, 0},
    {"xanatos", 40, 75, 100, 0, 0},
    {"xeraphinite", 30, 75, 98, 0, 0},
    {"xterfusion", 45, 83, 98, 0, 107},
    {"xtreme", 45, 78, 105, 0, 0},
    {"xxium", 25, 78, 99, 0, 105},
    {"yomibitoshirazu", 45, 80, 98, 0, 0},
    {"yourbestnightmare", 35, 65, 89, 102, 0},
    {"yourvoiceso", 35, 65, 94, 0, 0},
    {"yozakurafubuki", 45, 70, 94, 0, 0},
    {"zephyrlast", 35, 75, 95, 0, 103},
};

inline constexpr int kSongConstantCount =
    static_cast<int>(sizeof(kSongConstants) / sizeof(kSongConstants[0]));

/* 角色信息 */

struct CharInfo
{
    int8_t id; // -128 ~ 127
    bool has_uncap;
    const char *skill_id, *skill_id_uncap; // skill_id_uncap 留空则读取 skill_id
};

inline constexpr CharInfo g_char_info[] = {
    {0, true, "gauge_easy", ""},
    {1, true, "", ""},
    {2, true, "frags_kou", ""},
    {3, false, "", ""},
    {4, true, "note_mirror", "visual_ink"},
    {5, true, "skill_reunion", ""},
    {6, false, "", ""},
    {7, false, "gauge_hard", ""},
    {8, false, "frag_plus_10_pack_stellights", ""},
    {9, false, "gauge_easy|frag_plus_15_pst&prs", ""},
    {10, true, "gauge_hard|fail_frag_minus_100", "ilith_awakened_skill"},
    {11, true, "frag_plus_5_side_light", "eto_uncap"},
    {12, true, "visual_hide_hp", "luna_uncap"},
    {13, true, "frag_plus_5_side_conflict", "shirabe_entry_fee"},
    {14, false, "challenge_fullcombo_0gauge", ""},
    {15, false, "gauge_overflow", ""},
    {16, false, "gauge_easy|note_mirror", ""},
    {17, false, "note_mirror", ""},
    {18, false, "visual_tomato_pack_tonesphere", ""},
    {19, true, "frag_rng_ayu", "ayu_uncap"},
    {20, false, "gaugestart_30|gaugegain_70", ""},
    {21, true, "combo_100-frag_1", "frags_yume"},
    {22, false, "audio_gcemptyhit_pack_groovecoaster", ""},
    {23, true, "gauge_saya", "skill_saya_uncap"},
    {24, false, "gauge_chuni", ""},
    {25, false, "kantandeshou", ""},
    {26, true, "gauge_haruna", ""},
    {27, true, "frags_nono", ""},
    {28, true, "gauge_pandora", ""},
    {29, true, "gauge_regulus", ""},
    {30, true, "omatsuri_daynight", "skill_kanae_uncap"},
    {31, false, "", ""},
    {32, false, "", ""},
    {33, false, "sometimes(note_mirror|frag_plus_5)", ""},
    {34, true, "scoreclear_aa|visual_scoregauge", "skill_doroc_uncap"},
    {35, false, "gauge_tempest", ""},
    {36, true, "gauge_hard", ""},
    {37, false, "gauge_ilith_summer", ""},
    {38, false, "", ""},
    {39, false, "note_mirror|visual_hide_far", ""},
    {40, false, "frags_ongeki", ""},
    {41, false, "gauge_areus", ""},
    {42, true, "gauge_seele", ""},
    {43, true, "gauge_isabelle", ""},
    {44, false, "gauge_exhaustion", ""},
    {45, false, "skill_lagrange", ""},
    {46, false, "gauge_safe_10", ""},
    {47, false, "frags_nami", ""},
    {48, false, "skill_elizabeth", ""},
    {49, false, "skill_lily", ""},
    {50, false, "skill_kanae_midsummer", ""},
    {51, false, "", ""},
    {52, false, "", ""},
    {53, false, "visual_ghost_skynotes", ""},
    {54, false, "skill_vita", ""},
    {55, false, "skill_fatalis", ""},
    {56, false, "frags_ongeki_slash", ""},
    {57, false, "frags_ongeki_hard", ""},
    {58, false, "skill_amane", ""},
    {59, false, "skill_kou_winter", ""},
    {60, false, "", ""},
    {61, false, "gauge_hard|note_mirror", ""},
    {62, false, "skill_shama", ""},
    {63, false, "skill_milk", ""},
    {64, false, "skill_shikoku", ""},
    {65, false, "skill_mika", ""},
    {66, true, "skill_mithra", ""},
    {67, false, "skill_toa", ""},
    {68, false, "skill_nami_twilight", ""},
    {69, false, "skill_ilith_ivy", ""},
    {70, false, "skill_hikari_vanessa", ""},
    {71, true, "skill_maya", "skill_maya_uncap"},
    {72, false, "skill_intruder", ""},
    {73, true, "skill_luin", "skill_luin_uncap"},
    {74, false, "", ""},
    {75, false, "skill_aichan", ""},
    {76, false, "skill_luna_ilot", ""},
    {77, false, "skill_eto_hoppe", ""},
    {78, false, "skill_nell", ""},
    {79, false, "skill_chinatsu", ""},
    {80, false, "skill_tsumugi", ""},
    {81, true, "skill_nai", ""},
    {82, true, "skill_selene", ""},
    {83, false, "skill_salt", ""},
    {84, true, "skill_acid", ""},
    {85, false, "skill_hikari_selene", ""},
    {86, false, "skill_hikari_clear", ""},
    {87, false, "skill_tairitsu_fail", ""},
    {88, false, "skill_nami_sui", ""},
    {89, true, "skill_nonoka", "skill_nonoka_uncap"},
    {90, false, "skill_vita_arc", ""},
    {91, false, "", ""},
    {92, false, "skill_hikari_tairitsu_debut", ""},
    {93, false, "skill_hp_slow_drain", ""},
    {94, false, "skill_hprate_based_on_hp", ""},
    {95, false, "skill_lost_to_85", ""},
    {96, false, "skill_frag_doubled_after_earning_X", ""},
    {97, false, "skill_saya_konzetsu", ""},
    {98, false, "skill_insight_konzetsu", ""},
    {99, false, "frags_preferred_song", ""},
    {100, false, "skill_ilith_halloween", ""},
    {101, false, "skill_stream_palette", ""},
    {102, true, "skill_amiya", ""},
};

inline constexpr int g_char_num = (int)(sizeof(g_char_info) / sizeof(g_char_info[0]));
