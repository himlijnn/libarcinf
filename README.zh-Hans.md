<div align="center">

# libarcinf ![](https://img.shields.io/badge/C%2B%2B-f34b7d?style=flat-square&logo=cplusplus&logoColor=white) ![](https://img.shields.io/badge/Android-3ddc84?style=flat-square&logo=android&logoColor=white)

### [English](README.md) | [简体中文](README.zh-Hans.md)

> *动态修改 Arcaea 以实现一些高级功能*

</div>

> [!WARNING]
> 本仓库违反了 lowiro limited 的服务条款。

> [!CAUTION]
> 本仓库仅供学习研究，本人不承担滥用造成的一切后果。

## 功能
使用 libarcinf.so 动态修改 libcocos2dcpp.so，支持以下功能：
- 自动游玩（游戏内热切换）
- 自动游玩时不保存结果
- 离线全部角色技能
- 离线可切换角色觉醒状态
- 重构视频资源路径
- Next Stage 启动画面
- 伪在线模式
  - 完整的潜力值系统！
  - 世界模式
  - 段位挑战
  - 模拟角色在线技能行为
- ……

## 快速开始

项目使用 [Ninja](https://github.com/ninja-build/ninja) 和 NDK r30 构建。

> [!NOTE]
> 本地构建前请检查 offset.hpp 是否匹配您的游戏版本。然后编辑 CMakePresets.json 和 CMakeLists.txt。


