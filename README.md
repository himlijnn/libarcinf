<div align="center">

# libarcinf ![](https://img.shields.io/badge/C%2B%2B-f34b7d?style=flat-square&logo=cplusplus&logoColor=white) ![](https://img.shields.io/badge/Android-3ddc84?style=flat-square&logo=android&logoColor=white)

### [English](README.md) | [简体中文](README.zh-Hans.md)

> *Hook Arcaea for some advanced features*

</div>

> [!WARNING]
> This repository violates the Terms of Service of lowiro limited.

> [!CAUTION]
> This repository is for study and research purposes only. The author assumes no responsibility for any consequences caused by misuse.

## Features

libarcinf.so dynamically modifies libcocos2dcpp.so and supports:

- Auto play (toggleable in-game)
- Do not save results while auto-playing
- All character skills available offline
- Toggle character awakening state offline
- Rework video resource paths
- Next Stage startup
- Fake online mode
  - Full potential system!
  - World Mode
  - Course Mode
  - Emulate character skill online
- ……

The repository only keeps offsets for the latest game version.

## Quick Start

The project is built with [Ninja](https://github.com/ninja-build/ninja) and NDK r30.

> [!NOTE]
> Before building locally, please check if offset.hpp matches your game version. Then edit CMakePresets.json and CMakeLists.txt.

