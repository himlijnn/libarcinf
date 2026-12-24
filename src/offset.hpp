#pragma once
#include <cstdint>

// 7.3.10c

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

#define OFF_PATH_TRAMP 0x7E3F80

/* 明日方舟 intro */

#define OFF_BuildDiskPath 0x13FE6EC
#define OFF_FileUtilsInstance 0x11D9DD8 // FileUtils::getInstance()

/* 角色与技能 */

#define OFF_StringCtor 0xBBAF8C
#define OFF_FileNameCtor 0x16CAD98
#define OFF_RefAdd 0x18BCF64

#define OFF_Init 0x8C8348
#define OFF_OnlineSkill 0xE99350
#define OFF_AiChan_init 0x01502EB0
#define OFF_PreferredSong_init 0x00B44F94

#define OFF_RenderCharUI 0x1A9B86C
#define OFF_AwakenCheck 0x128CF9C
#define OFF_RefreshCharState 0xE47EDC
#define OFF_ModifyCharState 0x18A4D04

#define OFF_AWAKEN_CALL 0x18A4D68
#define OFF_AWAKEN_CALLER 0xA47908

#define OFF_CHAR101USERNAME_ADD 0x1AC9724

/* SharedPreferences */

#define OFF_UserDefaultSetString 0xD8D5CC
#define OFF_UserDefaultGetString 0x1383DBC
#define OFF_UserDefaultSetBool 0xF3D538
#define OFF_UserDefaultGetBool 0xF87330
#define OFF_UserDefaultSetInt 0x00EC5380
#define OFF_UserDefaultGetInt 0x01433E64

/* 设置界面 */

// Stamina Notification 行（→ autoPlay）
#define OFF_SET_AUTOPLAY_TBZ_BYTE 0x16415A0
#define OFF_SET_AUTOPLAY_TBZ_VIRT 0x16415AC
#define OFF_SET_AUTOPLAY_OFFLINE 0x16416B4 // Unavailable Offline 分支
#define OFF_SET_AUTOPLAY_GET 0x17CAD90      // 读 staminaNotification（cfg[0x11]）
#define OFF_SET_AUTOPLAY_TAP 0x1172504     // 原实现走网络提交

// Show Potential 行（→ fakePotential）
#define OFF_SET_PTT_TBZ_BYTE 0x16411B8
#define OFF_SET_PTT_TBZ_VIRT 0x16411C4
#define OFF_SET_PTT_OFFLINE 0x16412CC // Unavailable Offline 分支
#define OFF_SET_PTT_GET 0x1376A38     // 读 fakePotential（cfg[0x10]）
#define OFF_SET_PTT_TAP 0x1AC5C28     // 原实现走网络提交

// 登录页 / 离线名片与用户名
#define OFF_LoggedOutNetwork_init 0xDD25D8
#define OFF_LoggedInNetwork_init 0x00C0BDC4
#define OFF_LoggedInNetwork_logout 0x019BABEC
#define OFF_LoggedInNetwork_cloudSyncCb 0x00C23F48
#define OFF_LoggedInNetwork_extendFriendCb 0x00939960
#define OFF_OnlineManager_getMaxFriends 0x019957C8
#define OFF_ProfileCardLayer_init 0x00C3154C
#define OFF_ProfileCardLayer_openBannerSelect 0x00F89EBC
#define OFF_ProfileCardLayer_onBannerSelected 0x00B1EA34
#define OFF_ProfileCardLayer_updateBanner 0x00E3D5CC
#define OFF_ProfileCardLayer_setupUser 0x008B8AC0
#define OFF_UserCell_init 0x00A4A9E0
#define OFF_UserCell_setUser 0x00B13678
#define OFF_TopBar_updateUser 0x00CCF0A4
#define OFF_TopBar_updateCurrencies 0x00D8EDD4
#define OFF_MainMenuScene_showNetworkMenu 0x00E5D7CC
#define OFF_MainMenuScene_showLoggedInNetworkMenu 0x00D27920
#define OFF_MainMenuScene_showUserRegisterEnterName 0x01018494
#define OFF_MainMenuScene_init 0x0140F414
#define OFF_MainMenuScene_onEnter 0x00AFAB30
#define OFF_Button_loadTextures 0x0129666C
#define OFF_ImageView_loadTexture 0x014AE68C
#define OFF_CharacterManager_getInstance 0x0183A204
#define OFF_RegisterEnterName_submitOffline 0x0083AC84
#define OFF_RegisterEnterName_back 0x00EA1D28
#define OFF_SideDialogLayer_open 0x014AD6C0
#define OFF_SideDialogLayer_close 0x01AE7B30
#define OFF_ProfileCard_skipSaveLoading 0x00B0EE74
#define OFF_ProfileCard_saveOptions 0x00B0ED00
#define OFF_AccountMgmt_deleteLambda 0x01380C18
#define OFF_AboutContents_downloadsSetEnabled 0x010E48D4
#define OFF_TopBar_memoriesClick 0x01A74860
#define OFF_TopBar_showPurchaseMemories 0x015C7CEC
#define OFF_TopBar_purchaseMemoryPack 0x018EF0D8
#define OFF_TopBar_restorePurchasesClick 0x013F550C
#define OFF_IAPManager_getFormattedPrice 0x013B5EFC
#define OFF_IsAnyDialogOpen 0x010F5FAC
#define OFF_Audio_playEffect 0x013EDD4C
#define OFF_DialogLayer_create 0x0086404C
#define OFF_DialogLayer_close 0x00A4A05C
#define OFF_Director_getInstance 0x00C6099C
#define OFF_SongSelect_init 0x00C5746C
#define OFF_SongSelect_disableMpBtn 0x0184734C
#define OFF_SongSelect_sceneSetup 0x00D206D8
#define OFF_SongSelect_setupCaller 0x01489528
#define OFF_Story_axiomBtnLight 0x01489D2C
#define OFF_Story_axiomBtnOpacity 0x0148A394
#define OFF_Story_axiomBtnOpacitySkip 0x0148A364
#define OFF_OnlineManager_logout 0x01878018
#define OFF_OnlineManager_fetchScores 0x019E96DC
#define OFF_GameResult_create 0x0099F4C4
#define OFF_RankingLayer_setSong 0x00FB76AC
#define OFF_RankingLayer_onTabClicked 0x018948A4
#define OFF_Anomaly_Tempestissimo_update 0x012612B4
#define OFF_Anomaly_Singularity_init 0x01502444
#define OFF_Anomaly_GrievousLady_update 0x007B108C
#define OFF_Anomaly_FractureRay_update 0x01A11ED0
#define OFF_ResultScene_init 0x0113D588
#define OFF_ResultScene_showSending 0x00A9AD60
#define OFF_SendingNode_create 0x00D2EB58
#define OFF_SendingIcon_create 0x00EF1504
#define OFF_FontManager_createLabel 0x01A74438
#define OFF_WorldResultScene_init 0x01AB05F4
#define OFF_BeyondResultScene_init 0x00C2B1D4
#define OFF_ResultScene_syncClick 0x013DC274
#define OFF_ResultScene_syncClick2 0x009D84D8
#define OFF_ResultScene_syncClick3 0x01050844
#define OFF_ResultScene_syncClick4 0x00DC44FC
#define OFF_ResultScene_syncClick5 0x00F07C68
#define OFF_ResultScene_syncClick6 0x007DCADC
#define OFF_WorldResultScene_syncClick 0x007D9404
#define OFF_MainMenuScene_onWorldClick 0x00C764B4
#define OFF_MainMenuScene_onContinueClick 0x013CE3EC
#define OFF_MainMenuScene_continueCb 0x016C06FC
#define OFF_WorldSelect_init 0x00EF165C
#define OFF_MainMenuScene_courseBtnVtable 0x01BFA348
#define OFF_OnlineManager_worldMapMeCb 0x00EBCE04
#define OFF_OnlineManager_selectWorldMapCb 0x014ED8EC
#define OFF_OnlineManager_worldMapStepsCb 0x015602E8
#define OFF_OnlineManager_worldTokenCb 0x0161DC80
#define OFF_OnlineManager_selectCharacterCb 0x00CD268C
#define OFF_OnlineManager_selectCharacterAltCb 0x007DF768
#define OFF_OnlineManager_selectCharacterIdCb 0x00A8F32C
#define OFF_OnlineManager_progBoostCb 0x00CDB5C4
#define OFF_CharacterSelect_exit 0x018A3474
#define OFF_CourseSelectScene_init 0x01422D04
#define OFF_OnlineManager_courseMeCb 0x00C7F850
#define OFF_OnlineManager_startCourse 0x009237D8
#define OFF_OnlineManager_courseTokenCb 0x008878CC
#define OFF_OnlineManager_scoreSongCb 0x00D5FE0C
#define OFF_OnlineManager_purchaseStaminaFragCb 0x00D39380
#define OFF_OnlineManager_purchaseStaminaCb 0x0196F1D8
#define OFF_OnlineManager_insightCompleteCb 0x009C8670
#define OFF_OnlineManager_getInsightState 0x00E5C758
#define OFF_CharacterSelect_onInsightClick 0x0100E9B4
#define OFF_CharacterSelect_afterInsightToggle 0x01949094
#define OFF_RenderCharUI_insightOnlineCheck1 0x01A9CFB0
#define OFF_RenderCharUI_insightSyncCheck 0x01A9CFD4
#define OFF_RenderCharUI_insightOnlineCheck2 0x01A9CFE0
#define OFF_User_getMemories 0x00AF17CC
#define OFF_ResultsCourseScene_init 0x00843D34
#define OFF_ResultsCourseScene_skipNullBtn 0x008447B0
#define OFF_ResultsCourseScene_syncClick 0x00D34D34
#define OFF_ResultsCourseScene_showContinue 0x01570408
#define OFF_CourseSelect_skipDownloadCheck 0x0190E2F8
#define OFF_GameResult_getScore 0x0096F334
#define OFF_GameResult_isClear 0x016241E8
#define OFF_Layer_ctor 0x00CC5E44
#define OFF_LoadingLayer_vtablePtr 0x01C28590
#define OFF_LoadingLayer_show 0x00BB8780
#define OFF_LoadingLayer_close 0x00F375D0
#define OFF_Ref_autorelease 0x01A88CBC
#define OFF_TopBar_addButton 0x0126C064
#define OFF_Localize 0x00AAF74C
#define OFF_Character_getFrag 0x00E0A10C
#define OFF_RenderCharUI_OnlineBranch 0x01A9BFEC
#define OFF_Result_calcRewards 0x0089E5B4
#define OFF_Reward_init 0x01866E94
#define OFF_Widget_addClickEventListener 0x11E26A8

/* Credits */

#define OFF_CREDITS_LINE 0x991BA8
#define OFF_CREATE_UI_NODE 0x83A60C

/* 存档 */

#define OFF_SEC_NOTSAVED_SET 0x1996718

/* 自动游玩 */

#define OFF_AP_SCAN 0xC0FFCC
#define OFF_AP_SKIP_NOTE 0xC1005C
#define OFF_AP_MISS_NOTE 0xC105D0
#define OFF_AP_SKIP_ARC_CHILD 0xC104F4
#define OFF_AP_MISS_ARC_CHILD 0xC10580
#define OFF_AP_HIT_FN 0x1496244
#define OFF_AP_WINDOW_NOTE 0xC105BC
#define OFF_AP_WINDOW_ARCTAP 0xC1056C
#define OFF_AP_WINDOW_TAP 0xC104B4

#define OFF_AP_VT_ARC 0x1B3F160
#define OFF_AP_VT_HOLD 0x1BA7810

/* 潜力值 */

#define OFF_RatingPanel 0x138E510
#define OFF_OfflineResult 0x188DA54

/* 潜力值动画系统 */

#define OFF_NodeUpdateTree 0xA875F0          // 结算动画：加载 csb 后必须更新一遍节点树
#define OFF_LabelSetString 0x109E76C         // Label setString(node, std::string*)
#define OFF_LabelSetColor 0x122B788          // setColor(node, Color4B*, flag)
#define OFF_MakeFadeIn 0x1A5A80C             // FadeIn(float sec)：目标 opacity 写死 255
#define OFF_MakeFadeOut 0xE5FDFC            // FadeOut(float sec)
#define OFF_MakeDelayTime 0x11DF144          // DelayTime(float sec)
#define OFF_MakeRemoveSelf 0x8BB494         // RemoveSelf(bool cleanup)
#define OFF_MakeCallFunc 0x17DCB10           // CallFunc::create(const std::function<void()>&)
#define OFF_SequenceCreate 0xE17904          // Sequence::create(FiniteTimeAction*, ...)
#define OFF_MakeMoveBy 0x8355D0              // MoveBy::create(const Vec2*, float)
#define OFF_WrapAction 0x15FB6F8             // 动作包装（把 MoveBy 包成可参与 Spawn）
#define OFF_SpawnCreate 0xCAD45C             // Spawn::create(FiniteTimeAction*, ...)
#define OFF_GetVisibleSize 0x159B6C0          // getVisibleSize —— ABI 是 void f(Size *sret /*x8*/)，必须用 naked 垫片
#define OFF_TopBarInit 0x860258              // TopBar::init(std::string, bool, bool, TopBarDelegate*, bool)：x0 = TopBar 实例
#define OFF_TopBar_showRatingChange 0xD97708 // TopBar/Result 在线结算 RatingChange.csb 动画
#define OFF_UserCellAnimateRating 0x9C2800  // UserCell::animateRatingUpdate(int)：淡出 → 重跑 setupRating → 淡入

/* 角色预设 (Loadout / Presets) */
#define OFF_GameManager_ptr 0x01C28348
#define OFF_OnlineManager_isLoggedIn 0x013F0370
#define OFF_CharacterManager_saveSelected 0x009D62CC
#define OFF_CharacterManager_getAvatarCharId 0x0096F8AC
#define OFF_CharacterSelect_onSelectAvatarSlot 0x00E34C40
#define OFF_OperatorNew 0x01AFB050
#define OFF_OperatorDelete 0x01AFB070
#define OFF_CharacterSelect_loadPresets 0x01AAB5FC
#define OFF_CharacterSelect_loadPresetsDone 0x01AAB678
#define OFF_CharacterSelect_presetCheck 0x01AAB6C0
#define OFF_CharacterSelect_presetBypassLogin 0x01AAB6C4
#define OFF_CharacterSelect_presetCheckDone 0x01AAB6D0
#define OFF_CharacterSelect_presetCheckEmpty 0x01AAB6E8
#define OFF_CharacterSelect_onSelectLoadoutSlot 0x00852054
#define OFF_CharacterSelect_onAwakenToggle 0x01472504
#define OFF_CharacterSelect_exitSkipSealLoading 0x018A3640
#define OFF_CharacterSelect_borderCheck1 0x009BECD8
#define OFF_CharacterSelect_borderCheck1Max 0x009BECE8
#define OFF_CharacterSelect_borderCheck1Normal 0x009BEEE4
#define OFF_CharacterSelect_borderCheck2 0x009BF028
#define OFF_CharacterSelect_borderCheck2Max 0x009BF038
#define OFF_CharacterSelect_borderCheck2Normal 0x009BF0E8
#define OFF_TopBar_hasPresets 0x00872A0C
#define OFF_TopBar_openPresetsDrawer 0x016BB934
#define OFF_TopBar_onPresetSlotClick 0x0132A65C
#define OFF_TopBar_selectPresetCharacter 0x00D9EA28

/* Cocos Node 虚表槽（字节偏移） */
#define OFF_VT_SET_LOCAL_Z_ORDER 0x18
#define OFF_VT_GET_SCALE 0x68
#define OFF_VT_SET_SCALE 0x80
#define OFF_VT_GET_SCALE_Y 0x88
#define OFF_VT_SET_POSITION 0x98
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
#define OFF_VT_SET_ENABLED 0x558
#define OFF_VT_SET_BLEND_FUNC 0x598
#define OFF_VT_TIMELINE_PLAY 0x50
#define OFF_VT_TIMELINE_GOTO_FRAME_AND_PAUSE 0x68
#define OFF_VT_TIMELINE_CLEAR_LAST_FRAME 0x88
#define OFF_VT_TIMELINE_ADD_FRAME_END_CB 0x120

/* Next Stage 启动动画与 Title Screen 设置项（6.1.13c 迁移至 7.3.0c） */
#define OFF_NS_SpriteCreate 0xF83410
#define OFF_NS_SpriteCreateWithTexture 0x139574C
#define OFF_NS_LayerColorCreate 0x17C8A1C
#define OFF_NS_CreateTimeline 0x94779C
#define OFF_NS_NodeStopAllActions 0xCACFA8
#define OFF_NS_FadeToCreate 0x1082E40
#define OFF_NS_ScaleToCreate1 0x169A368
#define OFF_NS_ScaleToCreate2 0x19139CC
#define OFF_NS_MoveToCreate 0x1527A78
#define OFF_NS_RepeatCreate 0xC62C04
#define OFF_NS_EaseBgScroll 0x1565C88
#define OFF_NS_EaseIconIn 0xD827C8
#define OFF_NS_EaseIconOut 0x136F4EC
#define OFF_NS_EaseCgOut 0x1A0F090
#define OFF_NS_EaseCgIn 0xEC3D18
#define OFF_NS_LayoutOffset 0x1421AAC
#define OFF_NS_ScaleHelper 0x1326644
#define OFF_NS_AudioPlayBGM 0x18ACD6C
#define OFF_NS_AudioGetTimeMs 0x10FCC54
#define OFF_NS_AudioSeekMs 0x1593274
#define OFF_NS_GetBgmPath 0x149FA3C
#define OFF_NS_GetBgmDuration 0x15DFD58
#define OFF_NS_BgmDurationTable 0x43A954
#define OFF_NS_StartScreen_init 0x1A52CD4
#define OFF_NS_StartScreen_onLoadingEnd 0xB6EC98
#define OFF_NS_StartScreen_onLoadingEndDelayed 0x11EE214
#define OFF_NS_StartScreen_preScrollCheck1 0x1596AA4
#define OFF_NS_StartScreen_preScrollCheck2 0xDD71D8
#define OFF_NS_StartScreen_preScrollAction 0xD24254
#define OFF_NS_StartScreen_hideLoading 0x11A551C
#define OFF_NS_StartScreen_startScrollDown 0xD65654
#define OFF_NS_StartScreen_startBGM 0x18AEE5C
#define OFF_NS_StartScreen_onIntroFinishOrSkip 0x17B1E38
#define OFF_NS_StartScreen_onTouchBegan 0xA7BA30
#define OFF_NS_GetBgYOffset 0x11F5274
#define OFF_NS_DestY 0x1C90C70
#define OFF_NS_TitleListSetup 0x187F6C8
#define OFF_NS_TitleListResume 0x187F710
#define OFF_NS_TitleListLoopCmp 0x187F984
#define OFF_NS_IsTitleScreenUnlocked 0x1485740
#define OFF_NS_GetTitleScreenName 0x1A2AB04
#define OFF_NS_GetTitleScreenThumbPath 0xAF4B4C
#define OFF_NS_CustomizePreview_setTitleScreen 0x197E2C0

// Next Stage 版本相关表边界与补丁/栈帧偏移
#define OFF_NS_BgmDurationMaxIdx 0x3Du
#define OFF_NS_TitleListCmpOrig 0xF100B39Fu    // cmp x28, #0x2c (11 items * 4)
#define OFF_NS_TitleListCmpPatched 0xF100C39Fu // cmp x28, #0x30 (12 items * 4)
#define OFF_NS_TitleIds(ns_id) {0, 11, 9, (ns_id), 1, 2, 3, 4, 5, 6, 7, 8}
#define OFF_NS_TitleList_FP_OFF1 0x70
#define OFF_NS_TitleList_FP_OFF2 0xc8
#define OFF_NS_TitleList_SP_OFF1 0xf0
#define OFF_NS_TitleList_SP_OFF2 0x20
#define OFF_NS_TitleList_SP_STORE 0x28

/* 曲目预览覆盖 */

#define OFF_PlaySongPreview 0x850ED0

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
    {"over", 40, 75, 101, 0, 0},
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

/* 角色与搭档信息 (character_stats 规范) */

struct CharInfo
{
    int8_t character_id; // -128 ~ 127
    float over, prog, frag;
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
    {103, 78, 50, 82, false, "skill_nonoka_winter", ""}
};

inline constexpr int g_char_num = (int)(sizeof(g_char_info) / sizeof(g_char_info[0]));

/* 伪在线可配置常量 */

#define FAKE_INITIAL_STAMINA 12
#define FAKE_INITIAL_MEMORIES 0
#define FAKE_MAX_MEMORIES 99999
#define FAKE_INITIAL_BYPASS_TICKET 0
#define FAKE_USER_CODE "000000000"
#define FAKE_MAX_FRIENDS 30
#define FAKE_OFFLINE_EMAIL "contact@lowiro.com" // usually useless

#define FAKE_SENDING_DELAY_MU 1.6
#define FAKE_SENDING_DELAY_SIGMA 0.8
#define FAKE_SENDING_DELAY_HALF_RANGE 0.5

#define FAKE_SYNC_LOADING_MU 2
#define FAKE_SYNC_LOADING_SIGMA 0.8
#define FAKE_SYNC_LOADING_HALF_RANGE 0.5

#define FAKE_USER_ID (-1)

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
    "online_banner_2027_01",
};

inline constexpr int g_all_banner_count =
    static_cast<int>(sizeof(g_all_banner_names) / sizeof(g_all_banner_names[0]));

/* 课题模式 */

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

/* 世界模式地图数据 */

inline constexpr char kWorldMapsJson[] = R"JSON([{"map_id":"hikari_art","chapter":1,"coordinate":"-270,150","step_count":91,"curr_position":90,"stamina_cost":0,"available_from":-1,"available_to":-1,"rewards":[{"items":[{"type":"core","id":"core_hollow","amount":5}],"position":90}]},{"map_id":"hikari_happy","chapter":1,"coordinate":"270,150","step_count":156,"curr_position":155,"stamina_cost":0,"available_from":-1,"available_to":-1,"rewards":[{"items":[{"type":"core","id":"core_hollow","amount":5}],"position":155}]},{"map_id":"tairitsu_arcs","chapter":1,"coordinate":"-270,-150","step_count":156,"curr_position":155,"stamina_cost":0,"available_from":-1,"available_to":-1,"rewards":[{"items":[{"type":"core","id":"core_desolate","amount":5}],"position":155}]},{"map_id":"tairitsu_tech","chapter":1,"coordinate":"270,-150","step_count":91,"curr_position":90,"stamina_cost":0,"available_from":-1,"available_to":-1,"rewards":[{"items":[{"type":"core","id":"core_desolate","amount":5}],"position":90}]},{"map_id":"axiumcrisis","chapter":1,"coordinate":"500,0","step_count":61,"curr_position":60,"stamina_cost":0,"available_from":-1,"available_to":-1,"rewards":[{"items":[{"id":"6","type":"character"}],"position":60}]},{"map_id":"grievouslady","chapter":1,"coordinate":"0,0","step_count":21,"curr_position":20,"stamina_cost":0,"available_from":-1,"available_to":-1,"rewards":[{"items":[{"id":"7","type":"character"}],"position":20}]},{"map_id":"lanota","chapter":2,"coordinate":"460,-160","step_count":35,"curr_position":34,"stamina_cost":1,"available_from":-1,"available_to":-1,"rewards":[{"items":[{"id":"9","type":"character"}],"position":34}]},{"map_id":"nijuusei_light","chapter":2,"coordinate":"-300,100","step_count":37,"curr_position":36,"stamina_cost":1,"available_from":-1,"available_to":-1,"rewards":[{"items":[{"type":"core","id":"core_binary","amount":5}],"position":36}]},{"map_id":"nijuusei_conflict","chapter":2,"coordinate":"300,100","step_count":51,"curr_position":50,"stamina_cost":1,"available_from":-1,"available_to":-1,"rewards":[{"items":[{"type":"core","id":"core_binary","amount":5}],"position":50}]},{"map_id":"extra_originals","chapter":2,"coordinate":"-150,-200","step_count":101,"curr_position":100,"stamina_cost":0,"available_from":-1,"available_to":-1,"rewards":[{"items":[{"type":"core","id":"core_crimson","amount":5}],"position":100}]},{"map_id":"guardina","chapter":2,"coordinate":"-460,-160","step_count":35,"curr_position":34,"stamina_cost":1,"available_from":-1,"available_to":-1,"rewards":[{"items":[{"id":"guardina","type":"world_song"}],"position":34}]},{"map_id":"etherstrike","chapter":3,"coordinate":"0,-40","step_count":36,"curr_position":35,"stamina_cost":0,"available_from":-1,"available_to":-1,"rewards":[{"items":[{"id":"14","type":"character"}],"position":35}]},{"map_id":"fractureray","chapter":3,"coordinate":"0,160","step_count":23,"curr_position":22,"stamina_cost":0,"available_from":-1,"available_to":-1,"rewards":[{"items":[{"id":"15","type":"character"}],"position":22}]},{"map_id":"chapter3_light","chapter":3,"coordinate":"-500,100","step_count":76,"curr_position":75,"stamina_cost":0,"available_from":-1,"available_to":-1,"rewards":[{"items":[{"type":"core","id":"core_hollow","amount":5}],"position":75}]},{"map_id":"chapter3_conflict","chapter":3,"coordinate":"-280,0","step_count":85,"curr_position":84,"stamina_cost":0,"available_from":-1,"available_to":-1,"rewards":[{"items":[{"type":"core","id":"core_desolate","amount":5}],"position":84}]},{"map_id":"chapter3_conflict_2","chapter":3,"coordinate":"-160,-180","step_count":51,"curr_position":50,"stamina_cost":0,"available_from":-1,"available_to":-1,"rewards":[{"items":[{"type":"core","id":"core_ambivalent","amount":5}],"position":50}]},{"map_id":"auxesia_event_2","chapter":9,"coordinate":"-200, -240","step_count":176,"curr_position":175,"available_from":-1,"available_to":-1,"rewards":[{"items":[{"type":"core","id":"core_generic","amount":1}],"position":175}]},{"map_id":"tonesphere","chapter":3,"coordinate":"500,100","step_count":38,"curr_position":37,"stamina_cost":1,"available_from":-1,"available_to":-1,"rewards":[{"items":[{"id":"18","type":"character"}],"position":37}]},{"map_id":"phantasia_event","chapter":9,"coordinate":"-440,-150","step_count":86,"curr_position":85,"available_from":-1,"available_to":-1,"rewards":[{"items":[{"type":"core","id":"core_generic","amount":2}],"position":85}]},{"map_id":"groovecoaster","chapter":3,"coordinate":"280,0","step_count":46,"curr_position":45,"stamina_cost":1,"available_from":-1,"available_to":-1,"rewards":[{"items":[{"id":"22","type":"character"}],"position":45}]},{"map_id":"solitarydream","chapter":5,"coordinate":"-250,0","step_count":10,"curr_position":9,"stamina_cost":1,"available_from":-1,"available_to":-1,"rewards":[{"items":[{"id":"solitarydream","type":"world_song"}],"position":9}]},{"map_id":"zettai","chapter":4,"coordinate":"-100,115","step_count":26,"curr_position":25,"stamina_cost":1,"available_from":-1,"available_to":-1,"rewards":[{"items":[{"id":"23","type":"character"}],"position":25}]},{"map_id":"chapter4_ripples","chapter":4,"coordinate":"-280,-150","step_count":84,"curr_position":83,"stamina_cost":0,"available_from":-1,"available_to":-1,"rewards":[{"items":[{"type":"core","id":"core_hollow","amount":5}],"position":83}]},{"map_id":"chapter4_waves","chapter":4,"coordinate":"-480,-150","step_count":51,"curr_position":50,"stamina_cost":0,"available_from":-1,"available_to":-1,"rewards":[{"items":[{"type":"core","id":"core_course_skip_purchase","amount":1}],"position":50}]},{"map_id":"chunithm","chapter":4,"coordinate":"480,150","step_count":28,"curr_position":27,"stamina_cost":1,"available_from":-1,"available_to":-1,"rewards":[{"items":[{"id":"24","type":"character"}],"position":27}]},{"map_id":"omatsuri","chapter":4,"coordinate":"280,150","step_count":21,"curr_position":20,"stamina_cost":1,"available_from":-1,"available_to":-1,"rewards":[{"items":[{"type":"core","id":"core_generic","amount":2}],"position":20}]},{"map_id":"chapter4_the_calm","chapter":4,"coordinate":"-380,20","step_count":167,"curr_position":166,"stamina_cost":0,"available_from":-1,"available_to":-1,"rewards":[{"items":[{"type":"core","id":"core_sunset","amount":5}],"position":166}]},{"map_id":"gloryroad","chapter":4,"coordinate":"380,-20","step_count":28,"curr_position":27,"stamina_cost":1,"available_from":-1,"available_to":-1,"rewards":[{"items":[{"type":"core","id":"core_crimson","amount":5}],"position":27}]},{"map_id":"corpssansorganes","chapter":2,"coordinate":"-120,200","step_count":42,"curr_position":41,"stamina_cost":1,"available_from":-1,"available_to":-1,"rewards":[{"items":[{"type":"core","id":"core_ambivalent","amount":5}],"position":41}]},{"map_id":"phantasia_uncap_event","chapter":9,"coordinate":"440,-150","step_count":62,"curr_position":61,"available_from":-1,"available_to":-1,"rewards":[{"items":[{"type":"fragment","amount":180}],"position":61}]},{"map_id":"eden","chapter":8,"coordinate":"-420,-150","step_count":14,"curr_position":13,"available_from":-1,"available_to":-1,"rewards":[{"items":[{"id":"71","type":"character"}],"position":13}]},{"map_id":"hotarubinoyuki","chapter":8,"coordinate":"270,100","step_count":40,"curr_position":39,"available_from":-1,"available_to":-1,"rewards":[{"items":[{"type":"core","id":"core_sunset","amount":5}],"position":39}]},{"map_id":"desive","chapter":8,"coordinate":"-270,100","step_count":19,"curr_position":18,"available_from":-1,"available_to":-1,"rewards":[{"items":[{"id":"desive","type":"world_song"}],"position":18}]},{"map_id":"nihil","chapter":8,"coordinate":"-140,-150","step_count":18,"curr_position":17,"available_from":-1,"available_to":-1,"rewards":[{"items":[{"type":"core","id":"core_serene","amount":5}],"position":17}]},{"map_id":"rotaeno","chapter":8,"coordinate":"140,-150","step_count":24,"curr_position":23,"available_from":-1,"available_to":-1,"rewards":[{"items":[{"id":"76","type":"character"}],"position":23}]},{"map_id":"ongeki_append_2","chapter":9,"coordinate":"-460,80","step_count":31,"curr_position":30,"available_from":-1,"available_to":-1,"rewards":[{"items":[{"id":"80","type":"character"}],"position":30}]},{"map_id":"lephon_nell","chapter":9,"coordinate":"0,-20","step_count":3,"curr_position":2,"stamina_cost":0,"available_from":-1,"available_to":-1,"rewards":[{"items":[{"id":"78","type":"character"}],"position":2}]},{"map_id":"kop_hikari_selene","chapter":9,"coordinate":"460,80","step_count":17,"curr_position":16,"available_from":-1,"available_to":-1,"rewards":[{"items":[{"id":"85","type":"character"}],"position":16}]},{"map_id":"djmax","chapter":9,"coordinate":"-240,140","step_count":27,"curr_position":26,"available_from":-1,"available_to":-1,"rewards":[{"items":[{"id":"86","type":"character"}],"position":26}]},{"map_id":"djmax_append_1","chapter":9,"coordinate":"240,140","step_count":23,"curr_position":22,"available_from":-1,"available_to":-1,"rewards":[{"items":[{"id":"88","type":"character"}],"position":22}]},{"map_id":"anima","chapter":9,"coordinate":"-220, -55","step_count":34,"curr_position":33,"available_from":-1,"available_to":-1,"rewards":[{"items":[{"type":"core","id":"core_alluring","amount":5}],"position":33}]},{"map_id":"anima_append_1","chapter":9,"coordinate":"220, -55","step_count":20,"curr_position":19,"available_from":-1,"available_to":-1,"rewards":[{"items":[{"type":"core","id":"core_alluring","amount":5}],"position":19}]},{"map_id":"acheron","chapter":9,"coordinate":"0, 170","step_count":28,"curr_position":27,"available_from":-1,"available_to":-1,"rewards":[{"items":[{"id":"90","type":"character"}],"position":27}]},{"map_id":"nextstage","chapter":9,"coordinate":"200,-240","step_count":13,"curr_position":12,"available_from":-1,"available_to":-1,"rewards":[{"items":[{"id":"92","type":"character"}],"position":12}]},{"map_id":"megarex","chapter":10,"coordinate":"-200,150","step_count":11,"curr_position":10,"available_from":-1,"available_to":-1,"rewards":[{"items":[{"id":"96","type":"character"}],"position":10}]},{"map_id":"diein","chapter":10,"coordinate":"200,150","step_count":21,"curr_position":20,"available_from":-1,"available_to":-1,"rewards":[{"items":[{"id":"diein","type":"world_song"}],"position":20}]},{"map_id":"diversesystem","chapter":10,"coordinate":"-200,-150","step_count":11,"curr_position":10,"available_from":-1,"available_to":-1,"rewards":[{"items":[{"id":"101","type":"character"}],"position":10}]},{"map_id":"arknights","chapter":10,"coordinate":"200,-150","step_count":30,"curr_position":29,"available_from":-1,"available_to":-1,"rewards":[{"items":[{"type":"core","id":"core_arknights","amount":10}],"position":29}]},{"map_id":"renegadeark","chapter":10,"coordinate":"0,0","step_count":19,"curr_position":18,"available_from":-1,"available_to":-1,"rewards":[{"items":[{"id":"renegadeark","type":"world_song"}],"position":18}]},{"map_id":"avantraze_event","chapter":2,"coordinate":"120,200","step_count":76,"curr_position":75,"stamina_cost":1,"available_from":-1,"available_to":-1,"rewards":[{"items":[{"id":"33","type":"character"}],"position":75}]},{"map_id":"carminescythe_event","chapter":6,"coordinate":"-300,-183","step_count":116,"curr_position":115,"available_from":-1,"available_to":-1,"rewards":[{"items":[{"type":"core","id":"core_generic","amount":2}],"position":115}]},{"map_id":"winter_event_2018","chapter":2,"coordinate":"150,-200","step_count":81,"curr_position":80,"stamina_cost":1,"available_from":-1,"available_to":-1,"rewards":[{"items":[{"type":"core","id":"core_generic","amount":2}],"position":80}],"custom_bg":"winter"},{"map_id":"blrink","chapter":5,"coordinate":"250,0","step_count":17,"curr_position":16,"stamina_cost":1,"available_from":-1,"available_to":-1,"rewards":[{"items":[{"id":"blrink","type":"world_song"}],"position":16}]},{"map_id":"tempestissimo","chapter":5,"coordinate":"-150,200","step_count":16,"curr_position":15,"stamina_cost":0,"available_from":-1,"available_to":-1,"rewards":[{"items":[{"type":"fragment","amount":1000}],"position":15}]},{"map_id":"chapter_1_scenery","chapter":1,"coordinate":"-500,0","step_count":51,"curr_position":0,"is_repeatable":true,"available_from":-1,"available_to":-1,"rewards":[{"items":[{"type":"world_unlock","id":"scenery_chap1"}],"position":5},{"items":[{"type":"fragment","amount":70}],"position":10},{"items":[{"type":"fragment","amount":80}],"position":15},{"items":[{"type":"fragment","amount":90}],"position":20},{"items":[{"type":"fragment","amount":100}],"position":25},{"items":[{"type":"fragment","amount":110}],"position":30},{"items":[{"type":"fragment","amount":120}],"position":35},{"items":[{"type":"fragment","amount":130}],"position":40},{"items":[{"type":"fragment","amount":250}],"position":50}]},{"map_id":"chapter_2_scenery","chapter":2,"coordinate":"0,-50","step_count":51,"curr_position":0,"is_repeatable":true,"available_from":-1,"available_to":-1,"rewards":[{"items":[{"type":"world_unlock","id":"scenery_chap2"}],"position":5},{"items":[{"type":"fragment","amount":100}],"position":11},{"items":[{"type":"fragment","amount":100}],"position":12},{"items":[{"type":"fragment","amount":100}],"position":13},{"items":[{"type":"fragment","amount":100}],"position":14},{"items":[{"type":"fragment","amount":100}],"position":31},{"items":[{"type":"fragment","amount":100}],"position":32},{"items":[{"type":"fragment","amount":100}],"position":33},{"items":[{"type":"fragment","amount":100}],"position":34},{"items":[{"type":"fragment","amount":150}],"position":50}]},{"map_id":"chapter_3_scenery","chapter":3,"coordinate":"160,-180","step_count":17,"curr_position":0,"is_repeatable":true,"available_from":-1,"available_to":-1,"rewards":[{"items":[{"type":"world_unlock","id":"scenery_chap3"}],"position":5},{"items":[{"type":"fragment","amount":400}],"position":16}]},{"map_id":"chapter_4_scenery","chapter":4,"coordinate":"100,-115","step_count":101,"curr_position":0,"is_repeatable":true,"available_from":-1,"available_to":-1,"rewards":[{"items":[{"type":"world_unlock","id":"scenery_chap4"}],"position":5},{"items":[{"type":"fragment","amount":2000}],"position":100}]},{"map_id":"chapter_5_scenery","chapter":5,"coordinate":"0,-200","step_count":31,"curr_position":0,"is_repeatable":true,"available_from":-1,"available_to":-1,"rewards":[{"items":[{"type":"world_unlock","id":"scenery_chap5"}],"position":5},{"items":[{"type":"fragment","amount":250}],"position":10},{"items":[{"type":"fragment","amount":250}],"position":20},{"items":[{"type":"fragment","amount":500}],"position":30}]},{"map_id":"byd_goodtek","chapter":1001,"coordinate":"900,650","step_count":6,"curr_position":5,"stamina_cost":1,"available_from":-1,"available_to":-1,"rewards":[{"items":[{"id":"goodtek3","type":"world_song"}],"position":33}],"is_beyond":true,"beyond_health":250,"curr_capture":250,"character_affinity":[0,1],"affinity_multiplier":[2.5,1.5]},{"map_id":"byd_vexaria","chapter":1001,"coordinate":"650,400","step_count":3,"curr_position":2,"stamina_cost":1,"available_from":-1,"available_to":-1,"rewards":[{"items":[{"id":"vexaria3","type":"world_song"}],"position":46}],"is_beyond":true,"beyond_health":150,"curr_capture":150,"character_affinity":[0,1],"affinity_multiplier":[2.5,1.5]},{"map_id":"byd_fairytale","chapter":1001,"coordinate":"400,650","step_count":3,"curr_position":2,"stamina_cost":1,"available_from":-1,"available_to":-1,"rewards":[{"items":[{"id":"fairytale3","type":"world_song"}],"position":55}],"is_beyond":true,"beyond_health":200,"curr_capture":200,"character_affinity":[0,1],"affinity_multiplier":[2.5,1.5]},{"map_id":"byd_infinityheaven","chapter":1001,"coordinate":"650,900","step_count":9,"curr_position":8,"stamina_cost":1,"available_from":-1,"available_to":-1,"rewards":[{"items":[{"id":"infinityheaven3","type":"world_song"}],"position":8}],"is_beyond":true,"beyond_health":200,"curr_capture":200,"character_affinity":[0,1],"affinity_multiplier":[2.5,1.5]},{"map_id":"carminescythe_uncap_event","chapter":6,"coordinate":"300,150","step_count":97,"curr_position":96,"available_from":-1,"available_to":-1,"rewards":[{"items":[{"type":"core","id":"core_scarlet","amount":5}],"position":96}]},{"map_id":"byd_purgatorium","chapter":1001,"coordinate":"-900,-650","step_count":5,"curr_position":4,"stamina_cost":1,"available_from":-1,"available_to":-1,"rewards":[{"items":[{"id":"purgatorium3","type":"world_song"}],"position":37}],"is_beyond":true,"beyond_health":200,"curr_capture":200,"character_affinity":[13,1],"affinity_multiplier":[2.6,1.6]},{"map_id":"byd_dement","chapter":1001,"coordinate":"-400,-650","step_count":4,"curr_position":3,"stamina_cost":1,"available_from":-1,"available_to":-1,"rewards":[{"items":[{"id":"dement3","type":"world_song"}],"position":43}],"is_beyond":true,"beyond_health":250,"curr_capture":250,"character_affinity":[13,1],"affinity_multiplier":[2.6,1.6]},{"map_id":"byd_lumia","chapter":1001,"coordinate":"400,-650","step_count":6,"curr_position":5,"stamina_cost":1,"available_from":-1,"available_to":-1,"rewards":[{"items":[{"id":"lumia3","type":"world_song"}],"position":37}],"is_beyond":true,"beyond_health":150,"curr_capture":150,"character_affinity":[0,15,14,16],"affinity_multiplier":[2.4,1.9,2.4,2.9]},{"map_id":"alice","chapter":5,"coordinate":"-350,-200","step_count":13,"curr_position":12,"stamina_cost":1,"available_from":-1,"available_to":-1,"rewards":[{"items":[{"id":"39","type":"character"}],"position":12}]},{"map_id":"ongeki","chapter":5,"coordinate":"350,-200","step_count":41,"curr_position":40,"stamina_cost":1,"available_from":-1,"available_to":-1,"rewards":[{"items":[{"id":"40","type":"character"}],"position":40}]},{"map_id":"byd_moonheart","chapter":1001,"coordinate":"900,-650","step_count":8,"curr_position":7,"stamina_cost":1,"available_from":-1,"available_to":-1,"rewards":[{"items":[{"id":"moonheart3","type":"world_song"}],"position":7}],"is_beyond":true,"beyond_health":200,"curr_capture":200,"character_affinity":[4],"affinity_multiplier":[2.6]},{"map_id":"observer","chapter":6,"coordinate":"-400,-16","step_count":7,"curr_position":6,"available_from":-1,"available_to":-1,"rewards":[{"items":[{"id":"45","type":"character"}],"position":6}]},{"map_id":"byd_lostcivilization","chapter":1001,"coordinate":"-650,-900","step_count":7,"curr_position":6,"stamina_cost":1,"available_from":-1,"available_to":-1,"rewards":[{"items":[{"id":"lostcivilization3","type":"world_song"}],"position":24}],"is_beyond":true,"beyond_health":250,"curr_capture":250,"character_affinity":[0,1],"affinity_multiplier":[1.9,1.9]},{"map_id":"byd_nexttoyou","chapter":1001,"coordinate":"650,-900","step_count":5,"curr_position":4,"stamina_cost":1,"available_from":-1,"available_to":-1,"rewards":[{"items":[{"id":"nexttoyou3","type":"world_song"}],"position":33}],"is_beyond":true,"beyond_health":150,"curr_capture":150,"character_affinity":[11,12],"affinity_multiplier":[2.5,1.7]},{"map_id":"byd_laqryma","chapter":1001,"coordinate":"-650,900","step_count":4,"curr_position":3,"stamina_cost":1,"available_from":-1,"available_to":-1,"rewards":[{"items":[{"id":"laqryma3","type":"world_song"}],"position":57}],"is_beyond":true,"beyond_health":200,"curr_capture":200,"character_affinity":[34],"affinity_multiplier":[6]},{"map_id":"byd_bookmaker","chapter":1001,"coordinate":"-650,-650","step_count":31,"curr_position":30,"stamina_cost":1,"available_from":-1,"available_to":-1,"rewards":[{"items":[{"id":"bookmaker3","type":"world_song"}],"position":90}],"is_beyond":true,"beyond_health":300,"curr_capture":300,"character_affinity":[23,34,47],"affinity_multiplier":[1.3,5,3.8]},{"map_id":"seclusion","chapter":6,"coordinate":"0,-16","step_count":7,"curr_position":6,"available_from":-1,"available_to":-1,"rewards":[{"items":[{"id":"seclusion","type":"world_song"}],"position":6}]},{"map_id":"wacca","chapter":6,"coordinate":"400,-16","step_count":17,"curr_position":16,"available_from":-1,"available_to":-1,"rewards":[{"items":[{"id":"48","type":"character"}],"position":16}]},{"map_id":"byd_quonwacca","chapter":1001,"coordinate":"-650,650","step_count":6,"curr_position":5,"stamina_cost":1,"available_from":-1,"available_to":-1,"rewards":[{"items":[{"id":"quonwacca3","type":"world_song"}],"position":7}],"is_beyond":true,"beyond_health":250,"curr_capture":250,"character_affinity":[48,49],"affinity_multiplier":[2.1,2.5]},{"map_id":"byd_lastendconductor","chapter":1001,"coordinate":"-400,650","step_count":5,"curr_position":4,"stamina_cost":1,"available_from":-1,"available_to":-1,"rewards":[{"items":[{"id":"lastendconductor3","type":"world_song"}],"position":16}],"is_beyond":true,"beyond_health":250,"curr_capture":250},{"map_id":"chapter6_binary","chapter":6,"coordinate":"500,150","step_count":21,"curr_position":20,"available_from":-1,"available_to":-1,"rewards":[{"items":[{"type":"core","id":"core_binary","amount":5}],"position":20}]},{"map_id":"byd_chain_1_1","chapter":1001,"coordinate":"238,15","step_count":5,"curr_position":4,"stamina_cost":3,"available_from":-1,"available_to":-1,"rewards":[{"items":[{"id":"kanagawa3","type":"world_song"}],"position":8}],"is_beyond":true,"beyond_health":160,"curr_capture":160,"character_affinity":[0,14,15,16],"affinity_multiplier":[2.4,2.5,2,2.9]},{"map_id":"byd_chain_1_2","chapter":1001,"coordinate":"147,-230","step_count":8,"curr_position":7,"stamina_cost":3,"available_from":-1,"available_to":-1,"rewards":[{"items":[{"id":"qualia3","type":"world_song"}],"position":7}],"is_beyond":true,"beyond_health":220,"curr_capture":220,"character_affinity":[1,6,7,17],"affinity_multiplier":[1.8,1.5,1.9,2.1]},{"map_id":"byd_chain_1_3","chapter":1001,"coordinate":"-147,-230","step_count":4,"curr_position":3,"stamina_cost":3,"available_from":-1,"available_to":-1,"rewards":[{"items":[{"id":"antithese3","type":"world_song"}],"position":51}],"is_beyond":true,"beyond_health":280,"curr_capture":280,"character_affinity":[23,45],"affinity_multiplier":[1.6,1.9]},{"map_id":"byd_chain_1_4","chapter":1001,"coordinate":"-238,15","step_count":36,"curr_position":35,"stamina_cost":3,"available_from":-1,"available_to":-1,"rewards":[{"items":[{"id":"heavensdoor3","type":"world_song"}],"position":34}],"is_beyond":true,"beyond_health":340,"curr_capture":340},{"map_id":"byd_chain_1_5","chapter":1001,"coordinate":"0,230","step_count":2,"curr_position":1,"stamina_cost":3,"available_from":-1,"available_to":-1,"rewards":[{"items":[{"id":"pragmatism3","type":"world_song"}],"position":12}],"is_beyond":true,"beyond_health":400,"curr_capture":400,"character_affinity":[7,15],"affinity_multiplier":[1.9,2]},{"map_id":"dividedheart","chapter":6,"coordinate":"-100,-183","step_count":11,"curr_position":10,"available_from":-1,"available_to":-1,"rewards":[{"items":[{"id":"99","type":"character"}],"position":10}]},{"map_id":"musedash","chapter":6,"coordinate":"100,-183","step_count":17,"curr_position":16,"available_from":-1,"available_to":-1,"rewards":[{"items":[{"id":"53","type":"character"}],"position":16}]},{"map_id":"chapter6_refracting","chapter":6,"coordinate":"-100,150","step_count":88,"curr_position":87,"stamina_cost":1,"available_from":-1,"available_to":-1,"rewards":[{"items":[{"id":"nekonote","type":"world_song"}],"position":87}]},{"map_id":"chapter_6_scenery","chapter":6,"coordinate":"-500,-183","step_count":61,"curr_position":0,"is_repeatable":true,"available_from":-1,"available_to":-1,"rewards":[{"items":[{"type":"world_unlock","id":"scenery_chap6"}],"position":5},{"items":[{"type":"fragment","amount":666}],"position":15},{"items":[{"type":"fragment","amount":666}],"position":25},{"items":[{"type":"fragment","amount":666}],"position":35},{"items":[{"type":"fragment","amount":666}],"position":45},{"items":[{"type":"fragment","amount":666}],"position":55},{"items":[{"type":"fragment","amount":666}],"position":60}]},{"map_id":"arcahv","chapter":5,"coordinate":"150,200","step_count":3,"curr_position":2,"stamina_cost":0,"available_from":-1,"available_to":-1,"rewards":[{"items":[{"id":"arcahv","type":"world_song"}],"position":2}]},{"map_id":"byd_ignotus","chapter":1001,"coordinate":"0,1000","step_count":5,"curr_position":4,"stamina_cost":1,"available_from":-1,"available_to":-1,"rewards":[{"items":[{"id":"ignotus3","type":"world_song"}],"position":5}],"is_beyond":true,"beyond_health":250,"curr_capture":250,"character_affinity":[7,15],"affinity_multiplier":[1.9,2]},{"map_id":"byd_redandblue","chapter":1001,"coordinate":"1000,0","step_count":5,"curr_position":4,"stamina_cost":1,"available_from":-1,"available_to":-1,"rewards":[{"items":[{"id":"redandblue3","type":"world_song"}],"position":5}],"is_beyond":true,"beyond_health":300,"curr_capture":300,"character_affinity":[2,3,23],"affinity_multiplier":[3.2,2,1.6]},{"map_id":"byd_singularity","chapter":1001,"coordinate":"0,-1000","step_count":5,"curr_position":4,"stamina_cost":1,"available_from":-1,"available_to":-1,"rewards":[{"items":[{"id":"singularity3","type":"world_song"}],"position":5}],"is_beyond":true,"beyond_health":250,"curr_capture":250,"character_affinity":[12,45],"affinity_multiplier":[1.7,1.9]},{"map_id":"byd_dropdead","chapter":1001,"coordinate":"-1000,0","step_count":5,"curr_position":4,"stamina_cost":1,"available_from":-1,"available_to":-1,"rewards":[{"items":[{"id":"dropdead3","type":"world_song"}],"position":5}],"is_beyond":true,"beyond_health":250,"curr_capture":250,"character_affinity":[39,54],"affinity_multiplier":[1.6,1.5]},{"map_id":"chapter6_reflecting","chapter":6,"coordinate":"100,150","step_count":58,"curr_position":57,"stamina_cost":1,"available_from":-1,"available_to":-1,"rewards":[{"items":[{"type":"core","id":"core_course_skip_purchase","amount":1}],"position":57}]},{"map_id":"byd_merlin","chapter":1001,"coordinate":"650,-400","step_count":4,"curr_position":3,"stamina_cost":1,"available_from":-1,"available_to":-1,"rewards":[{"items":[{"id":"merlin3","type":"world_song"}],"position":23}],"is_beyond":true,"beyond_health":150,"curr_capture":150,"character_affinity":[21,22,46],"affinity_multiplier":[3.2,2,2.5]},{"map_id":"byd_omakeno","chapter":1001,"coordinate":"-900,650","step_count":4,"curr_position":3,"stamina_cost":1,"available_from":-1,"available_to":-1,"rewards":[{"items":[{"id":"omakeno3","type":"world_song"}],"position":13}],"is_beyond":true,"beyond_health":250,"curr_capture":250,"character_affinity":[21,22,46],"affinity_multiplier":[3.2,2,2.5]},{"map_id":"base_memory","chapter":7,"coordinate":"-500,-160","step_count":46,"curr_position":45,"stamina_cost":1,"available_from":-1,"available_to":-1,"rewards":[{"items":[{"id":"trapcrow","type":"world_song"}],"position":45}]},{"map_id":"eternal_memory","chapter":7,"coordinate":"-300,-160","step_count":66,"curr_position":65,"stamina_cost":1,"available_from":-1,"available_to":-1,"rewards":[{"items":[{"type":"core","id":"core_course_skip_purchase","amount":1}],"position":65}]},{"map_id":"vicious_memory","chapter":7,"coordinate":"-100,-160","step_count":61,"curr_position":60,"stamina_cost":1,"available_from":-1,"available_to":-1,"rewards":[{"items":[{"type":"core","id":"core_generic","amount":4}],"position":60}]},{"map_id":"luminous_memory","chapter":7,"coordinate":"100,-160","step_count":36,"curr_position":35,"stamina_cost":1,"available_from":-1,"available_to":-1,"rewards":[{"items":[{"type":"core","id":"core_generic","amount":4}],"position":35}]},{"map_id":"adverse_memory","chapter":7,"coordinate":"300,-160","step_count":17,"curr_position":16,"stamina_cost":1,"available_from":-1,"available_to":-1,"rewards":[{"items":[{"type":"core","id":"core_course_skip_purchase","amount":1}],"position":16}]},{"map_id":"black_memory","chapter":7,"coordinate":"500,-160","step_count":36,"curr_position":35,"stamina_cost":1,"available_from":-1,"available_to":-1,"rewards":[{"items":[{"type":"core","id":"core_generic","amount":4}],"position":35}]},{"map_id":"final_memory","chapter":7,"coordinate":"0,160","step_count":19,"curr_position":18,"stamina_cost":1,"available_from":-1,"available_to":-1,"rewards":[{"items":[{"type":"core","id":"core_generic","amount":10}],"position":18}]},{"map_id":"scenery_memory","chapter":7,"coordinate":"285,0","step_count":7,"curr_position":6,"available_from":-1,"available_to":-1,"rewards":[{"items":[{"type":"world_unlock","id":"scenery_chap7"}],"position":6}]},{"map_id":"ongeki_append_1","chapter":7,"coordinate":"-285,0","step_count":41,"curr_position":40,"available_from":-1,"available_to":-1,"rewards":[{"items":[{"id":"56","type":"character"}],"position":40}]},{"map_id":"byd_freefall","chapter":1001,"coordinate":"-650,-400","step_count":4,"curr_position":3,"stamina_cost":1,"available_from":-1,"available_to":-1,"rewards":[{"items":[{"id":"freefall3","type":"world_song"}],"position":5}],"is_beyond":true,"beyond_health":250,"curr_capture":250,"character_affinity":[58,30],"affinity_multiplier":[1.7,3]},{"map_id":"byd_partyvinyl","chapter":1001,"coordinate":"650,-650","step_count":5,"curr_position":4,"stamina_cost":1,"available_from":-1,"available_to":-1,"rewards":[{"items":[{"id":"partyvinyl3","type":"world_song"}],"position":4}],"is_beyond":true,"beyond_health":250,"curr_capture":250,"character_affinity":[59,2,20],"affinity_multiplier":[3,3.1,2.3]},{"map_id":"nullapophenia","chapter":7,"coordinate":"475,0","step_count":14,"curr_position":13,"available_from":-1,"available_to":-1,"rewards":[{"items":[{"id":"61","type":"character"}],"position":13}]},{"map_id":"maimai_append_1","chapter":7,"coordinate":"-475,0","step_count":33,"curr_position":32,"available_from":-1,"available_to":-1,"rewards":[{"items":[{"id":"63","type":"character"}],"position":32}]},{"map_id":"byd_trappola","chapter":1001,"coordinate":"-650,400","step_count":5,"curr_position":4,"stamina_cost":1,"available_from":-1,"available_to":-1,"rewards":[{"items":[{"id":"trappola3","type":"world_song"}],"position":20}],"is_beyond":true,"beyond_health":250,"curr_capture":250,"character_affinity":[10,37,7],"affinity_multiplier":[3,2.7,1.8]},{"map_id":"byd_shadesoflight","chapter":1001,"coordinate":"650,650","step_count":6,"curr_position":5,"stamina_cost":1,"available_from":-1,"available_to":-1,"rewards":[{"items":[{"id":"shadesoflight3","type":"world_song"}],"position":15}],"is_beyond":true,"beyond_health":200,"curr_capture":200,"character_affinity":[0,1],"affinity_multiplier":[2.5,1.5]},{"map_id":"byd_teriqma","chapter":1001,"coordinate":"-400,400","step_count":14,"curr_position":13,"stamina_cost":1,"available_from":-1,"available_to":-1,"rewards":[{"items":[{"id":"teriqma3","type":"world_song"}],"position":13}],"is_beyond":true,"beyond_health":200,"curr_capture":200,"character_affinity":[36],"affinity_multiplier":[2.1]},{"map_id":"byd_impact","chapter":1001,"coordinate":"400,-400","step_count":4,"curr_position":3,"stamina_cost":1,"available_from":-1,"available_to":-1,"rewards":[{"items":[{"id":"impact3","type":"world_song"}],"position":13}],"is_beyond":true,"beyond_health":250,"curr_capture":250,"character_affinity":[41,66,67],"affinity_multiplier":[2.2,2.7,2.3]},{"map_id":"cytusii","chapter":7,"coordinate":"-95,0","step_count":31,"curr_position":30,"available_from":-1,"available_to":-1,"rewards":[{"items":[{"id":"69","type":"character"}],"position":30}]},{"map_id":"cytusii_append_1","chapter":7,"coordinate":"95,0","step_count":51,"curr_position":50,"available_from":-1,"available_to":-1,"rewards":[{"items":[{"id":"70","type":"character"}],"position":50}]},{"map_id":"byd_cyberneciacatharsis","chapter":2001,"coordinate":"-500,0","step_count":6,"curr_position":5,"stamina_cost":3,"available_from":-1,"available_to":-1,"rewards":[{"items":[{"id":"cyberneciacatharsis3","type":"world_song"}],"position":5}],"is_beyond":true,"beyond_health":250,"curr_capture":250,"is_breached":true},{"map_id":"byd_inkarusi","chapter":2001,"coordinate":"500,0","step_count":5,"curr_position":4,"stamina_cost":3,"available_from":-1,"available_to":-1,"rewards":[{"items":[{"id":"inkarusi3","type":"world_song"}],"position":4}],"is_beyond":true,"beyond_health":200,"curr_capture":200,"is_breached":true},{"map_id":"byd_chain_2_1","chapter":2001,"coordinate":"-270,-150","step_count":11,"curr_position":10,"stamina_cost":3,"available_from":-1,"available_to":-1,"rewards":[{"items":[{"id":"libertas3","type":"world_song"}],"position":10}],"is_beyond":true,"beyond_health":190,"curr_capture":190,"is_breached":true},{"map_id":"byd_chain_2_2","chapter":2001,"coordinate":"-270,150","step_count":5,"curr_position":4,"stamina_cost":3,"available_from":-1,"available_to":-1,"rewards":[{"items":[{"id":"einherjar3","type":"world_song"}],"position":31}],"is_beyond":true,"beyond_health":310,"curr_capture":310,"is_breached":true},{"map_id":"byd_chain_2_3","chapter":2001,"coordinate":"270,150","step_count":3,"curr_position":2,"stamina_cost":3,"available_from":-1,"available_to":-1,"rewards":[{"items":[{"id":"oblivia3","type":"world_song"}],"position":2}],"is_beyond":true,"beyond_health":190,"curr_capture":190,"is_breached":true},{"map_id":"byd_chain_2_4","chapter":2001,"coordinate":"270,-150","step_count":5,"curr_position":4,"stamina_cost":3,"available_from":-1,"available_to":-1,"rewards":[{"items":[{"id":"purpleverse3","type":"world_song"}],"position":31}],"is_beyond":true,"beyond_health":310,"curr_capture":310,"is_breached":true},{"map_id":"byd_chain_2_5","chapter":2001,"coordinate":"0,0","step_count":6,"curr_position":5,"stamina_cost":3,"available_from":-1,"available_to":-1,"rewards":[{"items":[{"id":"viciousheroism3","type":"world_song"}],"position":8}],"is_beyond":true,"beyond_health":400,"curr_capture":400,"is_breached":true},{"map_id":"byd_scenery","chapter":1001,"coordinate":"0,-10","step_count":2,"curr_position":1,"stamina_cost":3,"available_from":-1,"available_to":-1,"rewards":[{"items":[{"type":"world_unlock","id":"scenery_beyond"}],"position":2}],"is_beyond":true,"beyond_health":100,"curr_capture":100,"character_affinity":[35,55],"affinity_multiplier":[3,1.1]},{"map_id":"maimai_append_2","chapter":8,"coordinate":"420,-150","step_count":16,"curr_position":15,"available_from":-1,"available_to":-1,"rewards":[{"items":[{"id":"83","type":"character"}],"position":15}]},{"map_id":"chapter_8_scenery","chapter":8,"coordinate":"0,100","step_count":81,"curr_position":0,"is_repeatable":true,"available_from":-1,"available_to":-1,"rewards":[{"items":[{"type":"world_unlock","id":"scenery_chap8"}],"position":5},{"items":[{"type":"fragment","amount":8}],"position":15},{"items":[{"type":"fragment","amount":8}],"position":25},{"items":[{"type":"fragment","amount":8}],"position":35},{"items":[{"type":"fragment","amount":8}],"position":40},{"items":[{"type":"fragment","amount":100}],"position":45},{"items":[{"type":"fragment","amount":100}],"position":50},{"items":[{"type":"fragment","amount":200}],"position":55},{"items":[{"type":"fragment","amount":200}],"position":60},{"items":[{"type":"fragment","amount":400}],"position":65},{"items":[{"type":"fragment","amount":400}],"position":70},{"items":[{"type":"fragment","amount":800}],"position":75},{"items":[{"type":"fragment","amount":800}],"position":80}]},{"map_id":"byd_chain_3_1","chapter":2002,"coordinate":"-460,-160","step_count":6,"curr_position":5,"stamina_cost":3,"available_from":-1,"available_to":-1,"rewards":[{"items":[{"id":"snowwhite3","type":"world_song"}],"position":10}],"is_beyond":true,"beyond_health":200,"curr_capture":200,"is_breached":true},{"map_id":"byd_chain_3_2","chapter":2002,"coordinate":"-300,100","step_count":4,"curr_position":3,"stamina_cost":3,"available_from":-1,"available_to":-1,"rewards":[{"items":[{"id":"altale3","type":"world_song"}],"position":25}],"is_beyond":true,"beyond_health":250,"curr_capture":250,"is_breached":true},{"map_id":"byd_chain_3_3","chapter":2002,"coordinate":"460,-160","step_count":5,"curr_position":4,"stamina_cost":3,"available_from":-1,"available_to":-1,"rewards":[{"items":[{"id":"anokumene3","type":"world_song"}],"position":8}],"is_beyond":true,"beyond_health":200,"curr_capture":200,"is_breached":true},{"map_id":"byd_chain_3_4","chapter":2002,"coordinate":"300,100","step_count":6,"curr_position":5,"stamina_cost":3,"available_from":-1,"available_to":-1,"rewards":[{"items":[{"id":"energysynergymatrix3","type":"world_song"}],"position":25}],"is_beyond":true,"beyond_health":250,"curr_capture":250,"is_breached":true},{"map_id":"byd_chain_3_5","chapter":2002,"coordinate":"0,-50","step_count":7,"curr_position":6,"stamina_cost":3,"available_from":-1,"available_to":-1,"rewards":[{"items":[{"id":"nhelv3","type":"world_song"}],"position":33}],"is_beyond":true,"beyond_health":300,"curr_capture":300,"is_breached":true},{"map_id":"chapter_9_scenery","chapter":9,"coordinate":"0,-190","step_count":66,"curr_position":0,"is_repeatable":true,"available_from":-1,"available_to":-1,"rewards":[{"items":[{"type":"world_unlock","id":"scenery_chap9"}],"position":13},{"items":[{"type":"fragment","amount":500}],"position":26},{"items":[{"type":"fragment","amount":1000}],"position":39},{"items":[{"type":"fragment","amount":1250}],"position":52},{"items":[{"type":"fragment","amount":1500}],"position":65}]},{"map_id":"byd_eccentrictale","chapter":2003,"coordinate":"-500,100","step_count":5,"curr_position":4,"stamina_cost":3,"available_from":-1,"available_to":-1,"rewards":[{"items":[{"id":"eccentrictale3","type":"world_song"}],"position":4}],"is_beyond":true,"beyond_health":200,"curr_capture":200,"is_breached":true},{"map_id":"byd_smallcloud","chapter":2003,"coordinate":"500,100","step_count":6,"curr_position":5,"stamina_cost":3,"available_from":-1,"available_to":-1,"rewards":[{"items":[{"id":"smallcloud3","type":"world_song"}],"position":5}],"is_beyond":true,"beyond_health":250,"curr_capture":250,"is_breached":true},{"map_id":"byd_chain_4_1","chapter":2003,"coordinate":"-160,-180","step_count":6,"curr_position":5,"stamina_cost":3,"available_from":-1,"available_to":-1,"rewards":[{"items":[{"id":"kyogenkigo3","type":"world_song"}],"position":10}],"is_beyond":true,"beyond_health":200,"curr_capture":200,"is_breached":true},{"map_id":"byd_chain_4_2","chapter":2003,"coordinate":"-280,0","step_count":6,"curr_position":5,"stamina_cost":3,"available_from":-1,"available_to":-1,"rewards":[{"items":[{"id":"saintorsinner3","type":"world_song"}],"position":7}],"is_beyond":true,"beyond_health":250,"curr_capture":250,"is_breached":true},{"map_id":"byd_chain_4_3","chapter":2003,"coordinate":"160,-180","step_count":8,"curr_position":7,"stamina_cost":3,"available_from":-1,"available_to":-1,"rewards":[{"items":[{"id":"bethere3","type":"world_song"}],"position":8}],"is_beyond":true,"beyond_health":250,"curr_capture":250,"is_breached":true},{"map_id":"byd_chain_4_4","chapter":2003,"coordinate":"280,0","step_count":8,"curr_position":7,"stamina_cost":3,"available_from":-1,"available_to":-1,"rewards":[{"items":[{"id":"heavenlycaress3","type":"world_song"}],"position":9}],"is_beyond":true,"beyond_health":250,"curr_capture":250,"is_breached":true},{"map_id":"byd_chain_4_5","chapter":2003,"coordinate":"0,160","step_count":6,"curr_position":5,"stamina_cost":3,"available_from":-1,"available_to":-1,"rewards":[{"items":[{"id":"axiumcrisis3","type":"world_song"}],"position":28}],"is_beyond":true,"beyond_health":400,"curr_capture":400,"is_breached":true}])JSON";

struct InfiniteMapStepsDef
{
    const char *map_id;
    int step_count;
    const char *steps_json;
};

inline constexpr InfiniteMapStepsDef kInfiniteMaps[] = {
    {"chapter_1_scenery", 51, R"JSON([{"position":0,"capture":5},{"position":1,"capture":5},{"position":2,"capture":5},{"position":3,"capture":5},{"position":4,"capture":5},{"position":5,"capture":6},{"position":6,"capture":6},{"position":7,"capture":6,"restrict_id":"shadesoflight","restrict_type":"song_id"},{"position":8,"capture":6,"restrict_id":"shadesoflight","restrict_type":"song_id"},{"position":9,"capture":6},{"position":10,"capture":7},{"position":11,"capture":7},{"position":12,"capture":7,"restrict_id":"anokumene","restrict_type":"song_id"},{"position":13,"capture":7,"restrict_id":"anokumene","restrict_type":"song_id"},{"position":14,"capture":7},{"position":15,"capture":8},{"position":16,"capture":8},{"position":17,"capture":8,"restrict_id":"goodtek","restrict_type":"song_id"},{"position":18,"capture":8,"restrict_id":"goodtek","restrict_type":"song_id"},{"position":19,"capture":8},{"position":20,"capture":9},{"position":21,"capture":9},{"position":22,"capture":9,"restrict_id":"qualia","restrict_type":"song_id"},{"position":23,"capture":9,"restrict_id":"qualia","restrict_type":"song_id"},{"position":24,"capture":9},{"position":25,"capture":10},{"position":26,"capture":10},{"position":27,"capture":10,"restrict_id":"kanagawa","restrict_type":"song_id"},{"position":28,"capture":10,"restrict_id":"kanagawa","restrict_type":"song_id"},{"position":29,"capture":10},{"position":30,"capture":11},{"position":31,"capture":11},{"position":32,"capture":11,"restrict_id":"ignotus","restrict_type":"song_id"},{"position":33,"capture":11,"restrict_id":"ignotus","restrict_type":"song_id"},{"position":34,"capture":11},{"position":35,"capture":12},{"position":36,"capture":12},{"position":37,"capture":12,"restrict_id":"dreaminattraction","restrict_type":"song_id"},{"position":38,"capture":12,"restrict_id":"dreaminattraction","restrict_type":"song_id"},{"position":39,"capture":12},{"position":40,"capture":13},{"position":41,"capture":13},{"position":42,"capture":13,"restrict_id":"redandblue","restrict_type":"song_id"},{"position":43,"capture":13,"restrict_id":"redandblue","restrict_type":"song_id"},{"position":44,"capture":13},{"position":45,"capture":14,"plus_stamina_value":4,"step_type":["plusstamina"]},{"position":46,"capture":14},{"position":47,"capture":14,"restrict_ids":["kanagawa","ignotus","dreaminattraction","redandblue"],"restrict_type":"song_id","step_type":["randomsong"]},{"position":48,"capture":14,"restrict_ids":["kanagawa","ignotus","dreaminattraction","redandblue"],"restrict_type":"song_id","step_type":["randomsong"]},{"position":49,"capture":14},{"position":50,"capture":0}])JSON"},
    {"chapter_2_scenery", 51, R"JSON([{"position":0,"capture":5},{"position":1,"capture":5},{"position":2,"capture":5},{"position":3,"capture":5},{"position":4,"capture":5},{"position":5,"capture":10},{"position":6,"capture":10},{"position":7,"capture":10},{"position":8,"capture":10},{"position":9,"capture":10},{"position":10,"capture":15,"restrict_ids":["syro","blaster","cyberneciacatharsis"],"restrict_type":"song_id"},{"position":11,"capture":15},{"position":12,"capture":15},{"position":13,"capture":15},{"position":14,"capture":15},{"position":15,"capture":10,"restrict_ids":["syro","blaster","cyberneciacatharsis"],"restrict_type":"song_id"},{"position":16,"capture":10},{"position":17,"capture":10},{"position":18,"capture":10},{"position":19,"capture":10},{"position":20,"capture":5,"plus_stamina_value":2,"step_type":["plusstamina"]},{"position":21,"capture":5},{"position":22,"capture":5},{"position":23,"capture":5},{"position":24,"capture":5},{"position":25,"capture":10,"restrict_ids":["syro","blaster","cyberneciacatharsis"],"restrict_type":"song_id"},{"position":26,"capture":10},{"position":27,"capture":10},{"position":28,"capture":10},{"position":29,"capture":10},{"position":30,"capture":15,"restrict_id":"syro","restrict_type":"song_id"},{"position":31,"capture":15},{"position":32,"capture":15},{"position":33,"capture":15},{"position":34,"capture":15},{"position":35,"capture":10,"restrict_id":"blaster","restrict_type":"song_id"},{"position":36,"capture":10},{"position":37,"capture":10},{"position":38,"capture":10},{"position":39,"capture":10},{"position":40,"capture":5,"plus_stamina_value":2,"step_type":["plusstamina"]},{"position":41,"capture":5},{"position":42,"capture":5},{"position":43,"capture":5},{"position":44,"capture":5},{"position":45,"capture":10,"restrict_id":"cyberneciacatharsis","restrict_type":"song_id"},{"position":46,"capture":10},{"position":47,"capture":10},{"position":48,"capture":10},{"position":49,"capture":10},{"position":50,"capture":0}])JSON"},
    {"chapter_3_scenery", 17, R"JSON([{"position":0,"capture":10},{"position":1,"capture":10},{"position":2,"capture":10},{"position":3,"capture":10,"restrict_ids":["suomi","rugie","bookmaker","darakunosono","espebranch","nhelv"],"restrict_type":"song_id"},{"position":4,"capture":10,"restrict_ids":["suomi","rugie","bookmaker","darakunosono","espebranch","nhelv"],"restrict_type":"song_id"},{"position":5,"capture":1},{"position":6,"capture":20},{"position":7,"capture":20},{"position":8,"capture":20,"restrict_ids":["suomi","rugie","bookmaker","darakunosono","espebranch","nhelv"],"restrict_type":"song_id"},{"position":9,"capture":20,"restrict_ids":["suomi","rugie","bookmaker","darakunosono","espebranch","nhelv"],"restrict_type":"song_id"},{"position":10,"capture":1},{"position":11,"capture":30},{"position":12,"capture":30},{"position":13,"capture":30,"restrict_ids":["suomi","rugie","bookmaker","darakunosono","espebranch","nhelv"],"restrict_type":"song_id"},{"position":14,"capture":30,"restrict_ids":["suomi","rugie","bookmaker","darakunosono","espebranch","nhelv"],"restrict_type":"song_id"},{"position":15,"capture":1,"plus_stamina_value":4,"step_type":["plusstamina"]},{"position":16,"capture":0}])JSON"},
    {"chapter_4_scenery", 101, R"JSON([{"position":0,"capture":5},{"position":1,"capture":6,"restrict_ids":["grimheart","vector","revixy","supernova","diode","freefall","monochromeprincess"],"restrict_type":"song_id"},{"position":2,"capture":7},{"position":3,"capture":8,"restrict_ids":["grimheart","vector","revixy","supernova","diode","freefall","monochromeprincess"],"restrict_type":"song_id"},{"position":4,"capture":9},{"position":5,"capture":10},{"position":6,"capture":11},{"position":7,"capture":12,"restrict_ids":["grimheart","vector","revixy","supernova","diode","freefall","monochromeprincess"],"restrict_type":"song_id"},{"position":8,"capture":13},{"position":9,"capture":14,"restrict_ids":["grimheart","vector","revixy","supernova","diode","freefall","monochromeprincess"],"restrict_type":"song_id"},{"position":10,"capture":15},{"position":11,"capture":14,"restrict_ids":["grimheart","vector"],"restrict_type":"song_id"},{"position":12,"capture":13},{"position":13,"capture":12,"restrict_ids":["grimheart","vector"],"restrict_type":"song_id"},{"position":14,"capture":11},{"position":15,"capture":10,"restrict_ids":["grimheart","vector"],"restrict_type":"song_id"},{"position":16,"capture":9},{"position":17,"capture":8,"restrict_ids":["grimheart","vector"],"restrict_type":"song_id"},{"position":18,"capture":7},{"position":19,"capture":6,"restrict_ids":["grimheart","vector"],"restrict_type":"song_id"},{"position":20,"capture":5},{"position":21,"capture":6,"restrict_ids":["revixy","supernova"],"restrict_type":"song_id"},{"position":22,"capture":7},{"position":23,"capture":8,"restrict_ids":["revixy","supernova"],"restrict_type":"song_id"},{"position":24,"capture":9},{"position":25,"capture":10,"restrict_ids":["revixy","supernova"],"restrict_type":"song_id"},{"position":26,"capture":11},{"position":27,"capture":12,"restrict_ids":["revixy","supernova"],"restrict_type":"song_id"},{"position":28,"capture":13},{"position":29,"capture":14,"restrict_ids":["revixy","supernova"],"restrict_type":"song_id"},{"position":30,"capture":15},{"position":31,"capture":14,"restrict_ids":["diode","freefall","monochromeprincess"],"restrict_type":"song_id"},{"position":32,"capture":13},{"position":33,"capture":12,"restrict_ids":["diode","freefall","monochromeprincess"],"restrict_type":"song_id"},{"position":34,"capture":11},{"position":35,"capture":10,"restrict_ids":["diode","freefall","monochromeprincess"],"restrict_type":"song_id"},{"position":36,"capture":9},{"position":37,"capture":8,"restrict_ids":["diode","freefall","monochromeprincess"],"restrict_type":"song_id"},{"position":38,"capture":7},{"position":39,"capture":6,"restrict_ids":["diode","freefall","monochromeprincess"],"restrict_type":"song_id"},{"position":40,"capture":5},{"position":41,"capture":6,"restrict_ids":["grimheart","vector","revixy","supernova","diode","freefall","monochromeprincess"],"restrict_type":"song_id","step_type":["randomsong"]},{"position":42,"capture":7},{"position":43,"capture":8,"restrict_ids":["grimheart","vector","revixy","supernova","diode","freefall","monochromeprincess"],"restrict_type":"song_id","step_type":["randomsong"]},{"position":44,"capture":9},{"position":45,"capture":10,"restrict_ids":["grimheart","vector","revixy","supernova","diode","freefall","monochromeprincess"],"restrict_type":"song_id","step_type":["randomsong"]},{"position":46,"capture":11},{"position":47,"capture":12,"restrict_ids":["grimheart","vector","revixy","supernova","diode","freefall","monochromeprincess"],"restrict_type":"song_id","step_type":["randomsong"]},{"position":48,"capture":13},{"position":49,"capture":14,"restrict_ids":["grimheart","vector","revixy","supernova","diode","freefall","monochromeprincess"],"restrict_type":"song_id","step_type":["randomsong"]},{"position":50,"capture":15},{"position":51,"capture":14,"restrict_ids":["grimheart","vector"],"restrict_type":"song_id","step_type":["randomsong"]},{"position":52,"capture":13},{"position":53,"capture":12,"restrict_ids":["grimheart","vector"],"restrict_type":"song_id","step_type":["randomsong"]},{"position":54,"capture":11},{"position":55,"capture":10,"restrict_ids":["grimheart","vector"],"restrict_type":"song_id","step_type":["randomsong"]},{"position":56,"capture":9},{"position":57,"capture":8,"restrict_ids":["grimheart","vector"],"restrict_type":"song_id","step_type":["randomsong"]},{"position":58,"capture":7},{"position":59,"capture":6,"restrict_ids":["grimheart","vector"],"restrict_type":"song_id","step_type":["randomsong"]},{"position":60,"capture":5},{"position":61,"capture":6,"restrict_ids":["revixy","supernova"],"restrict_type":"song_id","step_type":["randomsong"]},{"position":62,"capture":7},{"position":63,"capture":8,"restrict_ids":["revixy","supernova"],"restrict_type":"song_id","step_type":["randomsong"]},{"position":64,"capture":9},{"position":65,"capture":10,"restrict_ids":["revixy","supernova"],"restrict_type":"song_id","step_type":["randomsong"]},{"position":66,"capture":11},{"position":67,"capture":12,"restrict_ids":["revixy","supernova"],"restrict_type":"song_id","step_type":["randomsong"]},{"position":68,"capture":13},{"position":69,"capture":14,"restrict_ids":["revixy","supernova"],"restrict_type":"song_id","step_type":["randomsong"]},{"position":70,"capture":15},{"position":71,"capture":14,"restrict_ids":["diode","freefall","monochromeprincess"],"restrict_type":"song_id","step_type":["randomsong"]},{"position":72,"capture":13},{"position":73,"capture":12,"restrict_ids":["diode","freefall","monochromeprincess"],"restrict_type":"song_id","step_type":["randomsong"]},{"position":74,"capture":11},{"position":75,"capture":10,"restrict_ids":["diode","freefall","monochromeprincess"],"restrict_type":"song_id","step_type":["randomsong"]},{"position":76,"capture":9},{"position":77,"capture":8,"restrict_ids":["diode","freefall","monochromeprincess"],"restrict_type":"song_id","step_type":["randomsong"]},{"position":78,"capture":7},{"position":79,"capture":6,"restrict_ids":["diode","freefall","monochromeprincess"],"restrict_type":"song_id","step_type":["randomsong"]},{"position":80,"capture":5},{"position":81,"capture":6,"restrict_ids":["grimheart","vector","revixy","supernova","diode","freefall","monochromeprincess"],"restrict_type":"song_id","speed_limit_value":30,"step_type":["speedlimit"]},{"position":82,"capture":7},{"position":83,"capture":8,"restrict_ids":["grimheart","vector","revixy","supernova","diode","freefall","monochromeprincess"],"restrict_type":"song_id","speed_limit_value":30,"step_type":["speedlimit"]},{"position":84,"capture":9},{"position":85,"capture":10,"restrict_ids":["grimheart","vector","revixy","supernova","diode","freefall","monochromeprincess"],"restrict_type":"song_id","speed_limit_value":30,"step_type":["speedlimit"]},{"position":86,"capture":11},{"position":87,"capture":12,"restrict_ids":["grimheart","vector","revixy","supernova","diode","freefall","monochromeprincess"],"restrict_type":"song_id","speed_limit_value":30,"step_type":["speedlimit"]},{"position":88,"capture":13},{"position":89,"capture":14,"restrict_ids":["grimheart","vector","revixy","supernova","diode","freefall","monochromeprincess"],"restrict_type":"song_id","speed_limit_value":30,"step_type":["speedlimit"]},{"position":90,"capture":15},{"position":91,"capture":14,"restrict_id":"grimheart","restrict_type":"song_id","speed_limit_value":30,"step_type":["speedlimit"]},{"position":92,"capture":13},{"position":93,"capture":12,"restrict_id":"revixy","restrict_type":"song_id","speed_limit_value":30,"step_type":["speedlimit"]},{"position":94,"capture":11},{"position":95,"capture":10,"restrict_id":"monochromeprincess","restrict_type":"song_id","speed_limit_value":30,"step_type":["speedlimit"]},{"position":96,"capture":9},{"position":97,"capture":8,"restrict_id":"vector","restrict_type":"song_id","speed_limit_value":30,"step_type":["speedlimit"]},{"position":98,"capture":7},{"position":99,"capture":6,"restrict_id":"supernova","restrict_type":"song_id","speed_limit_value":30,"step_type":["speedlimit"]},{"position":100,"capture":0}])JSON"},
    {"chapter_5_scenery", 31, R"JSON([{"position":0,"capture":1},{"position":1,"capture":2},{"position":2,"capture":3},{"position":3,"capture":4,"step_type":["randomsong"]},{"position":4,"capture":5,"step_type":["randomsong"]},{"position":5,"capture":10},{"position":6,"capture":9},{"position":7,"capture":8},{"position":8,"capture":7,"step_type":["randomsong"]},{"position":9,"capture":6,"step_type":["randomsong"]},{"position":10,"capture":6},{"position":11,"capture":7},{"position":12,"capture":8},{"position":13,"capture":9,"step_type":["randomsong"]},{"position":14,"capture":10,"step_type":["randomsong"]},{"position":15,"capture":20,"plus_stamina_value":2,"step_type":["plusstamina"]},{"position":16,"capture":19},{"position":17,"capture":18},{"position":18,"capture":17,"step_type":["randomsong"]},{"position":19,"capture":16,"step_type":["randomsong"]},{"position":20,"capture":16},{"position":21,"capture":17},{"position":22,"capture":18},{"position":23,"capture":19,"step_type":["randomsong"]},{"position":24,"capture":20,"step_type":["randomsong"]},{"position":25,"capture":40,"plus_stamina_value":2,"step_type":["plusstamina"]},{"position":26,"capture":39},{"position":27,"capture":38},{"position":28,"capture":37,"step_type":["randomsong"]},{"position":29,"capture":36,"step_type":["randomsong"]},{"position":30,"capture":0}])JSON"},
    {"chapter_6_scenery", 61, R"JSON([{"position":0,"capture":22,"step_type":["randomsong"]},{"position":1,"capture":30},{"position":2,"capture":34,"step_type":["randomsong"]},{"position":3,"capture":28},{"position":4,"capture":11,"step_type":["randomsong"]},{"position":5,"capture":24},{"position":6,"capture":22,"step_type":["randomsong"]},{"position":7,"capture":20},{"position":8,"capture":37,"step_type":["randomsong"]},{"position":9,"capture":20},{"position":10,"capture":18,"step_type":["randomsong"]},{"position":11,"capture":39},{"position":12,"capture":38,"step_type":["randomsong"]},{"position":13,"capture":10},{"position":14,"capture":28,"step_type":["randomsong"]},{"position":15,"capture":22},{"position":16,"capture":24,"step_type":["randomsong"]},{"position":17,"capture":25},{"position":18,"capture":36,"step_type":["randomsong"]},{"position":19,"capture":33},{"position":20,"capture":35,"step_type":["randomsong"]},{"position":21,"capture":25},{"position":22,"capture":38,"step_type":["randomsong"]},{"position":23,"capture":35},{"position":24,"capture":28,"step_type":["randomsong"]},{"position":25,"capture":18},{"position":26,"capture":21,"step_type":["randomsong"]},{"position":27,"capture":16},{"position":28,"capture":35,"step_type":["randomsong"]},{"position":29,"capture":23},{"position":30,"capture":18,"step_type":["randomsong"]},{"position":31,"capture":12},{"position":32,"capture":29,"step_type":["randomsong"]},{"position":33,"capture":33},{"position":34,"capture":31,"step_type":["randomsong"]},{"position":35,"capture":16},{"position":36,"capture":10,"step_type":["randomsong"]},{"position":37,"capture":25},{"position":38,"capture":28,"step_type":["randomsong"]},{"position":39,"capture":39},{"position":40,"capture":23,"step_type":["randomsong"]},{"position":41,"capture":14},{"position":42,"capture":10,"step_type":["randomsong"]},{"position":43,"capture":22},{"position":44,"capture":14,"step_type":["randomsong"]},{"position":45,"capture":22},{"position":46,"capture":34,"step_type":["randomsong"]},{"position":47,"capture":35},{"position":48,"capture":12,"step_type":["randomsong"]},{"position":49,"capture":29},{"position":50,"capture":39,"step_type":["randomsong"]},{"position":51,"capture":11},{"position":52,"capture":37,"step_type":["randomsong"]},{"position":53,"capture":33},{"position":54,"capture":23,"step_type":["randomsong"]},{"position":55,"capture":10},{"position":56,"capture":11,"step_type":["randomsong"]},{"position":57,"capture":26},{"position":58,"capture":20,"step_type":["randomsong"]},{"position":59,"capture":39},{"position":60,"capture":0}])JSON"},
    {"chapter_8_scenery", 81, R"JSON([{"position":0,"capture":50},{"position":1,"capture":0},{"position":2,"capture":0},{"position":3,"capture":0},{"position":4,"capture":0},{"position":5,"capture":45},{"position":6,"capture":0},{"position":7,"capture":0},{"position":8,"capture":0},{"position":9,"capture":0},{"position":10,"capture":40,"restrict_ids":["abstrusedilemma","hotarubinoyuki","desive","vulcanus","alterego","virtus"],"restrict_type":"song_id"},{"position":11,"capture":0},{"position":12,"capture":0},{"position":13,"capture":0},{"position":14,"capture":0},{"position":15,"capture":35},{"position":16,"capture":0},{"position":17,"capture":0},{"position":18,"capture":0},{"position":19,"capture":0},{"position":20,"capture":30,"step_type":["randomsong"]},{"position":21,"capture":0},{"position":22,"capture":0},{"position":23,"capture":0},{"position":24,"capture":0},{"position":25,"capture":25},{"position":26,"capture":0},{"position":27,"capture":0},{"position":28,"capture":0},{"position":29,"capture":0},{"position":30,"capture":20,"step_type":["randomsong"]},{"position":31,"capture":0},{"position":32,"capture":0},{"position":33,"capture":0},{"position":34,"capture":0},{"position":35,"capture":15},{"position":36,"capture":10,"restrict_ids":["abstrusedilemma","hotarubinoyuki","desive","vulcanus","alterego","virtus"],"restrict_type":"song_id"},{"position":37,"capture":10,"restrict_ids":["abstrusedilemma","hotarubinoyuki","desive","vulcanus","alterego","virtus"],"restrict_type":"song_id"},{"position":38,"capture":10,"restrict_ids":["abstrusedilemma","hotarubinoyuki","desive","vulcanus","alterego","virtus"],"restrict_type":"song_id"},{"position":39,"capture":10,"restrict_ids":["abstrusedilemma","hotarubinoyuki","desive","vulcanus","alterego","virtus"],"restrict_type":"song_id"},{"position":40,"capture":0},{"position":41,"capture":15},{"position":42,"capture":15},{"position":43,"capture":15},{"position":44,"capture":15},{"position":45,"capture":0},{"position":46,"capture":20},{"position":47,"capture":20},{"position":48,"capture":20},{"position":49,"capture":20},{"position":50,"capture":0},{"position":51,"capture":25},{"position":52,"capture":25},{"position":53,"capture":25},{"position":54,"capture":25},{"position":55,"capture":0},{"position":56,"capture":30,"step_type":["randomsong"]},{"position":57,"capture":30,"step_type":["randomsong"]},{"position":58,"capture":30,"step_type":["randomsong"]},{"position":59,"capture":30,"step_type":["randomsong"]},{"position":60,"capture":0},{"position":61,"capture":35},{"position":62,"capture":35},{"position":63,"capture":35},{"position":64,"capture":35},{"position":65,"capture":0},{"position":66,"capture":40},{"position":67,"capture":40},{"position":68,"capture":40},{"position":69,"capture":40},{"position":70,"capture":0},{"position":71,"capture":45},{"position":72,"capture":45},{"position":73,"capture":45},{"position":74,"capture":45},{"position":75,"capture":0},{"position":76,"capture":50,"step_type":["randomsong"]},{"position":77,"capture":50,"step_type":["randomsong"]},{"position":78,"capture":50,"step_type":["randomsong"]},{"position":79,"capture":50,"step_type":["randomsong"]},{"position":80,"capture":0}])JSON"},
    {"chapter_9_scenery", 66, R"JSON([{"position":0,"capture":0,"restrict_ids":["acheron","altergate","extradimensional","wereallgonnadie","nightmare","aethercrest","init","phantasia","designant","astralquant","andrevivemelody"],"restrict_type":"song_id"},{"position":1,"capture":10},{"position":2,"capture":10},{"position":3,"capture":10},{"position":4,"capture":10},{"position":5,"capture":10},{"position":6,"capture":10},{"position":7,"capture":10},{"position":8,"capture":10},{"position":9,"capture":10,"step_type":["randomsong"]},{"position":10,"capture":10,"step_type":["randomsong"]},{"position":11,"capture":10},{"position":12,"capture":10},{"position":13,"capture":10},{"position":14,"capture":20},{"position":15,"capture":20},{"position":16,"capture":20},{"position":17,"capture":20},{"position":18,"capture":20,"restrict_ids":["acheron","altergate","extradimensional","wereallgonnadie","nightmare","aethercrest","init","phantasia","designant","astralquant","andrevivemelody"],"restrict_type":"song_id"},{"position":19,"capture":20,"restrict_ids":["acheron","altergate","extradimensional","wereallgonnadie","nightmare","aethercrest","init","phantasia","designant","astralquant","andrevivemelody"],"restrict_type":"song_id"},{"position":20,"capture":20},{"position":21,"capture":20},{"position":22,"capture":20},{"position":23,"capture":20},{"position":24,"capture":20},{"position":25,"capture":20},{"position":26,"capture":20},{"position":27,"capture":30,"step_type":["randomsong"]},{"position":28,"capture":30,"step_type":["randomsong"]},{"position":29,"capture":30},{"position":30,"capture":30},{"position":31,"capture":30},{"position":32,"capture":30},{"position":33,"capture":30},{"position":34,"capture":30},{"position":35,"capture":30},{"position":36,"capture":30},{"position":37,"capture":30},{"position":38,"capture":30},{"position":39,"capture":30},{"position":40,"capture":40},{"position":41,"capture":40},{"position":42,"capture":40,"restrict_ids":["acheron","altergate","extradimensional","wereallgonnadie","nightmare","aethercrest","init","phantasia","designant","astralquant","andrevivemelody"],"restrict_type":"song_id"},{"position":43,"capture":40,"restrict_ids":["acheron","altergate","extradimensional","wereallgonnadie","nightmare","aethercrest","init","phantasia","designant","astralquant","andrevivemelody"],"restrict_type":"song_id"},{"position":44,"capture":40},{"position":45,"capture":40},{"position":46,"capture":40},{"position":47,"capture":40},{"position":48,"capture":40},{"position":49,"capture":40},{"position":50,"capture":40},{"position":51,"capture":40},{"position":52,"capture":40},{"position":53,"capture":50},{"position":54,"capture":50},{"position":55,"capture":50},{"position":56,"capture":50},{"position":57,"capture":50},{"position":58,"capture":50},{"position":59,"capture":50},{"position":60,"capture":50},{"position":61,"capture":50},{"position":62,"capture":50},{"position":63,"capture":50,"step_type":["randomsong"]},{"position":64,"capture":50,"step_type":["randomsong"]},{"position":65,"capture":0}])JSON"},
};
