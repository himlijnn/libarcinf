#pragma once
#include <cstdint>

// 7.3.0c

/* 编译选项 */

#define enableSecurityHook true
#define enableFakeOnlineHook true
#define enableFakeUsername true

/* 常用字符串 */

#define TARGET "libcocos2dcpp.so"
#define ASSETS_DIR "/sdcard/arcinf/assets/"
#define PACKAGE_NAME "moe.inf.arc"
#define USERNAME_FALLBACK " "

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
#define OFF_UserDefaultSetInt 0x00FBF058
#define OFF_UserDefaultGetInt 0x00C92688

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

// 登录页 / 离线名片与用户名
#define OFF_LoggedOutNetwork_init 0x1088078
#define OFF_LoggedInNetwork_init 0x0087C23C
#define OFF_LoggedInNetwork_logout 0x010FDA34
#define OFF_LoggedInNetwork_cloudSyncCb 0x01982398
#define OFF_LoggedInNetwork_extendFriendCb 0x01047910
#define OFF_OnlineManager_getMaxFriends 0x0080F8D8
#define OFF_ProfileCardLayer_init 0x00FF4718
#define OFF_ProfileCardLayer_openBannerSelect 0x0096BB14
#define OFF_ProfileCardLayer_onBannerSelected 0x008E4A00
#define OFF_ProfileCardLayer_updateBanner 0x00D23B80
#define OFF_ProfileCardLayer_setupUser 0x0154FC24
#define OFF_UserCell_init 0x0080FC68
#define OFF_UserCell_setUser 0x015A61C0
#define OFF_TopBar_updateUser 0x00F2B1D4
#define OFF_TopBar_updateCurrencies 0x016A6C2C
#define OFF_MainMenuScene_showNetworkMenu 0x00F5B994
#define OFF_MainMenuScene_showLoggedInNetworkMenu 0x015C88D4
#define OFF_MainMenuScene_showUserRegisterEnterName 0x007E1DC4
#define OFF_MainMenuScene_init 0x007FD57C
#define OFF_MainMenuScene_onEnter 0x01498B04
#define OFF_Button_loadTextures 0x01597160
#define OFF_ImageView_loadTexture 0x00EC4784
#define OFF_CharacterManager_getInstance 0x015B9224
#define OFF_RegisterEnterName_submitOffline 0x008CA3F0
#define OFF_RegisterEnterName_back 0x007B38E8
#define OFF_SideDialogLayer_open 0x016DC5D0
#define OFF_SideDialogLayer_close 0x00F26340
#define OFF_ProfileCard_skipSaveLoading 0x012C3B1C
#define OFF_ProfileCard_saveOptions 0x012C39A8
#define OFF_AccountMgmt_deleteLambda 0x01123910
#define OFF_AboutContents_downloadsSetEnabled 0x00F82DE8
#define OFF_TopBar_memoriesClick 0x0091A49C
#define OFF_TopBar_showPurchaseMemories 0x017EF43C
#define OFF_TopBar_purchaseMemoryPack 0x0174E724
#define OFF_TopBar_restorePurchasesClick 0x017206DC
#define OFF_IAPManager_getFormattedPrice 0x01A99494
#define OFF_IsAnyDialogOpen 0x00F28708
#define OFF_Audio_playEffect 0x0145A73C
#define OFF_DialogLayer_create 0x013A8784
#define OFF_DialogLayer_close 0x00B9A174
#define OFF_Director_getInstance 0x011767C0
#define OFF_SongSelect_init 0x00E46E9C
#define OFF_SongSelect_disableMpBtn 0x018B45F8
#define OFF_SongSelect_sceneSetup 0x0095B718
#define OFF_SongSelect_setupCaller 0x011DCF6C
#define OFF_Story_axiomBtnLight 0x011DD770
#define OFF_Story_axiomBtnOpacity 0x011DDDD8
#define OFF_Story_axiomBtnOpacitySkip 0x011DDDA8
#define OFF_OnlineManager_logout 0x00FA3F1C
#define OFF_OnlineManager_fetchScores 0x00D77CD8
#define OFF_GameResult_create 0x01AB8D6C
#define OFF_RankingLayer_setSong 0x00872C68
#define OFF_RankingLayer_onTabClicked 0x011B4F64
#define OFF_Anomaly_Tempestissimo_update 0x017DBF74
#define OFF_Anomaly_Singularity_init 0x01605330
#define OFF_Anomaly_GrievousLady_update 0x00CB77B0
#define OFF_Anomaly_FractureRay_update 0x00E84140
#define OFF_ResultScene_init 0x010D4188
#define OFF_ResultScene_showSending 0x00EC5E10
#define OFF_MainMenuScene_onCourseClick 0x010ABEF8
#define OFF_MainMenuScene_courseBtnVtable 0x01C04F38
#define OFF_CourseSelectScene_init 0x01571534
#define OFF_OnlineManager_courseMeCb 0x014C9814
#define OFF_OnlineManager_startCourse 0x00E2D2D8
#define OFF_OnlineManager_courseTokenCb 0x010F7568
#define OFF_OnlineManager_scoreSongCb 0x01115A48
#define OFF_OnlineManager_purchaseStaminaFragCb 0x00EE3D34
#define OFF_OnlineManager_purchaseStaminaCb 0x01984B2C
#define OFF_User_getMemories 0x015B6F48
#define OFF_ResultsCourseScene_init 0x01205250
#define OFF_ResultsCourseScene_skipNullBtn 0x01205CCC
#define OFF_ResultsCourseScene_syncClick 0x0118615C
#define OFF_ResultsCourseScene_showContinue 0x01A6C7BC
#define OFF_CourseSelect_skipDownloadCheck 0x008DDF58
#define OFF_GameResult_getScore 0x0121E278
#define OFF_GameResult_isClear 0x014A8D80
#define OFF_Layer_ctor 0x019323B4
#define OFF_LoadingLayer_vtablePtr 0x01C20EF8
#define OFF_LoadingLayer_show 0x019675F8
#define OFF_LoadingLayer_close 0x01971758
#define OFF_Ref_autorelease 0x018FFBF8
#define OFF_TopBar_addButton 0x00A99878
#define OFF_Localize 0x01A8458C
#define OFF_Character_getFrag 0x00E621D8
#define OFF_RenderCharUI_OnlineBranch 0x01808134
#define OFF_Result_calcRewards 0x010E9CC0
#define OFF_Reward_init 0x0102C864
#define OFF_Widget_addClickEventListener 0x178B250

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
#define OFF_MakeFadeOut 0x1451EE8           // FadeOut(float sec)
#define OFF_MakeDelayTime 0x1128758         // DelayTime(float sec)
#define OFF_MakeRemoveSelf 0x12BFCFC        // RemoveSelf(bool cleanup)
#define OFF_MakeCallFunc 0x17D6498          // CallFunc::create(const std::function<void()>&)
#define OFF_SequenceCreate 0x935144         // Sequence::create(FiniteTimeAction*, ...)
#define OFF_MakeMoveBy 0x9D5948             // MoveBy::create(const Vec2*, float)
#define OFF_WrapAction 0x12AB874            // 动作包装（把 MoveBy 包成可参与 Spawn）
#define OFF_SpawnCreate 0xCE07E4            // Spawn::create(FiniteTimeAction*, ...)
#define OFF_GetVisibleSize 0xE649F4         // getVisibleSize —— ABI 是 void f(Size *sret /*x8*/)，必须用 naked 垫片
#define OFF_TopBarInit 0xC80A3C             // TopBar::init(std::string, bool, bool, TopBarDelegate*, bool)：x0 = TopBar 实例
#define OFF_UserCellAnimateRating 0x1356220 // UserCell::animateRatingUpdate(int)：淡出 → 重跑 setupRating → 淡入

/* 角色预设 (Loadout / Presets) */
#define OFF_GameManager_ptr 0x01C20CB0
#define OFF_OnlineManager_isLoggedIn 0x0107803C
#define OFF_CharacterManager_saveSelected 0x00F93F3C
#define OFF_CharacterManager_getAvatarCharId 0x014ACA2C
#define OFF_CharacterSelect_onSelectAvatarSlot 0x016A92A8
#define OFF_OperatorNew 0x01AF3E10
#define OFF_OperatorDelete 0x01AF3E30
#define OFF_CharacterSelect_loadPresets 0x016BD2CC
#define OFF_CharacterSelect_loadPresetsDone 0x016BD348
#define OFF_CharacterSelect_presetCheck 0x016BD390
#define OFF_CharacterSelect_presetCheckDone 0x016BD3A0
#define OFF_CharacterSelect_presetCheckEmpty 0x016BD3B8
#define OFF_CharacterSelect_onSelectLoadoutSlot 0x0118F4D4
#define OFF_CharacterSelect_onAwakenToggle 0x00AD894C
#define OFF_CharacterSelect_exitSkipSealLoading 0x017DA7B8
#define OFF_CharacterSelect_borderCheck1 0x0107993C
#define OFF_CharacterSelect_borderCheck1Max 0x0107994C
#define OFF_CharacterSelect_borderCheck1Normal 0x01079B48
#define OFF_CharacterSelect_borderCheck2 0x01079C8C
#define OFF_CharacterSelect_borderCheck2Max 0x01079C9C
#define OFF_CharacterSelect_borderCheck2Normal 0x01079D4C
#define OFF_TopBar_hasPresets 0x017C15D8
#define OFF_TopBar_openPresetsDrawer 0x013B7C18
#define OFF_TopBar_onPresetSlotClick 0x015AB960
#define OFF_TopBar_selectPresetCharacter 0x016DC240

/* Cocos Node 虚表槽（字节偏移） */
#define OFF_VT_SET_LOCAL_Z_ORDER 0x18
#define OFF_VT_SET_SCALE_X 0x50
#define OFF_VT_GET_SCALE 0x68
#define OFF_VT_SET_SCALE 0x80
#define OFF_VT_GET_SCALE_Y 0x88
#define OFF_VT_SET_POSITION 0x98
#define OFF_VT_SET_POSITION_X 0xB8
#define OFF_VT_GET_POSITION_X 0xC0
#define OFF_VT_SET_POSITION_Y 0xC8
#define OFF_VT_GET_POSITION_Y 0xD0
#define OFF_VT_SET_ANCHOR_POINT 0x128
#define OFF_VT_GET_CONTENT_SIZE 0x148
#define OFF_VT_SET_VISIBLE 0x150
#define OFF_VT_ADD_CHILD 0x1E8
#define OFF_VT_ADD_CHILD_Z 0x1F0
#define OFF_VT_ADD_CHILD_NAMED 0x200
#define OFF_VT_GET_CHILD_BY_TAG 0x208
#define OFF_VT_GET_CHILD 0x210
#define OFF_VT_REMOVE_FROM_PARENT 0x250
#define OFF_VT_REMOVE_ALL_CHILDREN 0x278
#define OFF_VT_SET_TAG 0x2A0
#define OFF_VT_RUN_ACTION 0x388
#define OFF_VT_SET_OPACITY 0x470
#define OFF_VT_SET_CASCADE_OPACITY 0x488
#define OFF_VT_SET_TEXTURE 0x518
#define OFF_VT_GET_TEXTURE 0x528
#define OFF_VT_SET_BLEND_FUNC 0x598
#define OFF_VT_TIMELINE_PLAY 0x50
#define OFF_VT_TIMELINE_GOTO_FRAME_AND_PAUSE 0x68
#define OFF_VT_TIMELINE_CLEAR_LAST_FRAME 0x88
#define OFF_VT_TIMELINE_ADD_FRAME_END_CB 0x120

/* Next Stage 启动动画与 Title Screen 设置项（6.1.13c 迁移至 7.3.0c） */
#define OFF_NS_SpriteCreate 0x12ADBB4
#define OFF_NS_SpriteCreateWithTexture 0x155DF8C
#define OFF_NS_LayerColorCreate 0x122152C
#define OFF_NS_CreateTimeline 0x11A0498
#define OFF_NS_NodeStopAllActions 0x10CC6A0
#define OFF_NS_FadeToCreate 0x1AE0CE8
#define OFF_NS_ScaleToCreate1 0xD65C2C
#define OFF_NS_ScaleToCreate2 0x960674
#define OFF_NS_MoveToCreate 0x1871AA4
#define OFF_NS_RepeatCreate 0x1457E7C
#define OFF_NS_EaseBgScroll 0x118CB4C
#define OFF_NS_EaseIconIn 0xE0D2C0
#define OFF_NS_EaseIconOut 0xF75164
#define OFF_NS_EaseCgOut 0x17636D4
#define OFF_NS_EaseCgIn 0x154F3F0
#define OFF_NS_LayoutOffset 0x13BD388
#define OFF_NS_ScaleHelper 0x1A4ACC4
#define OFF_NS_AudioPlayBGM 0x11C40D8
#define OFF_NS_AudioGetTimeMs 0xD74AD8
#define OFF_NS_AudioSeekMs 0x16178B4
#define OFF_NS_GetBgmPath 0x12EA1EC
#define OFF_NS_GetBgmDuration 0x1154ED8
#define OFF_NS_BgmDurationTable 0x4683A0
#define OFF_NS_StartScreen_init 0x12ED8C0
#define OFF_NS_StartScreen_onLoadingEnd 0x871378
#define OFF_NS_StartScreen_onLoadingEndDelayed 0x17024B4
#define OFF_NS_StartScreen_preScrollCheck1 0x11D456C
#define OFF_NS_StartScreen_preScrollCheck2 0x11A7B74
#define OFF_NS_StartScreen_preScrollAction 0xFABB18
#define OFF_NS_StartScreen_hideLoading 0x119D784
#define OFF_NS_StartScreen_startScrollDown 0xC968DC
#define OFF_NS_StartScreen_startBGM 0x11E1D54
#define OFF_NS_StartScreen_onIntroFinishOrSkip 0x188D844
#define OFF_NS_StartScreen_onTouchBegan 0x1A50C98
#define OFF_NS_GetBgYOffset 0x111AB9C
#define OFF_NS_DestY 0x1C8CEF8
#define OFF_NS_TitleListSetup 0x14D8238
#define OFF_NS_TitleListResume 0x14D8280
#define OFF_NS_TitleListLoopCmp 0x14D84F4
#define OFF_NS_IsTitleScreenUnlocked 0x17E8FC4
#define OFF_NS_GetTitleScreenName 0x127D81C
#define OFF_NS_GetTitleScreenThumbPath 0x935530
#define OFF_NS_CustomizePreview_setTitleScreen 0x156B808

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
    float over, step, frag;
    bool has_uncap;
    const char *skill_id, *skill_id_uncap; // skill_id_uncap 留空则读取 skill_id
};

inline constexpr CharInfo g_char_info[] = {
    {0, 71, 71, 88, true, "gauge_easy", ""},
    {1, 90, 90, 90, true, "", ""},
    {2, 57.5f, 80.0f, 100.0f, true, "frags_kou", ""},
    {3, 75, 75, 75, false, "", ""},
    {4, 80, 100, 80, true, "note_mirror", "visual_ink"},
    {5, 80.5f, 80.5f, 89.0f, true, "skill_reunion", ""},
    {6, 95, 90, 70, false, "", ""},
    {7, 79, 102, 79, false, "gauge_hard", ""},
    {8, 65.5f, 84.0f, 65.5f, false, "frag_plus_10_pack_stellights", ""},
    {9, 31.5f, 78.5f, 40.0f, false, "gauge_easy|frag_plus_15_pst&prs", ""},
    {10, 50, 110, 50, true, "gauge_hard|fail_frag_minus_100", "ilith_awakened_skill"},
    {11, 69.5f, 77.0f, 90.0f, true, "frag_plus_5_side_light", "eto_uncap"},
    {12, 100.0f, 73.5f, 100.0f, true, "visual_hide_hp", "luna_uncap"},
    {13, 68.0f, 78.5f, 92.5f, true, "frag_plus_5_side_conflict", "shirabe_entry_fee"},
    {14, 61, 61, 78, false, "challenge_fullcombo_0gauge", ""},
    {15, 78.5f, 99.0f, 61.0f, false, "gauge_overflow", ""},
    {16, 50, 80, 67, false, "gauge_easy|note_mirror", ""},
    {17, 70, 66, 92, false, "note_mirror", ""},
    {18, 62, 46, 85, false, "visual_tomato_pack_tonesphere", ""},
    {19, 59.5f, 93.0f, 50.0f, true, "frag_rng_ayu", "ayu_uncap"},
    {20, 64, 40, 86, false, "gaugestart_30|gaugegain_70", ""},
    {21, 56.0f, 83.5f, 62.5f, true, "combo_100-frag_1", "frags_yume"},
    {22, 73.5f, 80.0f, 65.0f, false, "audio_gcemptyhit_pack_groovecoaster", ""},
    {23, 105, 100, 95, true, "gauge_saya", "skill_saya_uncap"},
    {24, 67, 93, 67, false, "gauge_chuni", ""},
    {25, 84, 50, 88, false, "kantandeshou", ""},
    {26, 80, 96, 74, true, "gauge_haruna", ""},
    {27, 88.0f, 88.0f, 0.5f, true, "frags_nono", ""},
    {28, 79, 99, 105, true, "gauge_pandora", ""},
    {29, 80.0f, 108.0f, 80.5f, true, "gauge_regulus", ""},
    {30, 60.0f, 85.5f, 105.0f, true, "omatsuri_daynight", "skill_kanae_uncap"},
    {31, 80, 80, 50, false, "", ""},
    {32, 80, 50, 80, false, "", ""},
    {33, 63.5f, 64.5f, 87.5f, false, "sometimes(note_mirror|frag_plus_5)", ""},
    {34, 35, 65, 81, true, "scoreclear_aa|visual_scoregauge", "skill_doroc_uncap"},
    {35, 50, 100, 50, false, "gauge_tempest", ""}, // 游戏内已自动计算 step += 60
    {36, 82, 100, 95, true, "gauge_hard", ""},
    {37, 55, 110, 0, false, "gauge_ilith_summer", ""},
    {38, 50, 80, 80, false, "", ""},
    {39, 95.0f, 50.0f, 75.5f, false, "note_mirror|visual_hide_far", ""},
    {40, 55, 74, 50, false, "frags_ongeki", ""},
    {41, 70, 90, 70, false, "gauge_areus", ""},
    {42, 100, 80, 80, true, "gauge_seele", ""},
    {43, 80, 80, 100, true, "gauge_isabelle", ""},
    {44, 99.0f, 56.0f, 65.5f, false, "gauge_exhaustion", ""},
    {45, 80, 80, 80, false, "skill_lagrange", ""},
    {46, 61, 79, 61, false, "gauge_safe_10", ""},
    {47, 40.0f, 55.5f, 50.0f, false, "frags_nami", ""},
    {48, 69.5f, 65.0f, 68.0f, false, "skill_elizabeth", ""},
    {49, 62, 59, 60, false, "skill_lily", ""},
    {50, 51.5f, 90.0f, 90.0f, false, "skill_kanae_midsummer", ""},
    {51, 90.0f, 50.0f, 67.5f, false, "", ""},
    {52, 67.5f, 90.0f, 50.0f, false, "", ""},
    {53, 60, 90, 60, false, "visual_ghost_skynotes", ""},
    {54, 100.0f, 75.5f, 51.0f, false, "skill_vita", ""},
    {55, 200 + 100, 210 + 100, 50, false, "skill_fatalis", ""}, // 手动 += 100
    {56, 85, 35, 35, false, "frags_ongeki_slash", ""},
    {57, 50, 86, 85, false, "frags_ongeki_hard", ""},
    {58, 92.5f, 92.5f, 47.5f, false, "skill_amane", ""},
    {59, 50, 80, 50, false, "skill_kou_winter", ""},
    {60, 75, 75, 75, false, "", ""},
    {61, 80, 100, 80, false, "gauge_hard|note_mirror", ""},
    {62, 50.0f, 60.5f, 90.0f, false, "skill_shama", ""},
    {63, 50.0f, 50.0f, 80.5f, false, "skill_milk", ""},
    {64, 100, 68, 50, false, "skill_shikoku", ""},
    {65, 51.5f, 51.5f, 51.5f, false, "skill_mika", ""},
    {66, 64.5f, 60.0f, 64.5f, true, "skill_mithra", ""},
    {67, 65.0f, 53.0f, 100.5f, false, "skill_toa", ""},
    {68, 59.5f, 85.0f, 50.0f, false, "skill_nami_twilight", ""},
    {69, 58.5f, 58.5f, 58.5f, false, "skill_ilith_ivy", ""},
    {70, 96, 96, 51, false, "skill_hikari_vanessa", ""},
    {71, 57, 57, 50, true, "skill_maya", "skill_maya_uncap"},
    {72, 75, 80, 115, false, "skill_intruder", ""},
    {73, 64, 90, 80, true, "skill_luin", "skill_luin_uncap"},
    {74, 90.0f, 67.5f, 50.0f, false, "", ""},
    {75, 41.0f, 41.0f, 61.6f, false, "skill_aichan", ""},
    {76, 34, 55, 48, false, "skill_luna_ilot", ""},
    {77, 30.0f, 50.0f, 37.5f, false, "skill_eto_hoppe", ""},
    {78, 55.5f, 103.0f, 90.0f, false, "skill_nell", ""},
    {79, 66, 66, 60, false, "skill_chinatsu", ""},
    {80, 55.0f, 35.5f, 50.5f, false, "skill_tsumugi", ""},
    {81, 72.0f, 62.0f, 102.5f, true, "skill_nai", ""},
    {82, 91.5f, 75.0f, 76.0f, true, "skill_selene", ""},
    {83, 44.5f, 50.0f, 44.5f, false, "skill_salt", ""},
    {84, 56, 53, 89, true, "skill_acid", ""},
    {85, 84, 84, 50, false, "skill_hikari_selene", ""},
    {86, 39.5f, 55.0f, 47.0f, false, "skill_hikari_clear", ""},
    {87, 105, 73, 55, false, "skill_tairitsu_fail", ""},
    {88, 55, 59, 49, false, "skill_nami_sui", ""},
    {89, 53.5f, 70.0f, 89.5f, true, "skill_nonoka", "skill_nonoka_uncap"},
    {90, 110, 64, 52, false, "skill_vita_arc", ""},
    {91, 50.0f, 67.5f, 90.0f, false, "", ""},
    {92, 94, 94, 35, false, "skill_hikari_tairitsu_debut", ""},
    {93, 68, 110, 68, false, "skill_hp_slow_drain", ""},
    {94, 105, 63, 63, false, "skill_hprate_based_on_hp", ""},
    {95, 65.0f, 65.0f, 103.5f, false, "skill_lost_to_85", ""},
    {96, 13.5f, 58.0f, 65.0f, false, "skill_frag_doubled_after_earning_X", ""},
    {97, 120, 160 + 5, 125, false, "skill_saya_konzetsu", ""}, // 手动 += 5
    {98, 80, 125, 85, false, "skill_insight_konzetsu", ""},
    {99, 50.0f, 58.0f, 66.5f, false, "frags_preferred_song", ""},
    {100, 60, 101, 60, false, "skill_ilith_halloween", ""},
    {101, 66, 63, 72, false, "skill_stream_palette", ""},
    {102, 74, 85, 72, true, "skill_amiya", ""},
};

inline constexpr int g_char_num = (int)(sizeof(g_char_info) / sizeof(g_char_info[0]));

/* 伪在线可配置常量 */

#define FAKE_INITIAL_STAMINA 12
#define FAKE_INITIAL_MEMORIES 0
#define FAKE_MAX_MEMORIES 99999
#define FAKE_INITIAL_BYPASS_TICKET 0
#define FAKE_USER_CODE "000000000"
#define FAKE_MAX_FRIENDS 30
#define FAKE_USER_ID 100000u                    // usually useless
#define FAKE_OFFLINE_EMAIL "contact@lowiro.com" // usually useless

#define FAKE_SENDING_DELAY_MU 1.6
#define FAKE_SENDING_DELAY_SIGMA 0.8
#define FAKE_SENDING_DELAY_HALF_RANGE 0.5

#define FAKE_SYNC_LOADING_MU 2
#define FAKE_SYNC_LOADING_SIGMA 0.8
#define FAKE_SYNC_LOADING_HALF_RANGE 0.5

inline constexpr const char *g_all_banner_names[] = {
    "course_banner_1",
    "course_banner_2",
    "course_banner_3",
    "course_banner_4",
    "course_banner_5",
    "course_banner_6",
    "course_banner_7",
    "course_banner_8",
    "course_banner_9",
    "course_banner_10",
    "course_banner_11",
    "course_banner_12",
    "online_banner_2024_06",
    "online_banner_2024_07",
    "online_banner_2024_08",
    "online_banner_2024_09",
    "online_banner_2024_10",
    "online_banner_2024_11",
    "online_banner_2024_12",
    "online_banner_2025_01",
    "online_banner_2025_02",
    "online_banner_2025_03",
    "online_banner_2025_04",
    "online_banner_2025_05",
    "online_banner_2025_06",
    "online_banner_2025_07",
    "online_banner_2025_08",
    "online_banner_2025_09",
    "online_banner_2025_10",
    "online_banner_2025_11",
    "online_banner_2025_12",
    "online_banner_2026_01",
    "online_banner_2026_02",
    "online_banner_2026_03",
    "online_banner_2026_04",
    "online_banner_2026_05",
    "online_banner_2026_06",
    "online_banner_2026_07",
    "online_banner_2026_08",
    "online_banner_2026_09",
    "online_banner_2026_10",
    "online_banner_2026_11",
    "online_banner_2026_12",
};

inline constexpr int g_all_banner_count =
    static_cast<int>(sizeof(g_all_banner_names) / sizeof(g_all_banner_names[0]));

struct CourseSongDef
{
    const char *songId;
    int difficulty; // 0=PST, 1=PRS, 2=FTR, 3=BYD, 4=ETR
};

struct CourseDef
{
    const char *courseId;
    const char *danName;
    const char *courseName;
    const char *rewardBanner;
    int rewardFragments;
    int rewardEtherDrops;
    bool hiddenWhenLocked;
    CourseSongDef songs[4];
};

inline constexpr CourseDef kCourseDefs[] = {
    {"1", "Phase 1", "First Step in a New World", "course_banner_1", 300, 0, false, {{"inkarusi", 1}, {"snowwhite", 1}, {"sakurafubuki", 1}, {"purgatorium", 1}}},
    {"2", "Phase 2", "Swept up in a Heartbeat", "course_banner_2", 400, 0, false, {{"vexaria", 2}, {"clotho", 2}, {"brandnewworld", 2}, {"oblivia", 2}}},
    {"3", "Phase 3", "Unceasing Spirit", "course_banner_3", 500, 0, false, {{"suomi", 2}, {"grimheart", 2}, {"bookmaker", 2}, {"avril", 2}}},
    {"4", "Phase 4", "The Eternal Realm of Light", "course_banner_4", 600, 0, false, {{"gekka", 2}, {"solitarydream", 2}, {"kanagawa", 2}, {"iconoclast", 2}}},
    {"5", "Phase 5", "The Brutality of Glass", "course_banner_5", 700, 0, false, {{"faintlight", 2}, {"eveninginscarlet", 2}, {"kyogenkigo", 2}, {"blrink", 2}}},
    {"6", "Phase 6", "In Grief and Great Delight", "course_banner_6", 800, 0, false, {{"vindication", 2}, {"heartjackin", 2}, {"ascent", 2}, {"macromod", 2}}},
    {"7", "Phase 7", "On Fate's Approach", "course_banner_7", 900, 0, false, {{"galaxyfriends", 2}, {"neokosmo", 2}, {"conflict", 2}, {"redolentshape", 2}}},
    {"8", "Phase 8", "The Disfigured Flow of Time", "course_banner_8", 1000, 0, false, {{"corruption", 2}, {"neowings", 2}, {"valhallazero", 2}, {"izana", 2}}},
    {"9", "Phase 9", "Ego's Demise", "course_banner_9", 1000, 10, false, {{"felis", 2}, {"lightningscrew", 2}, {"seclusion", 2}, {"livefastdieyoung", 2}}},
    {"10", "Phase 10", "A Torrent of Light and Conflict", "course_banner_10", 1000, 10, false, {{"cyaegha", 2}, {"divinelight", 2}, {"dantalion", 2}, {"aegleseeker", 2}}},
    {"11", "Phase 11", "Radiant Genesis", "course_banner_11", 2000, 20, false, {{"infinitestrife", 3}, {"grievouslady", 2}, {"fractureray", 2}, {"tempestissimo", 3}}},
    {"12", "Phase 12", "Irruption of New Color", "course_banner_12", 2000, 20, false, {{"abstrusedilemma", 2}, {"worldender", 3}, {"alterego", 4}, {"designant", 3}}},
};

inline constexpr int kCourseDefCount =
    static_cast<int>(sizeof(kCourseDefs) / sizeof(kCourseDefs[0]));
