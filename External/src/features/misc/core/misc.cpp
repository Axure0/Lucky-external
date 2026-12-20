#include "misc.h"
#include "../../../utility/cache/cache.h"
#include "../../../menu/overlay/settings.h"
#include <Windows.h>
#include <chrono>
#include <algorithm>
namespace thenwefuckin::misc::antiafk
{
    void run()
    {
        static std::chrono::steady_clock::time_point s_lastPress{};
        static bool s_wasEnabled = false;
        if (!settings::antiafk_enabled)
        {
            s_lastPress = std::chrono::steady_clock::now();
            s_wasEnabled = false;
            return;
        }
        if (!g_proc || !g_proc->connected())
        {
            s_lastPress = std::chrono::steady_clock::now();
            s_wasEnabled = false;
            return;
        }
        if (!s_wasEnabled)
        {
            s_lastPress = std::chrono::steady_clock::now();
            s_wasEnabled = true;
            return;
        }
        const float minutes = std::clamp(settings::antiafk_interval, 1.0f, 15.0f);
        const auto now = std::chrono::steady_clock::now();
        if (std::chrono::duration_cast<std::chrono::milliseconds>(now - s_lastPress).count() < (long long)(minutes * 60000.0f))
            return;
        DWORD fgPid = 0;
        HWND fg = GetForegroundWindow();
        if (fg)
            GetWindowThreadProcessId(fg, &fgPid);
        if (!fgPid || fgPid != g_proc->pid())
        {
            s_lastPress = now;
            return;
        }
        INPUT inputs[2]{};
        inputs[0].type = INPUT_KEYBOARD;
        inputs[0].ki.wVk = VK_SPACE;
        inputs[1].type = INPUT_KEYBOARD;
        inputs[1].ki.wVk = VK_SPACE;
        inputs[1].ki.dwFlags = KEYEVENTF_KEYUP;
        SendInput(2, inputs, sizeof(INPUT));
        s_lastPress = now;
    }
}

#ifndef IMGUI_DEFINE_MATH_OPERATORS
#define IMGUI_DEFINE_MATH_OPERATORS
#endif
#include "../../../menu/core/gui/menu.h"
#include "../../../utility/cache/cache.h"
#include "../../../utility/logger/logger.h"
#include "../../../utility/stb/stb_image.h"
#include "../../../utility/struct/offsets.h"
unsigned char Accessory_png[] = { 0x00 };
unsigned int Accessory_png_len = 1;
unsigned char Accoutrement_png[] = { 0x00 };
unsigned int Accoutrement_png_len = 1;
unsigned char Actor_png[] = { 0x00 };
unsigned int Actor_png_len = 1;
unsigned char AdGui_png[] = { 0x00 };
unsigned int AdGui_png_len = 1;
unsigned char AdPortal_png[] = { 0x00 };
unsigned int AdPortal_png_len = 1;
unsigned char AdService_png[] = { 0x00 };
unsigned int AdService_png_len = 1;
unsigned char AdvancedDragger_png[] = { 0x00 };
unsigned int AdvancedDragger_png_len = 1;
unsigned char AirController_png[] = { 0x00 };
unsigned int AirController_png_len = 1;
unsigned char AlignOrientation_png[] = { 0x00 };
unsigned int AlignOrientation_png_len = 1;
unsigned char AlignPosition_png[] = { 0x00 };
unsigned int AlignPosition_png_len = 1;
unsigned char AnalysticsService_png[] = { 0x00 };
unsigned int AnalysticsService_png_len = 1;
unsigned char AnalysticsSettings_png[] = { 0x00 };
unsigned int AnalysticsSettings_png_len = 1;
unsigned char AnalyticsService_png[] = { 0x00 };
unsigned int AnalyticsService_png_len = 1;
unsigned char AngularVelocity_png[] = { 0x00 };
unsigned int AngularVelocity_png_len = 1;
unsigned char Animation_png[] = { 0x00 };
unsigned int Animation_png_len = 1;
unsigned char AnimationClip_png[] = { 0x00 };
unsigned int AnimationClip_png_len = 1;
unsigned char AnimationClipProvider_png[] = { 0x00 };
unsigned int AnimationClipProvider_png_len = 1;
unsigned char AnimationController_png[] = { 0x00 };
unsigned int AnimationController_png_len = 1;
unsigned char AnimationFromVideoCreatorService_png[] = { 0x00 };
unsigned int AnimationFromVideoCreatorService_png_len = 1;
unsigned char AnimationFromVideoCreatorStudioService_png[] = { 0x00 };
unsigned int AnimationFromVideoCreatorStudioService_png_len = 1;
unsigned char AnimationRigData_png[] = { 0x00 };
unsigned int AnimationRigData_png_len = 1;
unsigned char AnimationStreamTrack_png[] = { 0x00 };
unsigned int AnimationStreamTrack_png_len = 1;
unsigned char AnimationTrack_png[] = { 0x00 };
unsigned int AnimationTrack_png_len = 1;
unsigned char Animator_png[] = { 0x00 };
unsigned int Animator_png_len = 1;
unsigned char AppStorageService_png[] = { 0x00 };
unsigned int AppStorageService_png_len = 1;
unsigned char AppUpdateService_png[] = { 0x00 };
unsigned int AppUpdateService_png_len = 1;
unsigned char ArcHandles_png[] = { 0x00 };
unsigned int ArcHandles_png_len = 1;
unsigned char AssetCounterService_png[] = { 0x00 };
unsigned int AssetCounterService_png_len = 1;
unsigned char AssetDeliveryProxy_png[] = { 0x00 };
unsigned int AssetDeliveryProxy_png_len = 1;
unsigned char AssetImportService_png[] = { 0x00 };
unsigned int AssetImportService_png_len = 1;
unsigned char AssetImportSession_png[] = { 0x00 };
unsigned int AssetImportSession_png_len = 1;
unsigned char AssetManagerService_png[] = { 0x00 };
unsigned int AssetManagerService_png_len = 1;
unsigned char AssetService_png[] = { 0x00 };
unsigned int AssetService_png_len = 1;
unsigned char AssetSoundEffect_png[] = { 0x00 };
unsigned int AssetSoundEffect_png_len = 1;
unsigned char Atmosphere_png[] = { 0x00 };
unsigned int Atmosphere_png_len = 1;
unsigned char Attachment_png[] = { 0x00 };
unsigned int Attachment_png_len = 1;
unsigned char AvatarEditorService_png[] = { 0x00 };
unsigned int AvatarEditorService_png_len = 1;
unsigned char AvatarImportService_png[] = { 0x00 };
unsigned int AvatarImportService_png_len = 1;
unsigned char Backpack_png[] = { 0x00 };
unsigned int Backpack_png_len = 1;
unsigned char BackpackItem_png[] = { 0x00 };
unsigned int BackpackItem_png_len = 1;
unsigned char BadgeService_png[] = { 0x00 };
unsigned int BadgeService_png_len = 1;
unsigned char BallSocketConstraint_png[] = { 0x00 };
unsigned int BallSocketConstraint_png_len = 1;
unsigned char BasePart_png[] = { 0x00 };
unsigned int BasePart_png_len = 1;
unsigned char BasePlayerGui_png[] = { 0x00 };
unsigned int BasePlayerGui_png_len = 1;
unsigned char BaseScript_png[] = { 0x00 };
unsigned int BaseScript_png_len = 1;
unsigned char BaseWrap_png[] = { 0x00 };
unsigned int BaseWrap_png_len = 1;
unsigned char Beam_png[] = { 0x00 };
unsigned int Beam_png_len = 1;
unsigned char BevelMesh_png[] = { 0x00 };
unsigned int BevelMesh_png_len = 1;
unsigned char BillboardGui_png[] = { 0x00 };
unsigned int BillboardGui_png_len = 1;
unsigned char BinaryStringValue_png[] = { 0x00 };
unsigned int BinaryStringValue_png_len = 1;
unsigned char BindableEvent_png[] = { 0x00 };
unsigned int BindableEvent_png_len = 1;
unsigned char BindableFunction_png[] = { 0x00 };
unsigned int BindableFunction_png_len = 1;
unsigned char BlockMesh_png[] = { 0x00 };
unsigned int BlockMesh_png_len = 1;
unsigned char BloomEffect_png[] = { 0x00 };
unsigned int BloomEffect_png_len = 1;
unsigned char BlurEffect_png[] = { 0x00 };
unsigned int BlurEffect_png_len = 1;
unsigned char BodyAngularVelocity_png[] = { 0x00 };
unsigned int BodyAngularVelocity_png_len = 1;
unsigned char BodyColor_png[] = { 0x00 };
unsigned int BodyColor_png_len = 1;
unsigned char BodyColors_png[] = { 0x00 };
unsigned int BodyColors_png_len = 1;
unsigned char BodyForce_png[] = { 0x00 };
unsigned int BodyForce_png_len = 1;
unsigned char BodyGyro_png[] = { 0x00 };
unsigned int BodyGyro_png_len = 1;
unsigned char BodyMover_png[] = { 0x00 };
unsigned int BodyMover_png_len = 1;
unsigned char BodyPosition_png[] = { 0x00 };
unsigned int BodyPosition_png_len = 1;
unsigned char BodyThrust_png[] = { 0x00 };
unsigned int BodyThrust_png_len = 1;
unsigned char BodyVelocity_png[] = { 0x00 };
unsigned int BodyVelocity_png_len = 1;
unsigned char Bone_png[] = { 0x00 };
unsigned int Bone_png_len = 1;
unsigned char BoolValue_png[] = { 0x00 };
unsigned int BoolValue_png_len = 1;
unsigned char BoxHandleAdornment_png[] = { 0x00 };
unsigned int BoxHandleAdornment_png_len = 1;
unsigned char Breakpoint_png[] = { 0x00 };
unsigned int Breakpoint_png_len = 1;
unsigned char BreakpointManager_png[] = { 0x00 };
unsigned int BreakpointManager_png_len = 1;
unsigned char BrickColor_png[] = { 0x00 };
unsigned int BrickColor_png_len = 1;
unsigned char BrickColorValue_png[] = { 0x00 };
unsigned int BrickColorValue_png_len = 1;
unsigned char BrowserService_png[] = { 0x00 };
unsigned int BrowserService_png_len = 1;
unsigned char BubbleChatConfiguration_png[] = { 0x00 };
unsigned int BubbleChatConfiguration_png_len = 1;
unsigned char BulkImportService_png[] = { 0x00 };
unsigned int BulkImportService_png_len = 1;
unsigned char BuoyancySensor_png[] = { 0x00 };
unsigned int BuoyancySensor_png_len = 1;
unsigned char CacheableContentProvider_png[] = { 0x00 };
unsigned int CacheableContentProvider_png_len = 1;
unsigned char CalloutService_png[] = { 0x00 };
unsigned int CalloutService_png_len = 1;
unsigned char Camera_png[] = { 0x00 };
unsigned int Camera_png_len = 1;
unsigned char CanvasGroup_png[] = { 0x00 };
unsigned int CanvasGroup_png_len = 1;
unsigned char CatalogPages_png[] = { 0x00 };
unsigned int CatalogPages_png_len = 1;
unsigned char CFrameValue_png[] = { 0x00 };
unsigned int CFrameValue_png_len = 1;
unsigned char ChangeHistoryService_png[] = { 0x00 };
unsigned int ChangeHistoryService_png_len = 1;
unsigned char ChannelSelectorSoundEffect_png[] = { 0x00 };
unsigned int ChannelSelectorSoundEffect_png_len = 1;
unsigned char CharacterAppearance_png[] = { 0x00 };
unsigned int CharacterAppearance_png_len = 1;
unsigned char CharacterMesh_png[] = { 0x00 };
unsigned int CharacterMesh_png_len = 1;
unsigned char Chat_png[] = { 0x00 };
unsigned int Chat_png_len = 1;
unsigned char ChatInputBarConfiguration_png[] = { 0x00 };
unsigned int ChatInputBarConfiguration_png_len = 1;
unsigned char ChatWindowConfiguration_png[] = { 0x00 };
unsigned int ChatWindowConfiguration_png_len = 1;
unsigned char ChorusSoundEffect_png[] = { 0x00 };
unsigned int ChorusSoundEffect_png_len = 1;
unsigned char ClassImages_png[] = { 0x00 };
unsigned int ClassImages_png_len = 1;
unsigned char ClickDetector_png[] = { 0x00 };
unsigned int ClickDetector_png_len = 1;
unsigned char ClientReplicator_png[] = { 0x00 };
unsigned int ClientReplicator_png_len = 1;
unsigned char ClimbController_png[] = { 0x00 };
unsigned int ClimbController_png_len = 1;
unsigned char Clothing_png[] = { 0x00 };
unsigned int Clothing_png_len = 1;
unsigned char Clouds_png[] = { 0x00 };
unsigned int Clouds_png_len = 1;
unsigned char ClusterPacketCache_png[] = { 0x00 };
unsigned int ClusterPacketCache_png_len = 1;
unsigned char CollectionService_png[] = { 0x00 };
unsigned int CollectionService_png_len = 1;
unsigned char Color3Value_png[] = { 0x00 };
unsigned int Color3Value_png_len = 1;
unsigned char ColorCorrectionEffect_png[] = { 0x00 };
unsigned int ColorCorrectionEffect_png_len = 1;
unsigned char CommandInstance_png[] = { 0x00 };
unsigned int CommandInstance_png_len = 1;
unsigned char CommandService_png[] = { 0x00 };
unsigned int CommandService_png_len = 1;
unsigned char CompressorSoundEffect_png[] = { 0x00 };
unsigned int CompressorSoundEffect_png_len = 1;
unsigned char ConeHandleAdornment_png[] = { 0x00 };
unsigned int ConeHandleAdornment_png_len = 1;
unsigned char Configuration_png[] = { 0x00 };
unsigned int Configuration_png_len = 1;
unsigned char ConfigureServerService_png[] = { 0x00 };
unsigned int ConfigureServerService_png_len = 1;
unsigned char Constraint_png[] = { 0x00 };
unsigned int Constraint_png_len = 1;
unsigned char ContentProvider_png[] = { 0x00 };
unsigned int ContentProvider_png_len = 1;
unsigned char ContextActionService_png[] = { 0x00 };
unsigned int ContextActionService_png_len = 1;
unsigned char Controller_png[] = { 0x00 };
unsigned int Controller_png_len = 1;
unsigned char ControllerBase_png[] = { 0x00 };
unsigned int ControllerBase_png_len = 1;
unsigned char ControllerManager_png[] = { 0x00 };
unsigned int ControllerManager_png_len = 1;
unsigned char ControllerService_png[] = { 0x00 };
unsigned int ControllerService_png_len = 1;
unsigned char CookiesService_png[] = { 0x00 };
unsigned int CookiesService_png_len = 1;
unsigned char CoreGui_png[] = { 0x00 };
unsigned int CoreGui_png_len = 1;
unsigned char CorePackages_png[] = { 0x00 };
unsigned int CorePackages_png_len = 1;
unsigned char CoreScript_png[] = { 0x00 };
unsigned int CoreScript_png_len = 1;
unsigned char CoreScriptSyncService_png[] = { 0x00 };
unsigned int CoreScriptSyncService_png_len = 1;
unsigned char CornerWedgePart_png[] = { 0x00 };
unsigned int CornerWedgePart_png_len = 1;
unsigned char CrossDMScriptChangeListener_png[] = { 0x00 };
unsigned int CrossDMScriptChangeListener_png_len = 1;
unsigned char CSGDictionaryService_png[] = { 0x00 };
unsigned int CSGDictionaryService_png_len = 1;
unsigned char CurveAnimation_png[] = { 0x00 };
unsigned int CurveAnimation_png_len = 1;
unsigned char CustomEvent_png[] = { 0x00 };
unsigned int CustomEvent_png_len = 1;
unsigned char CustomEventReceiver_png[] = { 0x00 };
unsigned int CustomEventReceiver_png_len = 1;
unsigned char CustomSoundEffect_png[] = { 0x00 };
unsigned int CustomSoundEffect_png_len = 1;
unsigned char CylinderHandleAdornment_png[] = { 0x00 };
unsigned int CylinderHandleAdornment_png_len = 1;
unsigned char CylinderMesh_png[] = { 0x00 };
unsigned int CylinderMesh_png_len = 1;
unsigned char CylindricalConstraint_png[] = { 0x00 };
unsigned int CylindricalConstraint_png_len = 1;
unsigned char DataModel_png[] = { 0x00 };
unsigned int DataModel_png_len = 1;
unsigned char DataModelMesh_png[] = { 0x00 };
unsigned int DataModelMesh_png_len = 1;
unsigned char DataModelPatchService_png[] = { 0x00 };
unsigned int DataModelPatchService_png_len = 1;
unsigned char DataModelSession_png[] = { 0x00 };
unsigned int DataModelSession_png_len = 1;
unsigned char DataStore_png[] = { 0x00 };
unsigned int DataStore_png_len = 1;
unsigned char DataStoreIncrementOptions_png[] = { 0x00 };
unsigned int DataStoreIncrementOptions_png_len = 1;
unsigned char DataStoreInfo_png[] = { 0x00 };
unsigned int DataStoreInfo_png_len = 1;
unsigned char DataStoreKey_png[] = { 0x00 };
unsigned int DataStoreKey_png_len = 1;
unsigned char DataStoreKeyInfo_png[] = { 0x00 };
unsigned int DataStoreKeyInfo_png_len = 1;
unsigned char DataStoreKeyPages_png[] = { 0x00 };
unsigned int DataStoreKeyPages_png_len = 1;
unsigned char DataStoreListingPages_png[] = { 0x00 };
unsigned int DataStoreListingPages_png_len = 1;
unsigned char DataStoreObjectVersionInfo_png[] = { 0x00 };
unsigned int DataStoreObjectVersionInfo_png_len = 1;
unsigned char DataStoreOptions_png[] = { 0x00 };
unsigned int DataStoreOptions_png_len = 1;
unsigned char DataStorePages_png[] = { 0x00 };
unsigned int DataStorePages_png_len = 1;
unsigned char DataStoreService_png[] = { 0x00 };
unsigned int DataStoreService_png_len = 1;
unsigned char DataStoreSetOptions_png[] = { 0x00 };
unsigned int DataStoreSetOptions_png_len = 1;
unsigned char DataStoreVersionPages_png[] = { 0x00 };
unsigned int DataStoreVersionPages_png_len = 1;
unsigned char Debris_png[] = { 0x00 };
unsigned int Debris_png_len = 1;
unsigned char DebuggablePluginWatcher_png[] = { 0x00 };
unsigned int DebuggablePluginWatcher_png_len = 1;
unsigned char DebuggerBreakpoint_png[] = { 0x00 };
unsigned int DebuggerBreakpoint_png_len = 1;
unsigned char DebuggerConnection_png[] = { 0x00 };
unsigned int DebuggerConnection_png_len = 1;
unsigned char DebuggerConnectionManager_png[] = { 0x00 };
unsigned int DebuggerConnectionManager_png_len = 1;
unsigned char DebuggerLuaResponse_png[] = { 0x00 };
unsigned int DebuggerLuaResponse_png_len = 1;
unsigned char DebuggerManager_png[] = { 0x00 };
unsigned int DebuggerManager_png_len = 1;
unsigned char DebuggerUIService_png[] = { 0x00 };
unsigned int DebuggerUIService_png_len = 1;
unsigned char DebuggerVariable_png[] = { 0x00 };
unsigned int DebuggerVariable_png_len = 1;
unsigned char DebugSettings_png[] = { 0x00 };
unsigned int DebugSettings_png_len = 1;
unsigned char Decal_png[] = { 0x00 };
unsigned int Decal_png_len = 1;
unsigned char DepthOfFieldEffect_png[] = { 0x00 };
unsigned int DepthOfFieldEffect_png_len = 1;
unsigned char DeviceIdService_png[] = { 0x00 };
unsigned int DeviceIdService_png_len = 1;
unsigned char Dialog_png[] = { 0x00 };
unsigned int Dialog_png_len = 1;
unsigned char DialogChoice_png[] = { 0x00 };
unsigned int DialogChoice_png_len = 1;
unsigned char DistortionSoundEffect_png[] = { 0x00 };
unsigned int DistortionSoundEffect_png_len = 1;
unsigned char DockWidgetPluginGui_png[] = { 0x00 };
unsigned int DockWidgetPluginGui_png_len = 1;
unsigned char DoubleConstrainedValue_png[] = { 0x00 };
unsigned int DoubleConstrainedValue_png_len = 1;
unsigned char DraftsService_png[] = { 0x00 };
unsigned int DraftsService_png_len = 1;
unsigned char DragDetector_png[] = { 0x00 };
unsigned int DragDetector_png_len = 1;
unsigned char Dragger_png[] = { 0x00 };
unsigned int Dragger_png_len = 1;
unsigned char DraggerService_png[] = { 0x00 };
unsigned int DraggerService_png_len = 1;
unsigned char DynamicRotate_png[] = { 0x00 };
unsigned int DynamicRotate_png_len = 1;
unsigned char EchoSoundEffect_png[] = { 0x00 };
unsigned int EchoSoundEffect_png_len = 1;
unsigned char EmotesPages_png[] = { 0x00 };
unsigned int EmotesPages_png_len = 1;
unsigned char EqualizerSoundEffect_png[] = { 0x00 };
unsigned int EqualizerSoundEffect_png_len = 1;
unsigned char EulerRotationCurve_png[] = { 0x00 };
unsigned int EulerRotationCurve_png_len = 1;
unsigned char EventIngestService_png[] = { 0x00 };
unsigned int EventIngestService_png_len = 1;
unsigned char Explosion_png[] = { 0x00 };
unsigned int Explosion_png_len = 1;
unsigned char FaceAnimatorService_png[] = { 0x00 };
unsigned int FaceAnimatorService_png_len = 1;
unsigned char FaceControls_png[] = { 0x00 };
unsigned int FaceControls_png_len = 1;
unsigned char FaceInstance_png[] = { 0x00 };
unsigned int FaceInstance_png_len = 1;
unsigned char FacialAnimationRecordingService_png[] = { 0x00 };
unsigned int FacialAnimationRecordingService_png_len = 1;
unsigned char FacialAnimationStreamingService_png[] = { 0x00 };
unsigned int FacialAnimationStreamingService_png_len = 1;
unsigned char Feature_png[] = { 0x00 };
unsigned int Feature_png_len = 1;
unsigned char File_png[] = { 0x00 };
unsigned int File_png_len = 1;
unsigned char FileMesh_png[] = { 0x00 };
unsigned int FileMesh_png_len = 1;
unsigned char FilteredSelection_png[] = { 0x00 };
unsigned int FilteredSelection_png_len = 1;
unsigned char Fire_png[] = { 0x00 };
unsigned int Fire_png_len = 1;
unsigned char Flag_png[] = { 0x00 };
unsigned int Flag_png_len = 1;
unsigned char FlagStand_png[] = { 0x00 };
unsigned int FlagStand_png_len = 1;
unsigned char FlagStandService_png[] = { 0x00 };
unsigned int FlagStandService_png_len = 1;
unsigned char FlangeSoundEffect_png[] = { 0x00 };
unsigned int FlangeSoundEffect_png_len = 1;
unsigned char FloatCurve_png[] = { 0x00 };
unsigned int FloatCurve_png_len = 1;
unsigned char FloorWire_png[] = { 0x00 };
unsigned int FloorWire_png_len = 1;
unsigned char FlyweightService_png[] = { 0x00 };
unsigned int FlyweightService_png_len = 1;
unsigned char Folder_png[] = { 0x00 };
unsigned int Folder_png_len = 1;
unsigned char ForceField_png[] = { 0x00 };
unsigned int ForceField_png_len = 1;
unsigned char FormFactorPart_png[] = { 0x00 };
unsigned int FormFactorPart_png_len = 1;
unsigned char Frame_png[] = { 0x00 };
unsigned int Frame_png_len = 1;
unsigned char FriendPages_png[] = { 0x00 };
unsigned int FriendPages_png_len = 1;
unsigned char FriendService_png[] = { 0x00 };
unsigned int FriendService_png_len = 1;
unsigned char FunctionalTest_png[] = { 0x00 };
unsigned int FunctionalTest_png_len = 1;
unsigned char GamepadService_png[] = { 0x00 };
unsigned int GamepadService_png_len = 1;
unsigned char GamePassService_png[] = { 0x00 };
unsigned int GamePassService_png_len = 1;
unsigned char GenericSettings_png[] = { 0x00 };
unsigned int GenericSettings_png_len = 1;
unsigned char Geometry_png[] = { 0x00 };
unsigned int Geometry_png_len = 1;
unsigned char GetTextBoundsParams_png[] = { 0x00 };
unsigned int GetTextBoundsParams_png_len = 1;
unsigned char GlobalDataStore_png[] = { 0x00 };
unsigned int GlobalDataStore_png_len = 1;
unsigned char GlobalSettings_png[] = { 0x00 };
unsigned int GlobalSettings_png_len = 1;
unsigned char Glue_png[] = { 0x00 };
unsigned int Glue_png_len = 1;
unsigned char GoogleAnalyticsConfiguration_png[] = { 0x00 };
unsigned int GoogleAnalyticsConfiguration_png_len = 1;
unsigned char GroundController_png[] = { 0x00 };
unsigned int GroundController_png_len = 1;
unsigned char GroupService_png[] = { 0x00 };
unsigned int GroupService_png_len = 1;
unsigned char GuiBase_png[] = { 0x00 };
unsigned int GuiBase_png_len = 1;
unsigned char GuiBase2d_png[] = { 0x00 };
unsigned int GuiBase2d_png_len = 1;
unsigned char GuiBase3d_png[] = { 0x00 };
unsigned int GuiBase3d_png_len = 1;
unsigned char GuiButton_png[] = { 0x00 };
unsigned int GuiButton_png_len = 1;
unsigned char GuidRegistryService_png[] = { 0x00 };
unsigned int GuidRegistryService_png_len = 1;
unsigned char GuiLabel_png[] = { 0x00 };
unsigned int GuiLabel_png_len = 1;
unsigned char GuiMain_png[] = { 0x00 };
unsigned int GuiMain_png_len = 1;
unsigned char GuiObject_png[] = { 0x00 };
unsigned int GuiObject_png_len = 1;
unsigned char GuiService_png[] = { 0x00 };
unsigned int GuiService_png_len = 1;
unsigned char HandleAdornment_png[] = { 0x00 };
unsigned int HandleAdornment_png_len = 1;
unsigned char Handles_png[] = { 0x00 };
unsigned int Handles_png_len = 1;
unsigned char HandlesBase_png[] = { 0x00 };
unsigned int HandlesBase_png_len = 1;
unsigned char HapticService_png[] = { 0x00 };
unsigned int HapticService_png_len = 1;
unsigned char Hat_png[] = { 0x00 };
unsigned int Hat_png_len = 1;
unsigned char HeightmapImporterService_png[] = { 0x00 };
unsigned int HeightmapImporterService_png_len = 1;
unsigned char HeightmapImportService_png[] = { 0x00 };
unsigned int HeightmapImportService_png_len = 1;
unsigned char HiddenSurfaceRemovalAsset_png[] = { 0x00 };
unsigned int HiddenSurfaceRemovalAsset_png_len = 1;
unsigned char Highlight_png[] = { 0x00 };
unsigned int Highlight_png_len = 1;
unsigned char HingeConstraint_png[] = { 0x00 };
unsigned int HingeConstraint_png_len = 1;
unsigned char Hint_png[] = { 0x00 };
unsigned int Hint_png_len = 1;
unsigned char Hole_png[] = { 0x00 };
unsigned int Hole_png_len = 1;
unsigned char Hopper_png[] = { 0x00 };
unsigned int Hopper_png_len = 1;
unsigned char HopperBin_png[] = { 0x00 };
unsigned int HopperBin_png_len = 1;
unsigned char HSRDataContentProvider_png[] = { 0x00 };
unsigned int HSRDataContentProvider_png_len = 1;
unsigned char HttpRbxApiService_png[] = { 0x00 };
unsigned int HttpRbxApiService_png_len = 1;
unsigned char HttpRequest_png[] = { 0x00 };
unsigned int HttpRequest_png_len = 1;
unsigned char HttpService_png[] = { 0x00 };
unsigned int HttpService_png_len = 1;
unsigned char Humanoid_png[] = { 0x00 };
unsigned int Humanoid_png_len = 1;
unsigned char HumanoidController_png[] = { 0x00 };
unsigned int HumanoidController_png_len = 1;
unsigned char HumanoidDescription_png[] = { 0x00 };
unsigned int HumanoidDescription_png_len = 1;
unsigned char IKControl_png[] = { 0x00 };
unsigned int IKControl_png_len = 1;
unsigned char ILegacyStudioBridge_png[] = { 0x00 };
unsigned int ILegacyStudioBridge_png_len = 1;
unsigned char ImageButton_png[] = { 0x00 };
unsigned int ImageButton_png_len = 1;
unsigned char ImageHandleAdornment_png[] = { 0x00 };
unsigned int ImageHandleAdornment_png_len = 1;
unsigned char ImageLabel_png[] = { 0x00 };
unsigned int ImageLabel_png_len = 1;
unsigned char ImporterAnimationSettings_png[] = { 0x00 };
unsigned int ImporterAnimationSettings_png_len = 1;
unsigned char ImporterBaseSettings_png[] = { 0x00 };
unsigned int ImporterBaseSettings_png_len = 1;
unsigned char ImporterFacsSettings_png[] = { 0x00 };
unsigned int ImporterFacsSettings_png_len = 1;
unsigned char ImporterGroupSettings_png[] = { 0x00 };
unsigned int ImporterGroupSettings_png_len = 1;
unsigned char ImporterJointSettings_png[] = { 0x00 };
unsigned int ImporterJointSettings_png_len = 1;
unsigned char ImporterMaterialSettings_png[] = { 0x00 };
unsigned int ImporterMaterialSettings_png_len = 1;
unsigned char ImporterMeshSettings_png[] = { 0x00 };
unsigned int ImporterMeshSettings_png_len = 1;
unsigned char ImporterRootSettings_png[] = { 0x00 };
unsigned int ImporterRootSettings_png_len = 1;
unsigned char IncrementalPatchBuilder_png[] = { 0x00 };
unsigned int IncrementalPatchBuilder_png_len = 1;
unsigned char InputObject_png[] = { 0x00 };
unsigned int InputObject_png_len = 1;
unsigned char InsertService_png[] = { 0x00 };
unsigned int InsertService_png_len = 1;
unsigned char Instance_png[] = { 0x00 };
unsigned int Instance_png_len = 1;
unsigned char InstanceAdornment_png[] = { 0x00 };
unsigned int InstanceAdornment_png_len = 1;
unsigned char IntConstrainedValue_png[] = { 0x00 };
unsigned int IntConstrainedValue_png_len = 1;
unsigned char IntValue_png[] = { 0x00 };
unsigned int IntValue_png_len = 1;
unsigned char InventoryPages_png[] = { 0x00 };
unsigned int InventoryPages_png_len = 1;
unsigned char IXPService_png[] = { 0x00 };
unsigned int IXPService_png_len = 1;
unsigned char JointInstance_png[] = { 0x00 };
unsigned int JointInstance_png_len = 1;
unsigned char JointsService_png[] = { 0x00 };
unsigned int JointsService_png_len = 1;
unsigned char KeyboardService_png[] = { 0x00 };
unsigned int KeyboardService_png_len = 1;
unsigned char Keyframe_png[] = { 0x00 };
unsigned int Keyframe_png_len = 1;
unsigned char KeyframeMarker_png[] = { 0x00 };
unsigned int KeyframeMarker_png_len = 1;
unsigned char KeyframeSequence_png[] = { 0x00 };
unsigned int KeyframeSequence_png_len = 1;
unsigned char KeyframeSequenceProvider_png[] = { 0x00 };
unsigned int KeyframeSequenceProvider_png_len = 1;
unsigned char LanguageService_png[] = { 0x00 };
unsigned int LanguageService_png_len = 1;
unsigned char LayerCollector_png[] = { 0x00 };
unsigned int LayerCollector_png_len = 1;
unsigned char LegacyStudioBridge_png[] = { 0x00 };
unsigned int LegacyStudioBridge_png_len = 1;
unsigned char Light_png[] = { 0x00 };
unsigned int Light_png_len = 1;
unsigned char Lighting_png[] = { 0x00 };
unsigned int Lighting_png_len = 1;
unsigned char LinearVelocity_png[] = { 0x00 };
unsigned int LinearVelocity_png_len = 1;
unsigned char LineForce_png[] = { 0x00 };
unsigned int LineForce_png_len = 1;
unsigned char LineHandleAdornment_png[] = { 0x00 };
unsigned int LineHandleAdornment_png_len = 1;
unsigned char LocalDebuggerConnection_png[] = { 0x00 };
unsigned int LocalDebuggerConnection_png_len = 1;
unsigned char LocalizationService_png[] = { 0x00 };
unsigned int LocalizationService_png_len = 1;
unsigned char LocalizationTable_png[] = { 0x00 };
unsigned int LocalizationTable_png_len = 1;
unsigned char LocalScript_png[] = { 0x00 };
unsigned int LocalScript_png_len = 1;
unsigned char LocalStorageService_png[] = { 0x00 };
unsigned int LocalStorageService_png_len = 1;
unsigned char LodDataEntity_png[] = { 0x00 };
unsigned int LodDataEntity_png_len = 1;
unsigned char LodDataService_png[] = { 0x00 };
unsigned int LodDataService_png_len = 1;
unsigned char LoginService_png[] = { 0x00 };
unsigned int LoginService_png_len = 1;
unsigned char LogService_png[] = { 0x00 };
unsigned int LogService_png_len = 1;
unsigned char LSPFileSyncService_png[] = { 0x00 };
unsigned int LSPFileSyncService_png_len = 1;
unsigned char LuaSettings_png[] = { 0x00 };
unsigned int LuaSettings_png_len = 1;
unsigned char LuaSourceContainer_png[] = { 0x00 };
unsigned int LuaSourceContainer_png_len = 1;
unsigned char LuauScriptAnalyzerService_png[] = { 0x00 };
unsigned int LuauScriptAnalyzerService_png_len = 1;
unsigned char LuaWebService_png[] = { 0x00 };
unsigned int LuaWebService_png_len = 1;
unsigned char ManualGlue_png[] = { 0x00 };
unsigned int ManualGlue_png_len = 1;
unsigned char ManualSurfaceJointInstance_png[] = { 0x00 };
unsigned int ManualSurfaceJointInstance_png_len = 1;
unsigned char ManualWeld_png[] = { 0x00 };
unsigned int ManualWeld_png_len = 1;
unsigned char MarkerCurve_png[] = { 0x00 };
unsigned int MarkerCurve_png_len = 1;
unsigned char MarketplaceService_png[] = { 0x00 };
unsigned int MarketplaceService_png_len = 1;
unsigned char MaterialGenerationService_png[] = { 0x00 };
unsigned int MaterialGenerationService_png_len = 1;
unsigned char MaterialService_png[] = { 0x00 };
unsigned int MaterialService_png_len = 1;
unsigned char MaterialVariant_png[] = { 0x00 };
unsigned int MaterialVariant_png_len = 1;
unsigned char MemoryStoreQueue_png[] = { 0x00 };
unsigned int MemoryStoreQueue_png_len = 1;
unsigned char MemoryStoreService_png[] = { 0x00 };
unsigned int MemoryStoreService_png_len = 1;
unsigned char MemoryStoreSortedMap_png[] = { 0x00 };
unsigned int MemoryStoreSortedMap_png_len = 1;
unsigned char MemStorageConnection_png[] = { 0x00 };
unsigned int MemStorageConnection_png_len = 1;
unsigned char MemStorageService_png[] = { 0x00 };
unsigned int MemStorageService_png_len = 1;
unsigned char MeshContentProvider_png[] = { 0x00 };
unsigned int MeshContentProvider_png_len = 1;
unsigned char MeshPart_png[] = { 0x00 };
unsigned int MeshPart_png_len = 1;
unsigned char Message_png[] = { 0x00 };
unsigned int Message_png_len = 1;
unsigned char MessageBusConnection_png[] = { 0x00 };
unsigned int MessageBusConnection_png_len = 1;
unsigned char MessageBusService_png[] = { 0x00 };
unsigned int MessageBusService_png_len = 1;
unsigned char MessagingService_png[] = { 0x00 };
unsigned int MessagingService_png_len = 1;
unsigned char MetaBreakpoint_png[] = { 0x00 };
unsigned int MetaBreakpoint_png_len = 1;
unsigned char MetaBreakpointContext_png[] = { 0x00 };
unsigned int MetaBreakpointContext_png_len = 1;
unsigned char MetaBreakpointManager_png[] = { 0x00 };
unsigned int MetaBreakpointManager_png_len = 1;
unsigned char Model_png[] = { 0x00 };
unsigned int Model_png_len = 1;
unsigned char ModuleScript_png[] = { 0x00 };
unsigned int ModuleScript_png_len = 1;
unsigned char Motor_png[] = { 0x00 };
unsigned int Motor_png_len = 1;
unsigned char Motor6D_png[] = { 0x00 };
unsigned int Motor6D_png_len = 1;
unsigned char MotorFeature_png[] = { 0x00 };
unsigned int MotorFeature_png_len = 1;
unsigned char MouseService_png[] = { 0x00 };
unsigned int MouseService_png_len = 1;
unsigned char MultipleDocumentInterfaceInstance_png[] = { 0x00 };
unsigned int MultipleDocumentInterfaceInstance_png_len = 1;
unsigned char NegateOperation_png[] = { 0x00 };
unsigned int NegateOperation_png_len = 1;
unsigned char NetworkClient_png[] = { 0x00 };
unsigned int NetworkClient_png_len = 1;
unsigned char NetworkMarker_png[] = { 0x00 };
unsigned int NetworkMarker_png_len = 1;
unsigned char NetworkPeer_png[] = { 0x00 };
unsigned int NetworkPeer_png_len = 1;
unsigned char NetworkReplicator_png[] = { 0x00 };
unsigned int NetworkReplicator_png_len = 1;
unsigned char NetworkServer_png[] = { 0x00 };
unsigned int NetworkServer_png_len = 1;
unsigned char NetworkSettings_png[] = { 0x00 };
unsigned int NetworkSettings_png_len = 1;
unsigned char NoCollisionConstraint_png[] = { 0x00 };
unsigned int NoCollisionConstraint_png_len = 1;
unsigned char NonReplicatedCSGDictionaryService_png[] = { 0x00 };
unsigned int NonReplicatedCSGDictionaryService_png_len = 1;
unsigned char NotificationService_png[] = { 0x00 };
unsigned int NotificationService_png_len = 1;
unsigned char NumberPose_png[] = { 0x00 };
unsigned int NumberPose_png_len = 1;
unsigned char NumberValue_png[] = { 0x00 };
unsigned int NumberValue_png_len = 1;
unsigned char ObjectValue_png[] = { 0x00 };
unsigned int ObjectValue_png_len = 1;
unsigned char OrderedDataStore_png[] = { 0x00 };
unsigned int OrderedDataStore_png_len = 1;
unsigned char OutfitPages_png[] = { 0x00 };
unsigned int OutfitPages_png_len = 1;
unsigned char PackageLink_png[] = { 0x00 };
unsigned int PackageLink_png_len = 1;
unsigned char PackageService_png[] = { 0x00 };
unsigned int PackageService_png_len = 1;
unsigned char PackageUIService_png[] = { 0x00 };
unsigned int PackageUIService_png_len = 1;
unsigned char Pages_png[] = { 0x00 };
unsigned int Pages_png_len = 1;
unsigned char Pants_png[] = { 0x00 };
unsigned int Pants_png_len = 1;
unsigned char ParabolaAdornment_png[] = { 0x00 };
unsigned int ParabolaAdornment_png_len = 1;
unsigned char Part_png[] = { 0x00 };
unsigned int Part_png_len = 1;
unsigned char PartAdornment_png[] = { 0x00 };
unsigned int PartAdornment_png_len = 1;
unsigned char ParticleEmitter_png[] = { 0x00 };
unsigned int ParticleEmitter_png_len = 1;
unsigned char PartOperation_png[] = { 0x00 };
unsigned int PartOperation_png_len = 1;
unsigned char PartOperationAsset_png[] = { 0x00 };
unsigned int PartOperationAsset_png_len = 1;
unsigned char PatchMapping_png[] = { 0x00 };
unsigned int PatchMapping_png_len = 1;
unsigned char Path_png[] = { 0x00 };
unsigned int Path_png_len = 1;
unsigned char PathfindingLink_png[] = { 0x00 };
unsigned int PathfindingLink_png_len = 1;
unsigned char PathfindingModifier_png[] = { 0x00 };
unsigned int PathfindingModifier_png_len = 1;
unsigned char PathfindingService_png[] = { 0x00 };
unsigned int PathfindingService_png_len = 1;
unsigned char PausedState_png[] = { 0x00 };
unsigned int PausedState_png_len = 1;
unsigned char PausedStateBreakpoint_png[] = { 0x00 };
unsigned int PausedStateBreakpoint_png_len = 1;
unsigned char PausedStateException_png[] = { 0x00 };
unsigned int PausedStateException_png_len = 1;
unsigned char PermissionsService_png[] = { 0x00 };
unsigned int PermissionsService_png_len = 1;
unsigned char PhysicsService_png[] = { 0x00 };
unsigned int PhysicsService_png_len = 1;
unsigned char PhysicsSettings_png[] = { 0x00 };
unsigned int PhysicsSettings_png_len = 1;
unsigned char PitchShiftSoundEffect_png[] = { 0x00 };
unsigned int PitchShiftSoundEffect_png_len = 1;
unsigned char Plane_png[] = { 0x00 };
unsigned int Plane_png_len = 1;
unsigned char PlaneConstraint_png[] = { 0x00 };
unsigned int PlaneConstraint_png_len = 1;
unsigned char Platform_png[] = { 0x00 };
unsigned int Platform_png_len = 1;
unsigned char Player_png[] = { 0x00 };
unsigned int Player_png_len = 1;
unsigned char PlayerEmulatorService_png[] = { 0x00 };
unsigned int PlayerEmulatorService_png_len = 1;
unsigned char PlayerGui_png[] = { 0x00 };
unsigned int PlayerGui_png_len = 1;
unsigned char PlayerMouse_png[] = { 0x00 };
unsigned int PlayerMouse_png_len = 1;
unsigned char Players_png[] = { 0x00 };
unsigned int Players_png_len = 1;
unsigned char PlayerScripts_png[] = { 0x00 };
unsigned int PlayerScripts_png_len = 1;
unsigned char Plugin_png[] = { 0x00 };
unsigned int Plugin_png_len = 1;
unsigned char PluginAction_png[] = { 0x00 };
unsigned int PluginAction_png_len = 1;
unsigned char PluginDebugService_png[] = { 0x00 };
unsigned int PluginDebugService_png_len = 1;
unsigned char PluginDragEvent_png[] = { 0x00 };
unsigned int PluginDragEvent_png_len = 1;
unsigned char PluginGui_png[] = { 0x00 };
unsigned int PluginGui_png_len = 1;
unsigned char PluginGuiService_png[] = { 0x00 };
unsigned int PluginGuiService_png_len = 1;
unsigned char PluginManagementService_png[] = { 0x00 };
unsigned int PluginManagementService_png_len = 1;
unsigned char PluginManager_png[] = { 0x00 };
unsigned int PluginManager_png_len = 1;
unsigned char PluginManagerInterface_png[] = { 0x00 };
unsigned int PluginManagerInterface_png_len = 1;
unsigned char PluginMenu_png[] = { 0x00 };
unsigned int PluginMenu_png_len = 1;
unsigned char PluginMouse_png[] = { 0x00 };
unsigned int PluginMouse_png_len = 1;
unsigned char PluginPolicyService_png[] = { 0x00 };
unsigned int PluginPolicyService_png_len = 1;
unsigned char PluginToolbar_png[] = { 0x00 };
unsigned int PluginToolbar_png_len = 1;
unsigned char PluginToolbarButton_png[] = { 0x00 };
unsigned int PluginToolbarButton_png_len = 1;
unsigned char PointLight_png[] = { 0x00 };
unsigned int PointLight_png_len = 1;
unsigned char PointsService_png[] = { 0x00 };
unsigned int PointsService_png_len = 1;
unsigned char PolicyService_png[] = { 0x00 };
unsigned int PolicyService_png_len = 1;
unsigned char Pose_png[] = { 0x00 };
unsigned int Pose_png_len = 1;
unsigned char PoseBase_png[] = { 0x00 };
unsigned int PoseBase_png_len = 1;
unsigned char PostEffect_png[] = { 0x00 };
unsigned int PostEffect_png_len = 1;
unsigned char PrismaticConstraint_png[] = { 0x00 };
unsigned int PrismaticConstraint_png_len = 1;
unsigned char ProcessInstancePhysicsService_png[] = { 0x00 };
unsigned int ProcessInstancePhysicsService_png_len = 1;
unsigned char ProximityPrompt_png[] = { 0x00 };
unsigned int ProximityPrompt_png_len = 1;
unsigned char ProximityPromptService_png[] = { 0x00 };
unsigned int ProximityPromptService_png_len = 1;
unsigned char PublishService_png[] = { 0x00 };
unsigned int PublishService_png_len = 1;
unsigned char PVAdornment_png[] = { 0x00 };
unsigned int PVAdornment_png_len = 1;
unsigned char PVInstance_png[] = { 0x00 };
unsigned int PVInstance_png_len = 1;
unsigned char QWidgetPluginGui_png[] = { 0x00 };
unsigned int QWidgetPluginGui_png_len = 1;
unsigned char RayValue_png[] = { 0x00 };
unsigned int RayValue_png_len = 1;
unsigned char RbxAnalyticsService_png[] = { 0x00 };
unsigned int RbxAnalyticsService_png_len = 1;
unsigned char ReflectionMetadata_png[] = { 0x00 };
unsigned int ReflectionMetadata_png_len = 1;
unsigned char ReflectionMetadataCallbacks_png[] = { 0x00 };
unsigned int ReflectionMetadataCallbacks_png_len = 1;
unsigned char ReflectionMetadataClass_png[] = { 0x00 };
unsigned int ReflectionMetadataClass_png_len = 1;
unsigned char ReflectionMetadataClasses_png[] = { 0x00 };
unsigned int ReflectionMetadataClasses_png_len = 1;
unsigned char ReflectionMetadataEnum_png[] = { 0x00 };
unsigned int ReflectionMetadataEnum_png_len = 1;
unsigned char ReflectionMetadataEnumItem_png[] = { 0x00 };
unsigned int ReflectionMetadataEnumItem_png_len = 1;
unsigned char ReflectionMetadataEnums_png[] = { 0x00 };
unsigned int ReflectionMetadataEnums_png_len = 1;
unsigned char ReflectionMetadataEvents_png[] = { 0x00 };
unsigned int ReflectionMetadataEvents_png_len = 1;
unsigned char ReflectionMetadataFunctions_png[] = { 0x00 };
unsigned int ReflectionMetadataFunctions_png_len = 1;
unsigned char ReflectionMetadataItem_png[] = { 0x00 };
unsigned int ReflectionMetadataItem_png_len = 1;
unsigned char ReflectionMetadataMember_png[] = { 0x00 };
unsigned int ReflectionMetadataMember_png_len = 1;
unsigned char ReflectionMetadataProperties_png[] = { 0x00 };
unsigned int ReflectionMetadataProperties_png_len = 1;
unsigned char ReflectionMetadataYieldFunctions_png[] = { 0x00 };
unsigned int ReflectionMetadataYieldFunctions_png_len = 1;
unsigned char RemoteDebuggerServer_png[] = { 0x00 };
unsigned int RemoteDebuggerServer_png_len = 1;
unsigned char RemoteEvent_png[] = { 0x00 };
unsigned int RemoteEvent_png_len = 1;
unsigned char RemoteFunction_png[] = { 0x00 };
unsigned int RemoteFunction_png_len = 1;
unsigned char RenderingTest_png[] = { 0x00 };
unsigned int RenderingTest_png_len = 1;
unsigned char RenderSettings_png[] = { 0x00 };
unsigned int RenderSettings_png_len = 1;
unsigned char ReplicatedFirst_png[] = { 0x00 };
unsigned int ReplicatedFirst_png_len = 1;
unsigned char ReplicatedStorage_png[] = { 0x00 };
unsigned int ReplicatedStorage_png_len = 1;
unsigned char ReverbSoundEffect_png[] = { 0x00 };
unsigned int ReverbSoundEffect_png_len = 1;
unsigned char RigidConstraint_png[] = { 0x00 };
unsigned int RigidConstraint_png_len = 1;
unsigned char RobloxPluginGuiService_png[] = { 0x00 };
unsigned int RobloxPluginGuiService_png_len = 1;
unsigned char RobloxReplicatedStorage_png[] = { 0x00 };
unsigned int RobloxReplicatedStorage_png_len = 1;
unsigned char RocketPropulsion_png[] = { 0x00 };
unsigned int RocketPropulsion_png_len = 1;
unsigned char RodConstraint_png[] = { 0x00 };
unsigned int RodConstraint_png_len = 1;
unsigned char RopeConstraint_png[] = { 0x00 };
unsigned int RopeConstraint_png_len = 1;
unsigned char RotateP_png[] = { 0x00 };
unsigned int RotateP_png_len = 1;
unsigned char RotateV_png[] = { 0x00 };
unsigned int RotateV_png_len = 1;
unsigned char RotationCurve_png[] = { 0x00 };
unsigned int RotationCurve_png_len = 1;
unsigned char RtMessagingService_png[] = { 0x00 };
unsigned int RtMessagingService_png_len = 1;
unsigned char RunningAverageItemDouble_png[] = { 0x00 };
unsigned int RunningAverageItemDouble_png_len = 1;
unsigned char RunningAverageItemInt_png[] = { 0x00 };
unsigned int RunningAverageItemInt_png_len = 1;
unsigned char RunningAverageTimeIntervalItem_png[] = { 0x00 };
unsigned int RunningAverageTimeIntervalItem_png_len = 1;
unsigned char RunService_png[] = { 0x00 };
unsigned int RunService_png_len = 1;
unsigned char RuntimeScriptService_png[] = { 0x00 };
unsigned int RuntimeScriptService_png_len = 1;
unsigned char ScreenGui_png[] = { 0x00 };
unsigned int ScreenGui_png_len = 1;
unsigned char ScreenshotHud_png[] = { 0x00 };
unsigned int ScreenshotHud_png_len = 1;
unsigned char Script_png[] = { 0x00 };
unsigned int Script_png_len = 1;
unsigned char ScriptChangeService_png[] = { 0x00 };
unsigned int ScriptChangeService_png_len = 1;
unsigned char ScriptCloneWatcher_png[] = { 0x00 };
unsigned int ScriptCloneWatcher_png_len = 1;
unsigned char ScriptCloneWatcherHelper_png[] = { 0x00 };
unsigned int ScriptCloneWatcherHelper_png_len = 1;
unsigned char ScriptContext_png[] = { 0x00 };
unsigned int ScriptContext_png_len = 1;
unsigned char ScriptDebugger_png[] = { 0x00 };
unsigned int ScriptDebugger_png_len = 1;
unsigned char ScriptDocument_png[] = { 0x00 };
unsigned int ScriptDocument_png_len = 1;
unsigned char ScriptEditorService_png[] = { 0x00 };
unsigned int ScriptEditorService_png_len = 1;
unsigned char ScriptRegistrationService_png[] = { 0x00 };
unsigned int ScriptRegistrationService_png_len = 1;
unsigned char ScriptService_png[] = { 0x00 };
unsigned int ScriptService_png_len = 1;
unsigned char ScrollingFrame_png[] = { 0x00 };
unsigned int ScrollingFrame_png_len = 1;
unsigned char Seat_png[] = { 0x00 };
unsigned int Seat_png_len = 1;
unsigned char Selection_png[] = { 0x00 };
unsigned int Selection_png_len = 1;
unsigned char SelectionBox_png[] = { 0x00 };
unsigned int SelectionBox_png_len = 1;
unsigned char SelectionLasso_png[] = { 0x00 };
unsigned int SelectionLasso_png_len = 1;
unsigned char SelectionPartLasso_png[] = { 0x00 };
unsigned int SelectionPartLasso_png_len = 1;
unsigned char SelectionPointLasso_png[] = { 0x00 };
unsigned int SelectionPointLasso_png_len = 1;
unsigned char SelectionSphere_png[] = { 0x00 };
unsigned int SelectionSphere_png_len = 1;
unsigned char ServerReplicator_png[] = { 0x00 };
unsigned int ServerReplicator_png_len = 1;
unsigned char ServerScriptService_png[] = { 0x00 };
unsigned int ServerScriptService_png_len = 1;
unsigned char ServerStorage_png[] = { 0x00 };
unsigned int ServerStorage_png_len = 1;
unsigned char ServiceProvider_png[] = { 0x00 };
unsigned int ServiceProvider_png_len = 1;
unsigned char ServiceVisibilityService_png[] = { 0x00 };
unsigned int ServiceVisibilityService_png_len = 1;
unsigned char SessionService_png[] = { 0x00 };
unsigned int SessionService_png_len = 1;
unsigned char shield_go_png[] = { 0x00 };
unsigned int shield_go_png_len = 1;
unsigned char Shirt_png[] = { 0x00 };
unsigned int Shirt_png_len = 1;
unsigned char ShirtGraphic_png[] = { 0x00 };
unsigned int ShirtGraphic_png_len = 1;
unsigned char ShorelineUpgraderService_png[] = { 0x00 };
unsigned int ShorelineUpgraderService_png_len = 1;
unsigned char SkateboardController_png[] = { 0x00 };
unsigned int SkateboardController_png_len = 1;
unsigned char SkateboardPlatform_png[] = { 0x00 };
unsigned int SkateboardPlatform_png_len = 1;
unsigned char Skin_png[] = { 0x00 };
unsigned int Skin_png_len = 1;
unsigned char Sky_png[] = { 0x00 };
unsigned int Sky_png_len = 1;
unsigned char SlidingBallConstraint_png[] = { 0x00 };
unsigned int SlidingBallConstraint_png_len = 1;
unsigned char Smoke_png[] = { 0x00 };
unsigned int Smoke_png_len = 1;
unsigned char Snap_png[] = { 0x00 };
unsigned int Snap_png_len = 1;
unsigned char SnippetService_png[] = { 0x00 };
unsigned int SnippetService_png_len = 1;
unsigned char SocialService_png[] = { 0x00 };
unsigned int SocialService_png_len = 1;
unsigned char SolidModelContentProvider_png[] = { 0x00 };
unsigned int SolidModelContentProvider_png_len = 1;
unsigned char Sound_png[] = { 0x00 };
unsigned int Sound_png_len = 1;
unsigned char SoundEffect_png[] = { 0x00 };
unsigned int SoundEffect_png_len = 1;
unsigned char SoundGroup_png[] = { 0x00 };
unsigned int SoundGroup_png_len = 1;
unsigned char SoundService_png[] = { 0x00 };
unsigned int SoundService_png_len = 1;
unsigned char Sparkles_png[] = { 0x00 };
unsigned int Sparkles_png_len = 1;
unsigned char SpawnerService_png[] = { 0x00 };
unsigned int SpawnerService_png_len = 1;
unsigned char SpawnLocation_png[] = { 0x00 };
unsigned int SpawnLocation_png_len = 1;
unsigned char Speaker_png[] = { 0x00 };
unsigned int Speaker_png_len = 1;
unsigned char SpecialMesh_png[] = { 0x00 };
unsigned int SpecialMesh_png_len = 1;
unsigned char SphereHandleAdornment_png[] = { 0x00 };
unsigned int SphereHandleAdornment_png_len = 1;
unsigned char SpotLight_png[] = { 0x00 };
unsigned int SpotLight_png_len = 1;
unsigned char SpringConstraint_png[] = { 0x00 };
unsigned int SpringConstraint_png_len = 1;
unsigned char StackFrame_png[] = { 0x00 };
unsigned int StackFrame_png_len = 1;
unsigned char StandalonePluginScripts_png[] = { 0x00 };
unsigned int StandalonePluginScripts_png_len = 1;
unsigned char StandardPages_png[] = { 0x00 };
unsigned int StandardPages_png_len = 1;
unsigned char StarterCharacterScripts_png[] = { 0x00 };
unsigned int StarterCharacterScripts_png_len = 1;
unsigned char StarterGear_png[] = { 0x00 };
unsigned int StarterGear_png_len = 1;
unsigned char StarterGui_png[] = { 0x00 };
unsigned int StarterGui_png_len = 1;
unsigned char StarterPack_png[] = { 0x00 };
unsigned int StarterPack_png_len = 1;
unsigned char StarterPlayer_png[] = { 0x00 };
unsigned int StarterPlayer_png_len = 1;
unsigned char StarterPlayerScripts_png[] = { 0x00 };
unsigned int StarterPlayerScripts_png_len = 1;
unsigned char Stats_png[] = { 0x00 };
unsigned int Stats_png_len = 1;
unsigned char StatsItem_png[] = { 0x00 };
unsigned int StatsItem_png_len = 1;
unsigned char Status_png[] = { 0x00 };
unsigned int Status_png_len = 1;
unsigned char StopWatchReporter_png[] = { 0x00 };
unsigned int StopWatchReporter_png_len = 1;
unsigned char StringValue_png[] = { 0x00 };
unsigned int StringValue_png_len = 1;
unsigned char Studio_png[] = { 0x00 };
unsigned int Studio_png_len = 1;
unsigned char StudioAssetService_png[] = { 0x00 };
unsigned int StudioAssetService_png_len = 1;
unsigned char StudioData_png[] = { 0x00 };
unsigned int StudioData_png_len = 1;
unsigned char StudioDeviceEmulatorService_png[] = { 0x00 };
unsigned int StudioDeviceEmulatorService_png_len = 1;
unsigned char StudioHighDpiService_png[] = { 0x00 };
unsigned int StudioHighDpiService_png_len = 1;
unsigned char StudioPublishService_png[] = { 0x00 };
unsigned int StudioPublishService_png_len = 1;
unsigned char StudioScriptDebugEventListener_png[] = { 0x00 };
unsigned int StudioScriptDebugEventListener_png_len = 1;
unsigned char StudioService_png[] = { 0x00 };
unsigned int StudioService_png_len = 1;
unsigned char StudioTheme_png[] = { 0x00 };
unsigned int StudioTheme_png_len = 1;
unsigned char SunRaysEffect_png[] = { 0x00 };
unsigned int SunRaysEffect_png_len = 1;
unsigned char SurfaceAppearance_png[] = { 0x00 };
unsigned int SurfaceAppearance_png_len = 1;
unsigned char SurfaceGui_png[] = { 0x00 };
unsigned int SurfaceGui_png_len = 1;
unsigned char SurfaceGuiBase_png[] = { 0x00 };
unsigned int SurfaceGuiBase_png_len = 1;
unsigned char SurfaceLight_png[] = { 0x00 };
unsigned int SurfaceLight_png_len = 1;
unsigned char SurfaceSelection_png[] = { 0x00 };
unsigned int SurfaceSelection_png_len = 1;
unsigned char SwimController_png[] = { 0x00 };
unsigned int SwimController_png_len = 1;
unsigned char Team_png[] = { 0x00 };
unsigned int Team_png_len = 1;
unsigned char TeamCreateService_png[] = { 0x00 };
unsigned int TeamCreateService_png_len = 1;
unsigned char Teams_png[] = { 0x00 };
unsigned int Teams_png_len = 1;
unsigned char TeleportAsyncResult_png[] = { 0x00 };
unsigned int TeleportAsyncResult_png_len = 1;
unsigned char TeleportOptions_png[] = { 0x00 };
unsigned int TeleportOptions_png_len = 1;
unsigned char TeleportService_png[] = { 0x00 };
unsigned int TeleportService_png_len = 1;
unsigned char TemporaryCageMeshProvider_png[] = { 0x00 };
unsigned int TemporaryCageMeshProvider_png_len = 1;
unsigned char TemporaryScriptService_png[] = { 0x00 };
unsigned int TemporaryScriptService_png_len = 1;
unsigned char Terrain_png[] = { 0x00 };
unsigned int Terrain_png_len = 1;
unsigned char TerrainDetail_png[] = { 0x00 };
unsigned int TerrainDetail_png_len = 1;
unsigned char TerrainRegion_png[] = { 0x00 };
unsigned int TerrainRegion_png_len = 1;
unsigned char TestService_png[] = { 0x00 };
unsigned int TestService_png_len = 1;
unsigned char TextBox_png[] = { 0x00 };
unsigned int TextBox_png_len = 1;
unsigned char TextBoxService_png[] = { 0x00 };
unsigned int TextBoxService_png_len = 1;
unsigned char TextButton_png[] = { 0x00 };
unsigned int TextButton_png_len = 1;
unsigned char TextChannel_png[] = { 0x00 };
unsigned int TextChannel_png_len = 1;
unsigned char TextChatCommand_png[] = { 0x00 };
unsigned int TextChatCommand_png_len = 1;
unsigned char TextChatConfigurations_png[] = { 0x00 };
unsigned int TextChatConfigurations_png_len = 1;
unsigned char TextChatMessage_png[] = { 0x00 };
unsigned int TextChatMessage_png_len = 1;
unsigned char TextChatMessageProperties_png[] = { 0x00 };
unsigned int TextChatMessageProperties_png_len = 1;
unsigned char TextChatService_png[] = { 0x00 };
unsigned int TextChatService_png_len = 1;
unsigned char TextFilterResult_png[] = { 0x00 };
unsigned int TextFilterResult_png_len = 1;
unsigned char TextLabel_png[] = { 0x00 };
unsigned int TextLabel_png_len = 1;
unsigned char TextService_png[] = { 0x00 };
unsigned int TextService_png_len = 1;
unsigned char TextSource_png[] = { 0x00 };
unsigned int TextSource_png_len = 1;
unsigned char Texture_png[] = { 0x00 };
unsigned int Texture_png_len = 1;
unsigned char ThirdPartyUserService_png[] = { 0x00 };
unsigned int ThirdPartyUserService_png_len = 1;
unsigned char ThreadState_png[] = { 0x00 };
unsigned int ThreadState_png_len = 1;
unsigned char TimerService_png[] = { 0x00 };
unsigned int TimerService_png_len = 1;
unsigned char ToastNotificationService_png[] = { 0x00 };
unsigned int ToastNotificationService_png_len = 1;
unsigned char Tool_png[] = { 0x00 };
unsigned int Tool_png_len = 1;
unsigned char ToolboxService_png[] = { 0x00 };
unsigned int ToolboxService_png_len = 1;
unsigned char ToolScript_png[] = { 0x00 };
unsigned int ToolScript_png_len = 1;
unsigned char Torque_png[] = { 0x00 };
unsigned int Torque_png_len = 1;
unsigned char TorsionSpringConstraint_png[] = { 0x00 };
unsigned int TorsionSpringConstraint_png_len = 1;
unsigned char TotalCountTimeIntervalItem_png[] = { 0x00 };
unsigned int TotalCountTimeIntervalItem_png_len = 1;
unsigned char TouchInputService_png[] = { 0x00 };
unsigned int TouchInputService_png_len = 1;
unsigned char TouchTransmitter_png[] = { 0x00 };
unsigned int TouchTransmitter_png_len = 1;
unsigned char TracerService_png[] = { 0x00 };
unsigned int TracerService_png_len = 1;
unsigned char TrackerStreamAnimation_png[] = { 0x00 };
unsigned int TrackerStreamAnimation_png_len = 1;
unsigned char Trail_png[] = { 0x00 };
unsigned int Trail_png_len = 1;
unsigned char Translator_png[] = { 0x00 };
unsigned int Translator_png_len = 1;
unsigned char TremoloSoundEffect_png[] = { 0x00 };
unsigned int TremoloSoundEffect_png_len = 1;
unsigned char TriangleMeshPart_png[] = { 0x00 };
unsigned int TriangleMeshPart_png_len = 1;
unsigned char TrussPart_png[] = { 0x00 };
unsigned int TrussPart_png_len = 1;
unsigned char Tween_png[] = { 0x00 };
unsigned int Tween_png_len = 1;
unsigned char TweenBase_png[] = { 0x00 };
unsigned int TweenBase_png_len = 1;
unsigned char TweenService_png[] = { 0x00 };
unsigned int TweenService_png_len = 1;
unsigned char UGCValidationService_png[] = { 0x00 };
unsigned int UGCValidationService_png_len = 1;
unsigned char UIAspectRatioConstraint_png[] = { 0x00 };
unsigned int UIAspectRatioConstraint_png_len = 1;
unsigned char UIBase_png[] = { 0x00 };
unsigned int UIBase_png_len = 1;
unsigned char UIComponent_png[] = { 0x00 };
unsigned int UIComponent_png_len = 1;
unsigned char UIConstraint_png[] = { 0x00 };
unsigned int UIConstraint_png_len = 1;
unsigned char UICorner_png[] = { 0x00 };
unsigned int UICorner_png_len = 1;
unsigned char UIGradient_png[] = { 0x00 };
unsigned int UIGradient_png_len = 1;
unsigned char UIGridLayout_png[] = { 0x00 };
unsigned int UIGridLayout_png_len = 1;
unsigned char UIGridStyleLayout_png[] = { 0x00 };
unsigned int UIGridStyleLayout_png_len = 1;
unsigned char UILayout_png[] = { 0x00 };
unsigned int UILayout_png_len = 1;
unsigned char UIListLayout_png[] = { 0x00 };
unsigned int UIListLayout_png_len = 1;
unsigned char UIPadding_png[] = { 0x00 };
unsigned int UIPadding_png_len = 1;
unsigned char UIPageLayout_png[] = { 0x00 };
unsigned int UIPageLayout_png_len = 1;
unsigned char UIScale_png[] = { 0x00 };
unsigned int UIScale_png_len = 1;
unsigned char UISizeConstraint_png[] = { 0x00 };
unsigned int UISizeConstraint_png_len = 1;
unsigned char UIStroke_png[] = { 0x00 };
unsigned int UIStroke_png_len = 1;
unsigned char UITableLayout_png[] = { 0x00 };
unsigned int UITableLayout_png_len = 1;
unsigned char UITextSizeConstraint_png[] = { 0x00 };
unsigned int UITextSizeConstraint_png_len = 1;
unsigned char UnionOperation_png[] = { 0x00 };
unsigned int UnionOperation_png_len = 1;
unsigned char UniversalConstraint_png[] = { 0x00 };
unsigned int UniversalConstraint_png_len = 1;
unsigned char UnvalidatedAssetService_png[] = { 0x00 };
unsigned int UnvalidatedAssetService_png_len = 1;
unsigned char UserGameSettings_png[] = { 0x00 };
unsigned int UserGameSettings_png_len = 1;
unsigned char UserInputService_png[] = { 0x00 };
unsigned int UserInputService_png_len = 1;
unsigned char UserService_png[] = { 0x00 };
unsigned int UserService_png_len = 1;
unsigned char UserSettings_png[] = { 0x00 };
unsigned int UserSettings_png_len = 1;
unsigned char UserStorageService_png[] = { 0x00 };
unsigned int UserStorageService_png_len = 1;
unsigned char ValueBase_png[] = { 0x00 };
unsigned int ValueBase_png_len = 1;
unsigned char Vector3Curve_png[] = { 0x00 };
unsigned int Vector3Curve_png_len = 1;
unsigned char Vector3Value_png[] = { 0x00 };
unsigned int Vector3Value_png_len = 1;
unsigned char VectorForce_png[] = { 0x00 };
unsigned int VectorForce_png_len = 1;
unsigned char VehicleController_png[] = { 0x00 };
unsigned int VehicleController_png_len = 1;
unsigned char VehicleSeat_png[] = { 0x00 };
unsigned int VehicleSeat_png_len = 1;
unsigned char VelocityMotor_png[] = { 0x00 };
unsigned int VelocityMotor_png_len = 1;
unsigned char VersionControlService_png[] = { 0x00 };
unsigned int VersionControlService_png_len = 1;
unsigned char VideoCaptureService_png[] = { 0x00 };
unsigned int VideoCaptureService_png_len = 1;
unsigned char VideoFrame_png[] = { 0x00 };
unsigned int VideoFrame_png_len = 1;
unsigned char ViewportFrame_png[] = { 0x00 };
unsigned int ViewportFrame_png_len = 1;
unsigned char VirtualInputManager_png[] = { 0x00 };
unsigned int VirtualInputManager_png_len = 1;
unsigned char VirtualUser_png[] = { 0x00 };
unsigned int VirtualUser_png_len = 1;
unsigned char VisibilityService_png[] = { 0x00 };
unsigned int VisibilityService_png_len = 1;
unsigned char Visit_png[] = { 0x00 };
unsigned int Visit_png_len = 1;
unsigned char VoiceChannel_png[] = { 0x00 };
unsigned int VoiceChannel_png_len = 1;
unsigned char VoiceChatInternal_png[] = { 0x00 };
unsigned int VoiceChatInternal_png_len = 1;
unsigned char VoiceChatService_png[] = { 0x00 };
unsigned int VoiceChatService_png_len = 1;
unsigned char VoiceSource_png[] = { 0x00 };
unsigned int VoiceSource_png_len = 1;
unsigned char VRService_png[] = { 0x00 };
unsigned int VRService_png_len = 1;
unsigned char WedgePart_png[] = { 0x00 };
unsigned int WedgePart_png_len = 1;
unsigned char Weld_png[] = { 0x00 };
unsigned int Weld_png_len = 1;
unsigned char WeldConstraint_png[] = { 0x00 };
unsigned int WeldConstraint_png_len = 1;
unsigned char WireframeHandleAdornment_png[] = { 0x00 };
unsigned int WireframeHandleAdornment_png_len = 1;
unsigned char Workspace_png[] = { 0x00 };
unsigned int Workspace_png_len = 1;
unsigned char WorldModel_png[] = { 0x00 };
unsigned int WorldModel_png_len = 1;
unsigned char WorldRoot_png[] = { 0x00 };
unsigned int WorldRoot_png_len = 1;
unsigned char WrapLayer_png[] = { 0x00 };
unsigned int WrapLayer_png_len = 1;
unsigned char WrapLayerYellowWarning_png[] = { 0x00 };
unsigned int WrapLayerYellowWarning_png_len = 1;
unsigned char WrapTarget_png[] = { 0x00 };
unsigned int WrapTarget_png_len = 1;
unsigned char WrapTargetYellowWarning_png[] = { 0x00 };
unsigned int WrapTargetYellowWarning_png_len = 1;

#include <Windows.h>
#include <commdlg.h>
#include <algorithm>
#include <atomic>
#include <chrono>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <filesystem>
#include <iostream>
#include <memory>
#include <mutex>
#include <string>
#include <thread>
#include <unordered_map>
#include <vector>
namespace thenwefuckin::explorer
{
namespace
{
constexpr int kMaxTreeNodes = 1500;
constexpr int kMaxKidsShown = 150;
constexpr int kMaxKidsCached = 200;
constexpr int kMaxDepth = 10;
char s_search[64] = "";
int s_filter = 0;
uintptr_t s_selected = 0;
std::string s_status = "idle";
std::mutex s_statusMtx;
void set_status(const std::string& s)
{
    std::lock_guard<std::mutex> lk(s_statusMtx);
    s_status = s;
}
uintptr_t explorer_datamodel();
std::string get_status()
{
    std::lock_guard<std::mutex> lk(s_statusMtx);
    return s_status;
}
void exp_log(const std::string& msg)
{
    LOG("explorer", msg.c_str());
}
struct SnapNode
{
    std::string name;
    std::string cls;
    uintptr_t parent = 0;
    std::vector<uintptr_t> kids;
};
using SnapMap = std::unordered_map<uintptr_t, SnapNode>;
std::atomic<std::shared_ptr<const SnapMap>> s_snapAtomic;
std::mutex s_snapPubMtx;
std::atomic<bool> s_snapReady{ false };
std::atomic<bool> s_snapRunning{ false };
std::atomic<size_t> s_snapCount{ 0 };
uintptr_t s_snapDm = 0;
std::atomic<long long> s_dbgViewHit{ 0 };
std::atomic<long long> s_dbgViewMiss{ 0 };
std::atomic<long long> s_dbgLiveFallback{ 0 };
std::atomic<long long> s_dbgCacheHit{ 0 };
std::atomic<long long> s_dbgCacheMiss{ 0 };
std::chrono::steady_clock::time_point s_dbgScanStart{};
std::chrono::steady_clock::time_point s_dbgLastWaitLog{};
void start_snapshot(uintptr_t dm)
{
    if (!dm || s_snapRunning.exchange(true))
        return;
    s_snapDm = dm;
    s_snapReady.store(false);
    s_snapCount.store(0);
    s_dbgScanStart = std::chrono::steady_clock::now();
    std::thread([dm]() {
        auto t0 = std::chrono::steady_clock::now();
        {
            node rt{ dm };
            auto rk = rt.children();
            char b[160];
            std::snprintf(b, sizeof(b), "snapshot scan started dm=0x%llX rootKids=%zu",
                (unsigned long long)dm, rk.size());
            exp_log(b);
        }
        std::unordered_map<uintptr_t, SnapNode> tmp;
        tmp.reserve(100000);
        std::vector<uintptr_t> stack;
        stack.push_back(dm);
        size_t visited = 0;
        bool capped = false;
        while (!stack.empty() && tmp.size() < 150000 && visited < 200000)
        {
            uintptr_t addr = stack.back();
            stack.pop_back();
            ++visited;
            if ((visited & 1023) == 0)
            {
                if (std::chrono::steady_clock::now() - t0 > std::chrono::seconds(8))
                {
                    capped = true;
                    break;
                }
            }
            if (tmp.find(addr) != tmp.end())
                continue;
            node inst{ addr };
            std::string nm = inst.name();
            if (nm.empty())
                nm = "Unnamed";
            if (nm.size() > 120)
                nm.resize(120);
            std::string cl = inst.class_name();
            if (cl.size() > 64)
                cl.resize(64);
            auto kids = inst.children();
            SnapNode sn;
            sn.name = std::move(nm);
            sn.cls = std::move(cl);
            sn.kids.reserve(kids.size());
            for (auto& k : kids)
            {
                if (k.addr)
                    sn.kids.push_back(k.addr);
            }
            tmp[addr] = std::move(sn);
            auto& kk = tmp[addr].kids;
            for (auto it = kk.rbegin(); it != kk.rend(); ++it)
                stack.push_back(*it);
            if ((tmp.size() & 511) == 0)
                s_snapCount.store(tmp.size());
            if ((visited & 16383) == 0)
            {
                char pb[128];
                std::snprintf(pb, sizeof(pb), "snapshot scan progress visited=%zu stored=%zu",
                    visited, tmp.size());
                exp_log(pb);
            }
        }
        for (auto& p : tmp)
        {
            for (uintptr_t k : p.second.kids)
            {
                auto it = tmp.find(k);
                if (it != tmp.end() && !it->second.parent)
                    it->second.parent = p.first;
            }
        }
        s_snapCount.store(tmp.size());
        bool keep = (dm == s_snapDm);
        if (keep)
        {
            auto pub = std::make_shared<const SnapMap>(std::move(tmp));
            std::lock_guard<std::mutex> lk(s_snapPubMtx);
            s_snapAtomic.store(pub);
            s_snapReady.store(true);
        }
        s_snapRunning.store(false);
        if (keep)
        {
            auto ms = std::chrono::duration_cast<std::chrono::milliseconds>(
                std::chrono::steady_clock::now() - t0).count();
            char b[160];
            if (capped)
                std::snprintf(b, sizeof(b), "snapshot: %zu inst partial (%lldms cap)",
                    s_snapCount.load(), (long long)ms);
            else
                std::snprintf(b, sizeof(b), "snapshot: %zu inst (%lldms)",
                    s_snapCount.load(), (long long)ms);
            exp_log(b);
            set_status(b);
            if (s_snapCount.load() == 0)
                exp_log("snapshot EMPTY: root unreadable, children read failing?");
        }
        else
        {
            char b[128];
            std::snprintf(b, sizeof(b), "snapshot discarded: dm changed mid-scan (was 0x%llX)",
                (unsigned long long)dm);
            exp_log(b);
        }
    }).detach();
}
void ensure_snapshot(uintptr_t dm)
{
    if (!dm)
        return;
    if (s_snapRunning.load())
    {
        auto now = std::chrono::steady_clock::now();
        if (now - s_dbgLastWaitLog > std::chrono::seconds(5))
        {
            s_dbgLastWaitLog = now;
            long long secs = 0;
            if (s_dbgScanStart.time_since_epoch().count() != 0)
                secs = std::chrono::duration_cast<std::chrono::seconds>(now - s_dbgScanStart).count();
            char b[160];
            std::snprintf(b, sizeof(b), "snapshot: scan still running after %llds (scanned=%zu) dm=0x%llX",
                secs, s_snapCount.load(), (unsigned long long)dm);
            exp_log(b);
            if (secs > 30)
                exp_log("snapshot STUCK: worker deadlocked or killed, reopen panel to retry");
        }
        return;
    }
    if (s_snapReady.load() && dm == s_snapDm)
        return;
    if (dm != s_snapDm)
    {
        s_snapDm = 0;
        s_snapReady.store(false);
    }
    start_snapshot(dm);
}
struct CachedNode
{
    std::string name;
    std::string cls;
    std::vector<uintptr_t> kids;
    bool hasKids = false;
    std::chrono::steady_clock::time_point ts{};
};
std::unordered_map<uintptr_t, CachedNode> s_cache;
std::mutex s_cacheMtx;
CachedNode get_cached(uintptr_t addr)
{
    auto now = std::chrono::steady_clock::now();
    {
        std::lock_guard<std::mutex> lk(s_cacheMtx);
        auto it = s_cache.find(addr);
        if (it != s_cache.end() &&
            std::chrono::duration_cast<std::chrono::milliseconds>(now - it->second.ts).count() < 1500)
        {
            s_dbgCacheHit.fetch_add(1);
            return it->second;
        }
    }
    s_dbgCacheMiss.fetch_add(1);
    CachedNode ec;
    node inst{ addr };
    ec.name = inst.name();
    if (ec.name.empty())
        ec.name = "Unnamed";
    ec.cls = inst.class_name();
    auto cl = inst.children();
    ec.kids.reserve(cl.size() > kMaxKidsCached ? kMaxKidsCached : cl.size());
    for (size_t i = 0; i < cl.size() && i < (size_t)kMaxKidsCached; ++i)
        if (cl[i].addr)
            ec.kids.push_back(cl[i].addr);
    ec.hasKids = !ec.kids.empty();
    ec.ts = now;
    {
        std::lock_guard<std::mutex> lk(s_cacheMtx);
        s_cache[addr] = ec;
        if (s_cache.size() > 60000)
            s_cache.clear();
    }
    return ec;
}
std::string instance_path(uintptr_t addr)
{
    if (!addr)
        return "";
    std::vector<std::string> parts;
    uintptr_t cur = addr;
    for (int i = 0; i < 32 && cur; ++i)
    {
        node n{ cur };
        std::string nm = n.name();
        if (nm.empty())
            nm = "Unnamed";
        parts.push_back(nm);
        node p = n.parent();
        if (!p.addr || p.addr == cur)
            break;
        if (p.name() == "Game")
            break;
        cur = p.addr;
    }
    std::string out;
    for (auto it = parts.rbegin(); it != parts.rend(); ++it)
    {
        if (!out.empty())
            out += ".";
        out += *it;
    }
    return out;
}
bool contains_ci(const std::string& hay, const std::string& needleLower)
{
    if (needleLower.empty())
        return true;
    if (hay.size() < needleLower.size())
        return false;
    const size_t n = needleLower.size(), h = hay.size();
    for (size_t i = 0; i <= h - n; ++i)
    {
        bool ok = true;
        for (size_t j = 0; j < n; ++j)
        {
            char c = hay[i + j];
            if (c >= 'A' && c <= 'Z')
                c += 32;
            if (c != needleLower[j]) { ok = false; break; }
        }
        if (ok)
            return true;
    }
    return false;
}
bool match_filter(const std::string& cls, int filter)
{
    switch (filter)
    {
    case 1: return cls.find("Script") != std::string::npos;
    case 2: return cls.find("Part") != std::string::npos || cls == "MeshPart";
    case 3: return cls == "Folder";
    case 4: return cls == "RemoteEvent" || cls == "RemoteFunction" ||
                   cls == "BindableEvent" || cls == "BindableFunction";
    default: return true;
    }
}
struct SearchResult
{
    uintptr_t addr = 0;
    std::string name;
    std::string cls;
    std::string path;
    std::string top;
    std::string sub;
};
struct FileNode
{
    std::string name;
    std::string cls;
    uintptr_t parent = 0;
    std::vector<uintptr_t> kids;
};
std::unordered_map<uintptr_t, FileNode> s_fileCache;
std::mutex s_fileMtx;
uintptr_t s_fileRoot = 0;
std::string s_fileName;
size_t s_fileCount = 0;
std::atomic<bool> s_fileLoading{ false };
bool s_useFile = false;
struct NodeView
{
    std::string name;
    std::string cls;
    std::vector<uintptr_t> kids;
    bool hasKids = false;
    bool ok = false;
};
bool view_node(uintptr_t addr, NodeView& out)
{
    out = NodeView{};
    if (!addr)
        return false;
    if (s_useFile && s_fileRoot)
    {
        std::lock_guard<std::mutex> lk(s_fileMtx);
        auto it = s_fileCache.find(addr);
        if (it == s_fileCache.end())
            return false;
        out.name = it->second.name;
        out.cls = it->second.cls;
        out.kids = it->second.kids;
        out.hasKids = !out.kids.empty();
        out.ok = true;
        return true;
    }
    auto snap = s_snapAtomic.load();
    if (snap && s_snapReady.load())
    {
        auto it = snap->find(addr);
        if (it != snap->end())
        {
            out.name = it->second.name;
            out.cls = it->second.cls;
            out.kids = it->second.kids;
            out.hasKids = !out.kids.empty();
            out.ok = true;
            s_dbgViewHit.fetch_add(1);
            return true;
        }
        s_dbgViewMiss.fetch_add(1);
    }
    else
    {
        s_dbgLiveFallback.fetch_add(1);
    }
    CachedNode ec = get_cached(addr);
    out.name = ec.name;
    out.cls = ec.cls;
    out.kids = ec.kids;
    out.hasKids = ec.hasKids;
    out.ok = true;
    return true;
}
std::string view_parent_name(uintptr_t addr)
{
    if (s_useFile && s_fileRoot)
    {
        std::lock_guard<std::mutex> lk(s_fileMtx);
        auto it = s_fileCache.find(addr);
        if (it == s_fileCache.end() || !it->second.parent)
            return "None";
        auto p = s_fileCache.find(it->second.parent);
        if (p == s_fileCache.end() || p->second.name.empty())
            return "None";
        return p->second.name;
    }
    auto snap = s_snapAtomic.load();
    if (snap && s_snapReady.load())
    {
        auto it = snap->find(addr);
        if (it != snap->end() && it->second.parent)
        {
            auto p = snap->find(it->second.parent);
            if (p != snap->end() && !p->second.name.empty())
                return p->second.name;
        }
        else if (it != snap->end())
            return "None";
    }
    std::string pn = node{ addr }.parent().name();
    return pn.empty() ? "None" : pn;
}
std::string view_path(uintptr_t addr)
{
    if (s_useFile && s_fileRoot)
    {
        std::vector<std::string> parts;
        uintptr_t cur = addr;
        std::lock_guard<std::mutex> lk(s_fileMtx);
        for (int i = 0; i < 32 && cur; ++i)
        {
            auto it = s_fileCache.find(cur);
            if (it == s_fileCache.end())
                break;
            parts.push_back(it->second.name.empty() ? "Unnamed" : it->second.name);
            cur = it->second.parent;
        }
        std::string out;
        for (auto it = parts.rbegin(); it != parts.rend(); ++it)
        {
            if (!out.empty())
                out += ".";
            out += *it;
        }
        return out;
    }
    auto snap = s_snapAtomic.load();
    if (snap && s_snapReady.load())
    {
        std::vector<std::string> parts;
        uintptr_t cur = addr;
        for (int i = 0; i < 32 && cur; ++i)
        {
            auto it = snap->find(cur);
            if (it == snap->end())
                break;
            parts.push_back(it->second.name.empty() ? "Unnamed" : it->second.name);
            cur = it->second.parent;
        }
        if (!parts.empty())
        {
            std::string out;
            for (auto it = parts.rbegin(); it != parts.rend(); ++it)
            {
                if (!out.empty())
                    out += ".";
                out += *it;
            }
            return out;
        }
    }
    return instance_path(addr);
}
std::vector<SearchResult> s_results;
std::mutex s_resultsMtx;
std::atomic<int> s_resultsVer{ 0 };
std::string s_lastQuery;
int s_lastFilter = -1;
std::string s_prevQLower;
int s_prevFilter = -1;
uintptr_t s_prevRoot = 0;
std::shared_ptr<const SnapMap> s_prevSnap;
std::vector<uintptr_t> s_prevAddrs;
std::atomic<bool> s_searchRunning{ false };
ULONGLONG s_lastTrigger = 0;
std::string s_pendingQuery;
int s_pendingFilter = 0;
std::mutex s_pendingMtx;
bool s_hasPending = false;
void run_search_scan(const std::string& query, int filter)
{
    auto t0 = std::chrono::steady_clock::now();
    {
        char b[128];
        std::snprintf(b, sizeof(b), "search started '%s' filter=%d",
            query.c_str(), filter);
        exp_log(b);
    }
    std::string q = query;
    for (char& c : q)
        c = (char)tolower((unsigned char)c);
    std::vector<SearchResult> out;
    out.reserve(300);
    uintptr_t root = explorer_datamodel();
    if (!root)
    {
        std::lock_guard<std::mutex> lk(s_resultsMtx);
        s_results.clear();
        s_prevAddrs.clear();
        s_prevQLower.clear();
        s_prevSnap.reset();
        s_resultsVer.fetch_add(1);
        exp_log("search skipped: no datamodel");
        return;
    }
    auto snap = s_snapAtomic.load();
    bool haveSnap = (snap && !snap->empty() && s_snapReady.load());
    bool incremental = haveSnap && !s_prevQLower.empty() && filter == s_prevFilter && root == s_prevRoot &&
        s_prevSnap == snap && !s_prevAddrs.empty() && q.rfind(s_prevQLower, 0) == 0;
    if (incremental)
    {
        for (uintptr_t addr : s_prevAddrs)
        {
            if (out.size() >= 2000)
                break;
            auto it = snap->find(addr);
            if (it == snap->end())
                continue;
            const std::string& nm = it->second.name;
            const std::string& cl = it->second.cls;
            bool m = true;
            if (!q.empty())
                m = contains_ci(nm, q) || contains_ci(cl, q);
            if (m && filter != 0)
                m = match_filter(cl, filter);
            if (!m)
                continue;
            SearchResult r;
            r.addr = addr;
            r.name = nm;
            r.cls = cl;
            out.push_back(std::move(r));
        }
    }
    else if (haveSnap)
    {
        for (auto& kv : *snap)
        {
            if (out.size() >= 2000)
                break;
            if (kv.first == root)
                continue;
            const std::string& nm = kv.second.name;
            const std::string& cl = kv.second.cls;
            bool m = true;
            if (!q.empty())
                m = contains_ci(nm, q) || contains_ci(cl, q);
            if (m && filter != 0)
                m = match_filter(cl, filter);
            if (!m)
                continue;
            SearchResult r;
            r.addr = kv.first;
            r.name = nm;
            r.cls = cl;
            out.push_back(std::move(r));
        }
        s_prevQLower = q;
        s_prevFilter = filter;
        s_prevRoot = root;
        s_prevSnap = snap;
        s_prevAddrs.clear();
        s_prevAddrs.reserve(out.size());
        for (auto& r : out)
            s_prevAddrs.push_back(r.addr);
    }
    else
    {
        std::vector<uintptr_t> stack;
        stack.push_back(root);
        size_t visited = 0;
        while (!stack.empty() && out.size() < 2000 && visited < 25000)
        {
            uintptr_t addr = stack.back();
            stack.pop_back();
            ++visited;
            if ((visited & 1023) == 0)
            {
                if (std::chrono::steady_clock::now() - t0 > std::chrono::milliseconds(600))
                    break;
            }
            NodeView ev;
            if (!view_node(addr, ev))
                continue;
            if (addr != root)
            {
                bool m = true;
                if (!q.empty())
                    m = contains_ci(ev.name, q) || contains_ci(ev.cls, q);
                if (m && filter != 0)
                    m = match_filter(ev.cls, filter);
                if (m)
                {
                    SearchResult r;
                    r.addr = addr;
                    r.name = ev.name;
                    r.cls = ev.cls;
                    out.push_back(std::move(r));
                }
            }
            for (auto it = ev.kids.rbegin(); it != ev.kids.rend(); ++it)
                stack.push_back(*it);
        }
        s_prevQLower = q;
        s_prevFilter = filter;
        s_prevRoot = root;
        s_prevSnap.reset();
        s_prevAddrs.clear();
        s_prevAddrs.reserve(out.size());
        for (auto& r : out)
            s_prevAddrs.push_back(r.addr);
    }
    size_t pathed = out.size() > 400 ? 400 : out.size();
    for (size_t i = 0; i < pathed; ++i)
        out[i].path = view_path(out[i].addr);
    {
        std::lock_guard<std::mutex> lk(s_resultsMtx);
        s_results = std::move(out);
        s_resultsVer.fetch_add(1);
        char b[128];
        auto ms = std::chrono::duration_cast<std::chrono::milliseconds>(
            std::chrono::steady_clock::now() - t0).count();
        std::snprintf(b, sizeof(b), "search done: %zu results (%lld ms)",
            s_results.size(), (long long)ms);
        exp_log(b);
    }
}
void trigger_search(const std::string& query, int filter)
{
    {
        std::lock_guard<std::mutex> lk(s_pendingMtx);
        s_pendingQuery = query;
        s_pendingFilter = filter;
        s_hasPending = true;
    }
    if (s_searchRunning.exchange(true))
        return;
    s_lastQuery = query;
    s_lastFilter = filter;
    std::thread([]() {
        for (;;)
        {
            std::string query;
            int filter = 0;
            {
                std::lock_guard<std::mutex> lk(s_pendingMtx);
                if (!s_hasPending)
                    break;
                query = s_pendingQuery;
                filter = s_pendingFilter;
                s_hasPending = false;
            }
            run_search_scan(query, filter);
        }
        s_searchRunning = false;
    }).detach();
}
std::atomic<bool> s_dumping{ false };
void load_dump_file(const std::string& path)
{
    if (s_fileLoading.exchange(true))
        return;
    set_status("parsing dump...");
    std::thread([path]() {
        exp_log(("parsing " + path).c_str());
        std::unordered_map<uintptr_t, FileNode> tmp;
        tmp.reserve(100000);
        uintptr_t root = 0;
        size_t count = 0;
        FILE* f = nullptr;
        fopen_s(&f, path.c_str(), "r");
        if (f)
        {
            char line[512];
            std::vector<std::pair<uintptr_t, int>> stack;
            while (fgets(line, sizeof(line), f))
            {
                if (tmp.size() >= 300000)
                    break;
                const char* p = line;
                int sp = 0;
                while (*p == ' ') { ++sp; ++p; }
                if (*p != '-')
                    continue;
                int depth = sp / 2;
                ++p;
                while (*p == ' ') ++p;
                if (*p != '[')
                    continue;
                const char* cc = strchr(p + 1, ']');
                if (!cc)
                    continue;
                const char* ar = strstr(cc, "(0x");
                if (!ar)
                    continue;
                unsigned long long av = strtoull(ar + 3, nullptr, 16);
                if (!av)
                    continue;
                uintptr_t addr = (uintptr_t)av;
                std::string cls(p + 1, (size_t)(cc - p - 1));
                const char* n0 = cc + 1;
                while (*n0 == ' ') ++n0;
                std::string nm(n0, (size_t)(ar - n0));
                while (!nm.empty() && (nm.back() == ' ' || nm.back() == '\t' || nm.back() == '\r' || nm.back() == '\n'))
                    nm.pop_back();
                if (nm.size() > 120)
                    nm.resize(120);
                if (cls.size() > 64)
                    cls.resize(64);
                if (nm.empty())
                    nm = "Unnamed";
                while (!stack.empty() && stack.back().second >= depth)
                    stack.pop_back();
                uintptr_t par = stack.empty() ? 0 : stack.back().first;
                if (!root)
                    root = addr;
                FileNode fn;
                fn.name = nm;
                fn.cls = cls;
                fn.parent = par;
                tmp[addr] = std::move(fn);
                if (par)
                    tmp[par].kids.push_back(addr);
                stack.push_back({ addr, depth });
                ++count;
            }
            fclose(f);
        }
        std::string base = path;
        auto sl = base.find_last_of("\\/");
        if (sl != std::string::npos)
            base = base.substr(sl + 1);
        {
            std::lock_guard<std::mutex> lk(s_fileMtx);
            s_fileCache.swap(tmp);
            s_fileRoot = root;
            s_fileName = base;
            s_fileCount = count;
        }
        s_fileLoading.store(false);
        char b[160];
        std::snprintf(b, sizeof(b), "dump ready: %zu instances (%s)", count, base.c_str());
        exp_log(b);
        set_status(b);
    }).detach();
}
bool pick_dump_file(std::string& out)
{
    wchar_t buf[MAX_PATH]{};
    OPENFILENAMEW ofn{};
    ofn.lStructSize = sizeof(ofn);
    ofn.lpstrFile = buf;
    ofn.nMaxFile = MAX_PATH;
    ofn.lpstrFilter = L"Dump files (*.txt)\0*.txt\0All files (*.*)\0*.*\0";
    ofn.Flags = OFN_FILEMUSTEXIST | OFN_PATHMUSTEXIST;
    if (!GetOpenFileNameW(&ofn))
        return false;
    char nb[MAX_PATH * 2]{};
    WideCharToMultiByte(CP_UTF8, 0, buf, -1, nb, (int)sizeof(nb), nullptr, nullptr);
    out = nb;
    return true;
}
std::string dump_dir()
{
    char* up = nullptr;
    size_t len = 0;
    _dupenv_s(&up, &len, "USERPROFILE");
    std::string base = up ? std::string(up) : std::string("C:\\Users\\Public");
    if (up)
        free(up);
    return base + "\\Desktop\\thenwefuckin dumps\\";
}
void dump_all()
{
    if (s_dumping.exchange(true))
        return;
    set_status("dumping...");
    std::thread([]() {
        exp_log("dumping instances...");
        std::string dir = dump_dir();
        std::error_code ec;
        std::filesystem::create_directories(dir, ec);
        std::time_t t = std::time(nullptr);
        std::tm tm{};
        localtime_s(&tm, &t);
        char stamp[32];
        std::snprintf(stamp, sizeof(stamp), "dump_%04d%02d%02d_%02d%02d%02d.txt",
            tm.tm_year + 1900, tm.tm_mon + 1, tm.tm_mday, tm.tm_hour, tm.tm_min, tm.tm_sec);
        std::string path = dir + stamp;
        FILE* f = nullptr;
        fopen_s(&f, path.c_str(), "w");
        if (!f)
        {
            s_dumping.store(false);
            set_status("dump failed");
            return;
        }
        uintptr_t root = explorer_datamodel();
        node rn{ root };
        std::string rname = root ? rn.name() : "?";
        std::string rcls = root ? rn.class_name() : "?";
        std::fprintf(f, "=== INSTANCE DUMP ===\nRoot Address: 0x%llX\nRoot Name: %s\nRoot Class: %s\n\n",
            (unsigned long long)root, rname.c_str(), rcls.c_str());
        struct Item { uintptr_t addr; int depth; };
        std::vector<Item> stack;
        if (root)
            stack.push_back({ root, 0 });
        size_t count = 0;
        const size_t kCap = 300000;
        char line[512];
        while (!stack.empty() && count < kCap)
        {
            Item cur = stack.back();
            stack.pop_back();
            ++count;
            node inst{ cur.addr };
            std::string nm = inst.name();
            std::string cl = inst.class_name();
            if (nm.size() > 120)
                nm.resize(120);
            if (cl.size() > 64)
                cl.resize(64);
            std::string pad((size_t)(cur.depth > 12 ? 12 : cur.depth) * 2, ' ');
            std::snprintf(line, sizeof(line), "%s- [%s] %s (0x%llX)\n", pad.c_str(),
                cl.c_str(), nm.c_str(), (unsigned long long)cur.addr);
            std::fputs(line, f);
            auto kids = inst.children();
            for (auto it = kids.rbegin(); it != kids.rend(); ++it)
                if (it->addr && count + stack.size() < kCap)
                    stack.push_back({ it->addr, cur.depth + 1 });
        }
        std::fprintf(f, "\nTotal: %zu instances\n", count);
        std::fclose(f);
        char b[256];
        std::snprintf(b, sizeof(b), "dumped %zu -> %s", count, path.c_str());
        exp_log(b);
        char sb[64];
        std::snprintf(sb, sizeof(sb), "dumped %zu instances", count);
        set_status(sb);
        s_dumping.store(false);
    }).detach();
}
int s_rendered = 0;
bool s_needOpenLog = true;
uintptr_t s_lastRootDbg = 0;
uintptr_t s_indepDm = 0;
std::chrono::steady_clock::time_point s_indepTs{};
uintptr_t s_lastLiveDm = 0;
std::chrono::steady_clock::time_point s_lastPoll{};
std::unordered_map<uintptr_t, std::string> s_knownPlayers;
uintptr_t explorer_datamodel()
{
    if (s_useFile && s_fileRoot)
        return s_fileRoot;
    auto now = std::chrono::steady_clock::now();
    if (s_indepDm && now - s_indepTs < std::chrono::milliseconds(500))
        return s_indepDm;
    s_indepTs = now;
    s_indepDm = 0;
    if (g_ctx.ready && g_ctx.datamodel.addr)
        s_indepDm = g_ctx.datamodel.addr;
    else if (g_proc && g_proc->connected())
    {
        std::uintptr_t base = (std::uintptr_t)g_proc->base();
        if (base)
        {
            std::uint64_t fake = g_proc->read<std::uint64_t>(base + Offsets::FakeDataModel::Pointer);
            if (fake)
                s_indepDm = g_proc->read<std::uintptr_t>(fake + Offsets::FakeDataModel::RealDataModel);
        }
    }
    return s_indepDm;
}
void poll_game_events(uintptr_t dm)
{
    auto now = std::chrono::steady_clock::now();
    if (s_useFile && s_fileRoot)
        return;
    if (dm && dm != s_lastLiveDm)
    {
        uintptr_t old = s_lastLiveDm;
        s_lastLiveDm = dm;
        if (old != 0)
        {
            exp_log("new game detected (datamodel changed)");
            set_status("new game detected");
        }
        {
            std::lock_guard<std::mutex> lk(s_cacheMtx);
            s_cache.clear();
        }
        s_snapDm = 0;
        s_snapReady.store(false);
        s_knownPlayers.clear();
        s_selected = 0;
        s_lastQuery.clear();
        s_lastFilter = -1;
        s_prevQLower.clear();
        s_prevRoot = 0;
        s_prevAddrs.clear();
        {
            std::lock_guard<std::mutex> lk(s_resultsMtx);
            s_results.clear();
            s_resultsVer.fetch_add(1);
        }
    }
    if (!dm)
        return;
    static std::chrono::steady_clock::time_point s_lastPlayersPoll{};
    if (now - s_lastPlayersPoll < std::chrono::seconds(1))
        return;
    s_lastPlayersPoll = now;
    s_lastPoll = now;
    node players = node{ dm }.find_child_of_class("Players");
    if (!players.addr)
        players = node{ dm }.find_child("Players");
    if (!players.addr)
        players = node{ dm }.find_child("PlayerService");
    if (!players.addr)
        return;
    std::unordered_map<uintptr_t, std::string> cur;
    for (auto& k : players.children())
    {
        if (!k.addr)
            continue;
        std::string nm = k.name();
        if (nm.empty())
            nm = "Unnamed";
        cur[k.addr] = nm;
    }
    bool first = s_knownPlayers.empty() && !cur.empty();
    if (!first)
    {
        for (auto& p : cur)
        {
            if (s_knownPlayers.find(p.first) == s_knownPlayers.end())
            {
                char b[160];
                std::snprintf(b, sizeof(b), "player joined: %s", p.second.c_str());
                exp_log(b);
            }
        }
        for (auto& p : s_knownPlayers)
        {
            if (cur.find(p.first) == cur.end())
            {
                char b[160];
                std::snprintf(b, sizeof(b), "player left: %s", p.second.c_str());
                exp_log(b);
            }
        }
    }
    s_knownPlayers.swap(cur);
}
struct IconTex
{
    ID3D11ShaderResourceView* tex = nullptr;
    int w = 0, h = 0;
};
std::unordered_map<std::string, IconTex> g_iconCache;
std::mutex g_iconMutex;
bool g_texturesLoaded = false;
bool load_tex_from_mem(const unsigned char* data, unsigned int len, const std::string& name)
{
    ID3D11Device* dev = ::Overlay::GetDeviceStatic();
    if (!dev || !data || !len)
        return false;
    int w = 0, h = 0, ch = 0;
    unsigned char* px = stbi_load_from_memory(data, (int)len, &w, &h, &ch, 4);
    if (!px || w <= 0 || h <= 0)
    {
        if (px)
            stbi_image_free(px);
        return false;
    }
    D3D11_TEXTURE2D_DESC desc{};
    desc.Width = (UINT)w;
    desc.Height = (UINT)h;
    desc.MipLevels = 1;
    desc.ArraySize = 1;
    desc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
    desc.SampleDesc.Count = 1;
    desc.Usage = D3D11_USAGE_DEFAULT;
    desc.BindFlags = D3D11_BIND_SHADER_RESOURCE;
    D3D11_SUBRESOURCE_DATA sub{};
    sub.pSysMem = px;
    sub.SysMemPitch = (UINT)(w * 4);
    ID3D11Texture2D* t = nullptr;
    HRESULT hr = dev->CreateTexture2D(&desc, &sub, &t);
    if (FAILED(hr) || !t)
    {
        stbi_image_free(px);
        return false;
    }
    ID3D11ShaderResourceView* srv = nullptr;
    D3D11_SHADER_RESOURCE_VIEW_DESC sd{};
    sd.Format = desc.Format;
    sd.ViewDimension = D3D11_SRV_DIMENSION_TEXTURE2D;
    sd.Texture2D.MipLevels = 1;
    hr = dev->CreateShaderResourceView(t, &sd, &srv);
    t->Release();
    stbi_image_free(px);
    if (FAILED(hr) || !srv)
        return false;
    std::lock_guard<std::mutex> lk(g_iconMutex);
    g_iconCache[name] = IconTex{ srv, w, h };
    return true;
}
#define LOAD_ICON(name) load_tex_from_mem(name##_png, name##_png_len, #name)
void load_all_icons()
{
    if (g_texturesLoaded)
        return;
    if (!::Overlay::GetDeviceStatic())
        return;
LOAD_ICON(Accessory);
LOAD_ICON(Accoutrement);
LOAD_ICON(Actor);
LOAD_ICON(AdGui);
LOAD_ICON(AdPortal);
LOAD_ICON(AdService);
LOAD_ICON(AdvancedDragger);
LOAD_ICON(AirController);
LOAD_ICON(AlignOrientation);
LOAD_ICON(AlignPosition);
LOAD_ICON(AnalysticsService);
LOAD_ICON(AnalysticsSettings);
LOAD_ICON(AnalyticsService);
LOAD_ICON(AngularVelocity);
LOAD_ICON(Animation);
LOAD_ICON(AnimationClip);
LOAD_ICON(AnimationClipProvider);
LOAD_ICON(AnimationController);
LOAD_ICON(AnimationFromVideoCreatorService);
LOAD_ICON(AnimationFromVideoCreatorStudioService);
LOAD_ICON(AnimationRigData);
LOAD_ICON(AnimationStreamTrack);
LOAD_ICON(AnimationTrack);
LOAD_ICON(Animator);
LOAD_ICON(AppStorageService);
LOAD_ICON(AppUpdateService);
LOAD_ICON(ArcHandles);
LOAD_ICON(AssetCounterService);
LOAD_ICON(AssetDeliveryProxy);
LOAD_ICON(AssetImportService);
LOAD_ICON(AssetImportSession);
LOAD_ICON(AssetManagerService);
LOAD_ICON(AssetService);
LOAD_ICON(AssetSoundEffect);
LOAD_ICON(Atmosphere);
LOAD_ICON(Attachment);
LOAD_ICON(AvatarEditorService);
LOAD_ICON(AvatarImportService);
LOAD_ICON(Backpack);
LOAD_ICON(BackpackItem);
LOAD_ICON(BadgeService);
LOAD_ICON(BallSocketConstraint);
LOAD_ICON(BasePart);
LOAD_ICON(BasePlayerGui);
LOAD_ICON(BaseScript);
LOAD_ICON(BaseWrap);
LOAD_ICON(Beam);
LOAD_ICON(BevelMesh);
LOAD_ICON(BillboardGui);
LOAD_ICON(BinaryStringValue);
LOAD_ICON(BindableEvent);
LOAD_ICON(BindableFunction);
LOAD_ICON(BlockMesh);
LOAD_ICON(BloomEffect);
LOAD_ICON(BlurEffect);
LOAD_ICON(BodyAngularVelocity);
LOAD_ICON(BodyColor);
LOAD_ICON(BodyColors);
LOAD_ICON(BodyForce);
LOAD_ICON(BodyGyro);
LOAD_ICON(BodyMover);
LOAD_ICON(BodyPosition);
LOAD_ICON(BodyThrust);
LOAD_ICON(BodyVelocity);
LOAD_ICON(Bone);
LOAD_ICON(BoolValue);
LOAD_ICON(BoxHandleAdornment);
LOAD_ICON(Breakpoint);
LOAD_ICON(BreakpointManager);
LOAD_ICON(BrickColor);
LOAD_ICON(BrickColorValue);
LOAD_ICON(BrowserService);
LOAD_ICON(BubbleChatConfiguration);
LOAD_ICON(BulkImportService);
LOAD_ICON(BuoyancySensor);
LOAD_ICON(CacheableContentProvider);
LOAD_ICON(CalloutService);
LOAD_ICON(Camera);
LOAD_ICON(CanvasGroup);
LOAD_ICON(CatalogPages);
LOAD_ICON(CFrameValue);
LOAD_ICON(ChangeHistoryService);
LOAD_ICON(ChannelSelectorSoundEffect);
LOAD_ICON(CharacterAppearance);
LOAD_ICON(CharacterMesh);
LOAD_ICON(Chat);
LOAD_ICON(ChatInputBarConfiguration);
LOAD_ICON(ChatWindowConfiguration);
LOAD_ICON(ChorusSoundEffect);
LOAD_ICON(ClassImages);
LOAD_ICON(ClickDetector);
LOAD_ICON(ClientReplicator);
LOAD_ICON(ClimbController);
LOAD_ICON(Clothing);
LOAD_ICON(Clouds);
LOAD_ICON(ClusterPacketCache);
LOAD_ICON(CollectionService);
LOAD_ICON(Color3Value);
LOAD_ICON(ColorCorrectionEffect);
LOAD_ICON(CommandInstance);
LOAD_ICON(CommandService);
LOAD_ICON(CompressorSoundEffect);
LOAD_ICON(ConeHandleAdornment);
LOAD_ICON(Configuration);
LOAD_ICON(ConfigureServerService);
LOAD_ICON(Constraint);
LOAD_ICON(ContentProvider);
LOAD_ICON(ContextActionService);
LOAD_ICON(Controller);
LOAD_ICON(ControllerBase);
LOAD_ICON(ControllerManager);
LOAD_ICON(ControllerService);
LOAD_ICON(CookiesService);
LOAD_ICON(CoreGui);
LOAD_ICON(CorePackages);
LOAD_ICON(CoreScript);
LOAD_ICON(CoreScriptSyncService);
LOAD_ICON(CornerWedgePart);
LOAD_ICON(CrossDMScriptChangeListener);
LOAD_ICON(CSGDictionaryService);
LOAD_ICON(CurveAnimation);
LOAD_ICON(CustomEvent);
LOAD_ICON(CustomEventReceiver);
LOAD_ICON(CustomSoundEffect);
LOAD_ICON(CylinderHandleAdornment);
LOAD_ICON(CylinderMesh);
LOAD_ICON(CylindricalConstraint);
LOAD_ICON(DataModel);
LOAD_ICON(DataModelMesh);
LOAD_ICON(DataModelPatchService);
LOAD_ICON(DataModelSession);
LOAD_ICON(DataStore);
LOAD_ICON(DataStoreIncrementOptions);
LOAD_ICON(DataStoreInfo);
LOAD_ICON(DataStoreKey);
LOAD_ICON(DataStoreKeyInfo);
LOAD_ICON(DataStoreKeyPages);
LOAD_ICON(DataStoreListingPages);
LOAD_ICON(DataStoreObjectVersionInfo);
LOAD_ICON(DataStoreOptions);
LOAD_ICON(DataStorePages);
LOAD_ICON(DataStoreService);
LOAD_ICON(DataStoreSetOptions);
LOAD_ICON(DataStoreVersionPages);
LOAD_ICON(Debris);
LOAD_ICON(DebuggablePluginWatcher);
LOAD_ICON(DebuggerBreakpoint);
LOAD_ICON(DebuggerConnection);
LOAD_ICON(DebuggerConnectionManager);
LOAD_ICON(DebuggerLuaResponse);
LOAD_ICON(DebuggerManager);
LOAD_ICON(DebuggerUIService);
LOAD_ICON(DebuggerVariable);
LOAD_ICON(DebugSettings);
LOAD_ICON(Decal);
LOAD_ICON(DepthOfFieldEffect);
LOAD_ICON(DeviceIdService);
LOAD_ICON(Dialog);
LOAD_ICON(DialogChoice);
LOAD_ICON(DistortionSoundEffect);
LOAD_ICON(DockWidgetPluginGui);
LOAD_ICON(DoubleConstrainedValue);
LOAD_ICON(DraftsService);
LOAD_ICON(DragDetector);
LOAD_ICON(Dragger);
LOAD_ICON(DraggerService);
LOAD_ICON(DynamicRotate);
LOAD_ICON(EchoSoundEffect);
LOAD_ICON(EmotesPages);
LOAD_ICON(EqualizerSoundEffect);
LOAD_ICON(EulerRotationCurve);
LOAD_ICON(EventIngestService);
LOAD_ICON(Explosion);
LOAD_ICON(FaceAnimatorService);
LOAD_ICON(FaceControls);
LOAD_ICON(FaceInstance);
LOAD_ICON(FacialAnimationRecordingService);
LOAD_ICON(FacialAnimationStreamingService);
LOAD_ICON(Feature);
LOAD_ICON(File);
LOAD_ICON(FileMesh);
LOAD_ICON(FilteredSelection);
LOAD_ICON(Fire);
LOAD_ICON(Flag);
LOAD_ICON(FlagStand);
LOAD_ICON(FlagStandService);
LOAD_ICON(FlangeSoundEffect);
LOAD_ICON(FloatCurve);
LOAD_ICON(FloorWire);
LOAD_ICON(FlyweightService);
LOAD_ICON(Folder);
LOAD_ICON(ForceField);
LOAD_ICON(FormFactorPart);
LOAD_ICON(Frame);
LOAD_ICON(FriendPages);
LOAD_ICON(FriendService);
LOAD_ICON(FunctionalTest);
LOAD_ICON(GamepadService);
LOAD_ICON(GamePassService);
LOAD_ICON(GenericSettings);
LOAD_ICON(Geometry);
LOAD_ICON(GetTextBoundsParams);
LOAD_ICON(GlobalDataStore);
LOAD_ICON(GlobalSettings);
LOAD_ICON(Glue);
LOAD_ICON(GoogleAnalyticsConfiguration);
LOAD_ICON(GroundController);
LOAD_ICON(GroupService);
LOAD_ICON(GuiBase);
LOAD_ICON(GuiBase2d);
LOAD_ICON(GuiBase3d);
LOAD_ICON(GuiButton);
LOAD_ICON(GuidRegistryService);
LOAD_ICON(GuiLabel);
LOAD_ICON(GuiMain);
LOAD_ICON(GuiObject);
LOAD_ICON(GuiService);
LOAD_ICON(HandleAdornment);
LOAD_ICON(Handles);
LOAD_ICON(HandlesBase);
LOAD_ICON(HapticService);
LOAD_ICON(Hat);
LOAD_ICON(HeightmapImporterService);
LOAD_ICON(HeightmapImportService);
LOAD_ICON(HiddenSurfaceRemovalAsset);
LOAD_ICON(Highlight);
LOAD_ICON(HingeConstraint);
LOAD_ICON(Hint);
LOAD_ICON(Hole);
LOAD_ICON(Hopper);
LOAD_ICON(HopperBin);
LOAD_ICON(HSRDataContentProvider);
LOAD_ICON(HttpRbxApiService);
LOAD_ICON(HttpRequest);
LOAD_ICON(HttpService);
LOAD_ICON(Humanoid);
LOAD_ICON(HumanoidController);
LOAD_ICON(HumanoidDescription);
LOAD_ICON(IKControl);
LOAD_ICON(ILegacyStudioBridge);
LOAD_ICON(ImageButton);
LOAD_ICON(ImageHandleAdornment);
LOAD_ICON(ImageLabel);
LOAD_ICON(ImporterAnimationSettings);
LOAD_ICON(ImporterBaseSettings);
LOAD_ICON(ImporterFacsSettings);
LOAD_ICON(ImporterGroupSettings);
LOAD_ICON(ImporterJointSettings);
LOAD_ICON(ImporterMaterialSettings);
LOAD_ICON(ImporterMeshSettings);
LOAD_ICON(ImporterRootSettings);
LOAD_ICON(IncrementalPatchBuilder);
LOAD_ICON(InputObject);
LOAD_ICON(InsertService);
LOAD_ICON(Instance);
LOAD_ICON(InstanceAdornment);
LOAD_ICON(IntConstrainedValue);
LOAD_ICON(IntValue);
LOAD_ICON(InventoryPages);
LOAD_ICON(IXPService);
LOAD_ICON(JointInstance);
LOAD_ICON(JointsService);
LOAD_ICON(KeyboardService);
LOAD_ICON(Keyframe);
LOAD_ICON(KeyframeMarker);
LOAD_ICON(KeyframeSequence);
LOAD_ICON(KeyframeSequenceProvider);
LOAD_ICON(LanguageService);
LOAD_ICON(LayerCollector);
LOAD_ICON(LegacyStudioBridge);
LOAD_ICON(Light);
LOAD_ICON(Lighting);
LOAD_ICON(LinearVelocity);
LOAD_ICON(LineForce);
LOAD_ICON(LineHandleAdornment);
LOAD_ICON(LocalDebuggerConnection);
LOAD_ICON(LocalizationService);
LOAD_ICON(LocalizationTable);
LOAD_ICON(LocalScript);
LOAD_ICON(LocalStorageService);
LOAD_ICON(LodDataEntity);
LOAD_ICON(LodDataService);
LOAD_ICON(LoginService);
LOAD_ICON(LogService);
LOAD_ICON(LSPFileSyncService);
LOAD_ICON(LuaSettings);
LOAD_ICON(LuaSourceContainer);
LOAD_ICON(LuauScriptAnalyzerService);
LOAD_ICON(LuaWebService);
LOAD_ICON(ManualGlue);
LOAD_ICON(ManualSurfaceJointInstance);
LOAD_ICON(ManualWeld);
LOAD_ICON(MarkerCurve);
LOAD_ICON(MarketplaceService);
LOAD_ICON(MaterialGenerationService);
LOAD_ICON(MaterialService);
LOAD_ICON(MaterialVariant);
LOAD_ICON(MemoryStoreQueue);
LOAD_ICON(MemoryStoreService);
LOAD_ICON(MemoryStoreSortedMap);
LOAD_ICON(MemStorageConnection);
LOAD_ICON(MemStorageService);
LOAD_ICON(MeshContentProvider);
LOAD_ICON(MeshPart);
LOAD_ICON(Message);
LOAD_ICON(MessageBusConnection);
LOAD_ICON(MessageBusService);
LOAD_ICON(MessagingService);
LOAD_ICON(MetaBreakpoint);
LOAD_ICON(MetaBreakpointContext);
LOAD_ICON(MetaBreakpointManager);
LOAD_ICON(Model);
LOAD_ICON(ModuleScript);
LOAD_ICON(Motor);
LOAD_ICON(Motor6D);
LOAD_ICON(MotorFeature);
LOAD_ICON(MouseService);
LOAD_ICON(MultipleDocumentInterfaceInstance);
LOAD_ICON(NegateOperation);
LOAD_ICON(NetworkClient);
LOAD_ICON(NetworkMarker);
LOAD_ICON(NetworkPeer);
LOAD_ICON(NetworkReplicator);
LOAD_ICON(NetworkServer);
LOAD_ICON(NetworkSettings);
LOAD_ICON(NoCollisionConstraint);
LOAD_ICON(NonReplicatedCSGDictionaryService);
LOAD_ICON(NotificationService);
LOAD_ICON(NumberPose);
LOAD_ICON(NumberValue);
LOAD_ICON(ObjectValue);
LOAD_ICON(OrderedDataStore);
LOAD_ICON(OutfitPages);
LOAD_ICON(PackageLink);
LOAD_ICON(PackageService);
LOAD_ICON(PackageUIService);
LOAD_ICON(Pages);
LOAD_ICON(Pants);
LOAD_ICON(ParabolaAdornment);
LOAD_ICON(Part);
LOAD_ICON(PartAdornment);
LOAD_ICON(ParticleEmitter);
LOAD_ICON(PartOperation);
LOAD_ICON(PartOperationAsset);
LOAD_ICON(PatchMapping);
LOAD_ICON(Path);
LOAD_ICON(PathfindingLink);
LOAD_ICON(PathfindingModifier);
LOAD_ICON(PathfindingService);
LOAD_ICON(PausedState);
LOAD_ICON(PausedStateBreakpoint);
LOAD_ICON(PausedStateException);
LOAD_ICON(PermissionsService);
LOAD_ICON(PhysicsService);
LOAD_ICON(PhysicsSettings);
LOAD_ICON(PitchShiftSoundEffect);
LOAD_ICON(Plane);
LOAD_ICON(PlaneConstraint);
LOAD_ICON(Platform);
LOAD_ICON(Player);
LOAD_ICON(PlayerEmulatorService);
LOAD_ICON(PlayerGui);
LOAD_ICON(PlayerMouse);
LOAD_ICON(Players);
LOAD_ICON(PlayerScripts);
LOAD_ICON(Plugin);
LOAD_ICON(PluginAction);
LOAD_ICON(PluginDebugService);
LOAD_ICON(PluginDragEvent);
LOAD_ICON(PluginGui);
LOAD_ICON(PluginGuiService);
LOAD_ICON(PluginManagementService);
LOAD_ICON(PluginManager);
LOAD_ICON(PluginManagerInterface);
LOAD_ICON(PluginMenu);
LOAD_ICON(PluginMouse);
LOAD_ICON(PluginPolicyService);
LOAD_ICON(PluginToolbar);
LOAD_ICON(PluginToolbarButton);
LOAD_ICON(PointLight);
LOAD_ICON(PointsService);
LOAD_ICON(PolicyService);
LOAD_ICON(Pose);
LOAD_ICON(PoseBase);
LOAD_ICON(PostEffect);
LOAD_ICON(PrismaticConstraint);
LOAD_ICON(ProcessInstancePhysicsService);
LOAD_ICON(ProximityPrompt);
LOAD_ICON(ProximityPromptService);
LOAD_ICON(PublishService);
LOAD_ICON(PVAdornment);
LOAD_ICON(PVInstance);
LOAD_ICON(QWidgetPluginGui);
LOAD_ICON(RayValue);
LOAD_ICON(RbxAnalyticsService);
LOAD_ICON(ReflectionMetadata);
LOAD_ICON(ReflectionMetadataCallbacks);
LOAD_ICON(ReflectionMetadataClass);
LOAD_ICON(ReflectionMetadataClasses);
LOAD_ICON(ReflectionMetadataEnum);
LOAD_ICON(ReflectionMetadataEnumItem);
LOAD_ICON(ReflectionMetadataEnums);
LOAD_ICON(ReflectionMetadataEvents);
LOAD_ICON(ReflectionMetadataFunctions);
LOAD_ICON(ReflectionMetadataItem);
LOAD_ICON(ReflectionMetadataMember);
LOAD_ICON(ReflectionMetadataProperties);
LOAD_ICON(ReflectionMetadataYieldFunctions);
LOAD_ICON(RemoteDebuggerServer);
LOAD_ICON(RemoteEvent);
LOAD_ICON(RemoteFunction);
LOAD_ICON(RenderingTest);
LOAD_ICON(RenderSettings);
LOAD_ICON(ReplicatedFirst);
LOAD_ICON(ReplicatedStorage);
LOAD_ICON(ReverbSoundEffect);
LOAD_ICON(RigidConstraint);
LOAD_ICON(RobloxPluginGuiService);
LOAD_ICON(RobloxReplicatedStorage);
LOAD_ICON(RocketPropulsion);
LOAD_ICON(RodConstraint);
LOAD_ICON(RopeConstraint);
LOAD_ICON(RotateP);
LOAD_ICON(RotateV);
LOAD_ICON(RotationCurve);
LOAD_ICON(RtMessagingService);
LOAD_ICON(RunningAverageItemDouble);
LOAD_ICON(RunningAverageItemInt);
LOAD_ICON(RunningAverageTimeIntervalItem);
LOAD_ICON(RunService);
LOAD_ICON(RuntimeScriptService);
LOAD_ICON(ScreenGui);
LOAD_ICON(ScreenshotHud);
LOAD_ICON(Script);
LOAD_ICON(ScriptChangeService);
LOAD_ICON(ScriptCloneWatcher);
LOAD_ICON(ScriptCloneWatcherHelper);
LOAD_ICON(ScriptContext);
LOAD_ICON(ScriptDebugger);
LOAD_ICON(ScriptDocument);
LOAD_ICON(ScriptEditorService);
LOAD_ICON(ScriptRegistrationService);
LOAD_ICON(ScriptService);
LOAD_ICON(ScrollingFrame);
LOAD_ICON(Seat);
LOAD_ICON(Selection);
LOAD_ICON(SelectionBox);
LOAD_ICON(SelectionLasso);
LOAD_ICON(SelectionPartLasso);
LOAD_ICON(SelectionPointLasso);
LOAD_ICON(SelectionSphere);
LOAD_ICON(ServerReplicator);
LOAD_ICON(ServerScriptService);
LOAD_ICON(ServerStorage);
LOAD_ICON(ServiceProvider);
LOAD_ICON(ServiceVisibilityService);
LOAD_ICON(SessionService);
LOAD_ICON(shield_go);
LOAD_ICON(Shirt);
LOAD_ICON(ShirtGraphic);
LOAD_ICON(ShorelineUpgraderService);
LOAD_ICON(SkateboardController);
LOAD_ICON(SkateboardPlatform);
LOAD_ICON(Skin);
LOAD_ICON(Sky);
LOAD_ICON(SlidingBallConstraint);
LOAD_ICON(Smoke);
LOAD_ICON(Snap);
LOAD_ICON(SnippetService);
LOAD_ICON(SocialService);
LOAD_ICON(SolidModelContentProvider);
LOAD_ICON(Sound);
LOAD_ICON(SoundEffect);
LOAD_ICON(SoundGroup);
LOAD_ICON(SoundService);
LOAD_ICON(Sparkles);
LOAD_ICON(SpawnerService);
LOAD_ICON(SpawnLocation);
LOAD_ICON(Speaker);
LOAD_ICON(SpecialMesh);
LOAD_ICON(SphereHandleAdornment);
LOAD_ICON(SpotLight);
LOAD_ICON(SpringConstraint);
LOAD_ICON(StackFrame);
LOAD_ICON(StandalonePluginScripts);
LOAD_ICON(StandardPages);
LOAD_ICON(StarterCharacterScripts);
LOAD_ICON(StarterGear);
LOAD_ICON(StarterGui);
LOAD_ICON(StarterPack);
LOAD_ICON(StarterPlayer);
LOAD_ICON(StarterPlayerScripts);
LOAD_ICON(Stats);
LOAD_ICON(StatsItem);
LOAD_ICON(Status);
LOAD_ICON(StopWatchReporter);
LOAD_ICON(StringValue);
LOAD_ICON(Studio);
LOAD_ICON(StudioAssetService);
LOAD_ICON(StudioData);
LOAD_ICON(StudioDeviceEmulatorService);
LOAD_ICON(StudioHighDpiService);
LOAD_ICON(StudioPublishService);
LOAD_ICON(StudioScriptDebugEventListener);
LOAD_ICON(StudioService);
LOAD_ICON(StudioTheme);
LOAD_ICON(SunRaysEffect);
LOAD_ICON(SurfaceAppearance);
LOAD_ICON(SurfaceGui);
LOAD_ICON(SurfaceGuiBase);
LOAD_ICON(SurfaceLight);
LOAD_ICON(SurfaceSelection);
LOAD_ICON(SwimController);
LOAD_ICON(Team);
LOAD_ICON(TeamCreateService);
LOAD_ICON(Teams);
LOAD_ICON(TeleportAsyncResult);
LOAD_ICON(TeleportOptions);
LOAD_ICON(TeleportService);
LOAD_ICON(TemporaryCageMeshProvider);
LOAD_ICON(TemporaryScriptService);
LOAD_ICON(Terrain);
LOAD_ICON(TerrainDetail);
LOAD_ICON(TerrainRegion);
LOAD_ICON(TestService);
LOAD_ICON(TextBox);
LOAD_ICON(TextBoxService);
LOAD_ICON(TextButton);
LOAD_ICON(TextChannel);
LOAD_ICON(TextChatCommand);
LOAD_ICON(TextChatConfigurations);
LOAD_ICON(TextChatMessage);
LOAD_ICON(TextChatMessageProperties);
LOAD_ICON(TextChatService);
LOAD_ICON(TextFilterResult);
LOAD_ICON(TextLabel);
LOAD_ICON(TextService);
LOAD_ICON(TextSource);
LOAD_ICON(Texture);
LOAD_ICON(ThirdPartyUserService);
LOAD_ICON(ThreadState);
LOAD_ICON(TimerService);
LOAD_ICON(ToastNotificationService);
LOAD_ICON(Tool);
LOAD_ICON(ToolboxService);
LOAD_ICON(ToolScript);
LOAD_ICON(Torque);
LOAD_ICON(TorsionSpringConstraint);
LOAD_ICON(TotalCountTimeIntervalItem);
LOAD_ICON(TouchInputService);
LOAD_ICON(TouchTransmitter);
LOAD_ICON(TracerService);
LOAD_ICON(TrackerStreamAnimation);
LOAD_ICON(Trail);
LOAD_ICON(Translator);
LOAD_ICON(TremoloSoundEffect);
LOAD_ICON(TriangleMeshPart);
LOAD_ICON(TrussPart);
LOAD_ICON(Tween);
LOAD_ICON(TweenBase);
LOAD_ICON(TweenService);
LOAD_ICON(UGCValidationService);
LOAD_ICON(UIAspectRatioConstraint);
LOAD_ICON(UIBase);
LOAD_ICON(UIComponent);
LOAD_ICON(UIConstraint);
LOAD_ICON(UICorner);
LOAD_ICON(UIGradient);
LOAD_ICON(UIGridLayout);
LOAD_ICON(UIGridStyleLayout);
LOAD_ICON(UILayout);
LOAD_ICON(UIListLayout);
LOAD_ICON(UIPadding);
LOAD_ICON(UIPageLayout);
LOAD_ICON(UIScale);
LOAD_ICON(UISizeConstraint);
LOAD_ICON(UIStroke);
LOAD_ICON(UITableLayout);
LOAD_ICON(UITextSizeConstraint);
LOAD_ICON(UnionOperation);
LOAD_ICON(UniversalConstraint);
LOAD_ICON(UnvalidatedAssetService);
LOAD_ICON(UserGameSettings);
LOAD_ICON(UserInputService);
LOAD_ICON(UserService);
LOAD_ICON(UserSettings);
LOAD_ICON(UserStorageService);
LOAD_ICON(ValueBase);
LOAD_ICON(Vector3Curve);
LOAD_ICON(Vector3Value);
LOAD_ICON(VectorForce);
LOAD_ICON(VehicleController);
LOAD_ICON(VehicleSeat);
LOAD_ICON(VelocityMotor);
LOAD_ICON(VersionControlService);
LOAD_ICON(VideoCaptureService);
LOAD_ICON(VideoFrame);
LOAD_ICON(ViewportFrame);
LOAD_ICON(VirtualInputManager);
LOAD_ICON(VirtualUser);
LOAD_ICON(VisibilityService);
LOAD_ICON(Visit);
LOAD_ICON(VoiceChannel);
LOAD_ICON(VoiceChatInternal);
LOAD_ICON(VoiceChatService);
LOAD_ICON(VoiceSource);
LOAD_ICON(VRService);
LOAD_ICON(WedgePart);
LOAD_ICON(Weld);
LOAD_ICON(WeldConstraint);
LOAD_ICON(WireframeHandleAdornment);
LOAD_ICON(Workspace);
LOAD_ICON(WorldModel);
LOAD_ICON(WorldRoot);
LOAD_ICON(WrapLayer);
LOAD_ICON(WrapLayerYellowWarning);
LOAD_ICON(WrapTarget);
LOAD_ICON(WrapTargetYellowWarning);
    g_texturesLoaded = true;
    char b[64];
    std::snprintf(b, sizeof(b), "loaded %zu class icons", g_iconCache.size());
    exp_log(b);
}
IconTex* get_icon(const std::string& cls)
{
    std::lock_guard<std::mutex> lk(g_iconMutex);
    auto it = g_iconCache.find(cls);
    if (it != g_iconCache.end())
        return &it->second;
    auto fb = g_iconCache.find("Folder");
    if (fb != g_iconCache.end())
        return &fb->second;
    return nullptr;
}
void draw_node(uintptr_t addr, int depth)
{
    if (!addr || s_rendered > kMaxTreeNodes || depth > kMaxDepth)
        return;
    NodeView ec;
    if (!view_node(addr, ec))
        return;
    ImGuiTreeNodeFlags flags = ImGuiTreeNodeFlags_OpenOnArrow | ImGuiTreeNodeFlags_OpenOnDoubleClick |
                               ImGuiTreeNodeFlags_SpanAvailWidth;
    if (addr == s_selected)
        flags |= ImGuiTreeNodeFlags_Selected;
    if (!ec.hasKids)
        flags |= ImGuiTreeNodeFlags_Leaf | ImGuiTreeNodeFlags_NoTreePushOnOpen;
    char buf[256];
    snprintf(buf, sizeof(buf), "%s [%s]", ec.name.c_str(), ec.cls.c_str());
    bool open = ImGui::TreeNodeEx((void*)(intptr_t)addr, flags, "%s", "");
    if (ImGui::IsItemClicked())
        s_selected = addr;
    IconTex* icon = get_icon(ec.cls);
    const float iconSize = 16.0f;
    if (icon && icon->tex)
    {
        ImGui::SameLine(0, 0.0f);
        ImGui::Image((ImTextureID)icon->tex, ImVec2(iconSize, iconSize));
        ImGui::SameLine(0, ImGui::GetStyle().ItemSpacing.x);
    }
    else
    {
        ImGui::SameLine(0, ImGui::GetStyle().ItemSpacing.x);
    }
    ImGui::TextUnformatted(buf);
    ++s_rendered;
    if (open && ec.hasKids)
    {
        size_t total = ec.kids.size();
        size_t shown = total > (size_t)kMaxKidsShown ? (size_t)kMaxKidsShown : total;
        for (size_t i = 0; i < shown; ++i)
            draw_node(ec.kids[i], depth + 1);
        if (total > shown)
        {
            ImGui::SetCursorPosX(ImGui::GetCursorPosX() + 24.0f);
            ImGui::TextDisabled("... %zu more (use search)", total - shown);
        }
        ImGui::TreePop();
    }
}
std::string trunc_fit(ImFont* f, float fs, const std::string& s, float maxW)
{
    if (s.empty())
        return s;
    ImVec2 full = f->CalcTextSizeA(fs, FLT_MAX, 0.0f, s.c_str());
    if (full.x <= maxW)
        return s;
    std::string out = s;
    while (out.size() > 4)
    {
        out.erase(out.size() - 4, 3);
        out += "...";
        ImVec2 w = f->CalcTextSizeA(fs, FLT_MAX, 0.0f, out.c_str());
        if (w.x <= maxW)
            break;
    }
    return out;
}
}
void on_close()
{
    std::lock_guard<std::mutex> lk(s_resultsMtx);
    s_results.clear();
    s_resultsVer.fetch_add(1);
    s_lastQuery.clear();
    s_lastFilter = -1;
    s_prevQLower.clear();
    s_prevRoot = 0;
    s_prevSnap.reset();
    s_prevAddrs.clear();
    {
        std::lock_guard<std::mutex> lk(s_pendingMtx);
        s_hasPending = false;
        s_pendingQuery.clear();
    }
    set_status("idle");
    s_needOpenLog = true;
    s_lastRootDbg = 0;
    s_indepDm = 0;
    s_useFile = false;
    s_knownPlayers.clear();
}
void render(ImDrawList* dl, ImVec2 pos, ImVec2 mx)
{
    using namespace Menu;
    if (s_needOpenLog)
    {
        s_needOpenLog = false;
        exp_log("panel opened");
    }
    uintptr_t rootDbg = explorer_datamodel();
    poll_game_events(rootDbg);
    {
        static std::chrono::steady_clock::time_point lastSum{};
        auto nowSum = std::chrono::steady_clock::now();
        if (lastSum.time_since_epoch().count() == 0)
            lastSum = nowSum;
        if (nowSum - lastSum > std::chrono::seconds(5))
        {
            lastSum = nowSum;
            size_t snapN = 0;
            {
                auto sumSnap = s_snapAtomic.load();
                if (sumSnap)
                    snapN = sumSnap->size();
            }
            char b[256];
            std::snprintf(b, sizeof(b),
                "cache summary: snapHit=%lld snapMiss=%lld liveFallback=%lld ttlHit=%lld ttlMiss=%lld snapReady=%d snapN=%zu dm=0x%llX",
                s_dbgViewHit.load(), s_dbgViewMiss.load(), s_dbgLiveFallback.load(),
                s_dbgCacheHit.load(), s_dbgCacheMiss.load(),
                s_snapReady.load() ? 1 : 0, snapN, (unsigned long long)rootDbg);
            exp_log(b);
        }
    }
    if (!s_useFile && rootDbg)
        ensure_snapshot(rootDbg);
    if (rootDbg != s_lastRootDbg)
    {
        s_lastRootDbg = rootDbg;
        if (rootDbg)
        {
            char b[96];
            std::snprintf(b, sizeof(b), "datamodel resolved: 0x%llX (%d children)",
                (unsigned long long)rootDbg, (int)node{ rootDbg }.children().size());
            exp_log(b);
            set_status(" Datamodel OK");
        }
        else
        {
            exp_log("datamodel lost / not ready");
        }
    }
    ImFont* f = g_fontSmall ? g_fontSmall : ImGui::GetFont();
    const float fs = 13.0f;
    const ImU32 col_outline = IM_COL32(0, 0, 0, 255);
    const float left = pos.x + 14.0f;
    const float right = mx.x - 14.0f;
    float y = pos.y + 24.0f;
    DrawOutlinedText(dl, f, 12.0f, ImVec2(left, y), TextDimU32(), col_outline, "search");
    DrawOutlinedText(dl, f, 12.0f, ImVec2(left + 308.0f, y), TextDimU32(), col_outline, "filter");
    {
        std::string st = get_status();
        float avail = right - (left + 308.0f + 150.0f + 12.0f);
        if (avail > 30.0f && !st.empty())
        {
            ImVec2 ssz = f->CalcTextSizeA(12.0f, FLT_MAX, 0.0f, st.c_str());
            if (ssz.x > avail)
            {
                size_t keep = (size_t)((float)st.size() * avail / ssz.x);
                if (keep > 3) st = st.substr(0, keep - 3) + "...";
                else st.clear();
                ssz = f->CalcTextSizeA(12.0f, FLT_MAX, 0.0f, st.c_str());
            }
            if (!st.empty())
                DrawOutlinedText(dl, f, 12.0f, ImVec2(right - ssz.x, y), TextDimU32(), col_outline, st.c_str());
        }
    }
    y += 13.0f;
    DrawTextInput("##exp_search", dl, ImVec2(left, y), 300.0f, s_search, (int)sizeof(s_search),
        nullptr, "Search instances...", f, fs);
    static const char* const kFilterItems[] = { "All", "Scripts", "Parts", "Folders", "Remotes" };
    DrawDropdownSingle("##exp_filter", dl, ImVec2(left + 308.0f, y), 150.0f, &s_filter,
        kFilterItems, 5, nullptr, f, fs);
    y += 28.0f;
    const float gy0 = y;
    const float gy1 = mx.y - 10.0f;
    const float leftW = 392.0f;
    ImVec2 bmin(left, gy0), bmax(left + leftW, gy1);
    ImVec2 smin(left + leftW + 8.0f, gy0), smax(right, gy1);
    DrawGroupBox(dl, bmin, bmax, "browser", f, fs, GroupU32(), BorderU32(), col_outline);
    DrawGroupBox(dl, smin, smax, "selection", f, fs, GroupU32(), BorderU32(), col_outline);
    const ImVec2 treeMin(bmin.x + 8.0f, bmin.y + 20.0f);
    const ImVec2 treeMax(bmax.x - 8.0f, bmax.y - 8.0f);
    if (!g_texturesLoaded)
        load_all_icons();
    ImGui::PushStyleColor(ImGuiCol_ChildBg, GroupU32());
    ImGui::PushStyleColor(ImGuiCol_Header, CtrlBgU32());
    ImGui::PushStyleColor(ImGuiCol_HeaderHovered, CtrlHovU32());
    ImGui::PushStyleColor(ImGuiCol_HeaderActive, AccentDimU32());
    ImGui::PushFont(f);
    ImGui::SetCursorScreenPos(treeMin);
    ImGui::BeginChild("##exp_tree", ImVec2(treeMax.x - treeMin.x, treeMax.y - treeMin.y),
        false, ImGuiWindowFlags_NoScrollbar);
    {
        bool searching = (s_search[0] != '\0' || s_filter != 0);
        if (searching)
        {
            ULONGLONG now = GetTickCount64();
            std::string q(s_search);
            if ((q != s_lastQuery || s_filter != s_lastFilter) && now - s_lastTrigger > 250)
            {
                s_lastTrigger = now;
                trigger_search(q, s_filter);
            }
            static std::vector<SearchResult> copy;
            static int seenVer = -1;
            static float seenW = -1.0f;
            int curVer = s_resultsVer.load();
            float rowWNow = ImGui::GetContentRegionAvail().x;
            if (rowWNow < 50.0f)
                rowWNow = 50.0f;
            if (curVer != seenVer || (seenW > 0.0f && fabsf(rowWNow - seenW) > 2.0f))
            {
                {
                    std::lock_guard<std::mutex> lk(s_resultsMtx);
                    copy = s_results;
                }
                seenVer = curVer;
                seenW = rowWNow;
                for (auto& r : copy)
                {
                    char top[256];
                    snprintf(top, sizeof(top), "%s [%s]", r.name.c_str(), r.cls.c_str());
                    r.top = top;
                    r.sub = trunc_fit(f, fs, r.path, rowWNow - 16.0f - 14.0f);
                }
            }
            if (s_searchRunning && copy.empty())
                ImGui::TextDisabled("Searching...");
            else if (copy.empty())
                ImGui::TextDisabled("No matches.");
            else
            {
                ImGui::TextDisabled("%zu results", copy.size());
                size_t shown = copy.size() > 400 ? 400 : copy.size();
                for (size_t k = 0; k < shown; ++k)
                {
                    auto& it = copy[k];
                    ImGui::PushID((int)k);
                    const float ric = 16.0f;
                    const float itemH = ImGui::GetFontSize() + 18.0f;
                    ImVec2 cur = ImGui::GetCursorScreenPos();
                    float rowW = ImGui::GetContentRegionAvail().x;
                    if (rowW < 50.0f)
                        rowW = 50.0f;
                    bool clicked = ImGui::Selectable("##res", s_selected == it.addr, 0,
                        ImVec2(rowW, itemH));
                    if (clicked)
                        s_selected = it.addr;
                    ImDrawList* rdl = ImGui::GetWindowDrawList();
                    IconTex* ricon = get_icon(it.cls);
                    if (ricon && ricon->tex)
                        rdl->AddImage((ImTextureID)ricon->tex, cur + ImVec2(4.0f, 4.0f),
                            cur + ImVec2(4.0f + ric, 4.0f + ric));
                    rdl->AddText(cur + ImVec2(ric + 10.0f, 2.0f), TextU32(), it.top.c_str());
                    rdl->AddText(cur + ImVec2(ric + 10.0f, ImGui::GetFontSize() + 4.0f),
                        TextDimU32(), it.sub.c_str());
                    ImGui::PopID();
                }
                if (copy.size() > shown)
                    ImGui::TextDisabled("... %zu more", copy.size() - shown);
            }
        }
        else if (rootDbg)
        {
            if (!s_useFile && !s_snapReady.load())
            {
                char sb[64];
                std::snprintf(sb, sizeof(sb), "scanning %zu...",
                    s_snapCount.load());
                ImGui::TextDisabled(sb);
            }
            else
            {
                s_rendered = 0;
                draw_node(rootDbg, 0);
            }
        }
        else if (!g_proc || !g_proc->connected())
        {
            ImGui::TextDisabled("Game not attached.");
        }
        else
        {
            ImGui::TextDisabled("Resolving datamodel...");
        }
    }
    ImGui::EndChild();
    ImGui::PopFont();
    ImGui::PopStyleColor(4);
    float ry = smin.y + 20.0f;
    const float rx = smin.x + 8.0f;
    const float rw = (smax.x - 8.0f) - rx;
    auto row = [&](const char* k, const std::string& v, bool dimVal = false) {
        DrawOutlinedText(dl, f, 12.0f, ImVec2(rx, ry), TextDimU32(), col_outline, k);
        ry += 13.0f;
        std::string t = trunc_fit(f, fs, v.empty() ? "-" : v, rw);
        DrawOutlinedText(dl, f, fs, ImVec2(rx, ry),
            dimVal ? TextDimU32() : TextU32(), col_outline, t.c_str());
        ry += 16.0f;
    };
    bool offline = (s_useFile && s_fileRoot);
    node sel{ s_selected };
    NodeView sv;
    bool hasSel = false;
    if (s_selected != 0)
    {
        if (offline)
            hasSel = view_node(s_selected, sv);
        else if (g_proc && g_proc->connected())
            hasSel = view_node(s_selected, sv);
    }
    std::string selCls = hasSel ? sv.cls : "";
    std::string selName = hasSel ? sv.name : "";
    if (hasSel)
    {
        char addrBuf[32], kidBuf[16];
        snprintf(addrBuf, sizeof(addrBuf), "0x%llX", (unsigned long long)s_selected);
        snprintf(kidBuf, sizeof(kidBuf), "%d", (int)sv.kids.size());
        row("path", view_path(s_selected));
        row("name", selName);
        row("class", selCls);
        row("parent", view_parent_name(s_selected));
        row("address", addrBuf);
        row("children", kidBuf);
        ry -= 6.0f;
        const uintptr_t va = s_selected + Offsets::Misc::Value;
        if (!offline && selCls == "NumberValue")
        {
            static uintptr_t lastNum = 0;
            static float numF = 0.0f, numLo = -1.0f, numHi = 1.0f;
            double cur = g_proc->read<double>(va);
            if (lastNum != s_selected)
            {
                lastNum = s_selected;
                numF = (float)cur;
                float span = (float)fabs(cur) * 2.0f;
                if (span < 1.0f)
                    span = 1.0f;
                numLo = (cur < 0.0 ? (float)cur : 0.0f) - span;
                numHi = (cur > 0.0 ? (float)cur : 0.0f) + span;
            }
            DrawOutlinedText(dl, f, 12.0f, ImVec2(rx, ry), TextDimU32(), col_outline, "value");
            ry += 13.0f;
            float before = numF;
            DrawSliderFloat("##exp_num", dl, ImVec2(rx, ry), rw, &numF, numLo, numHi,
                nullptr, "%.4f", f, fs);
            if (numF != before)
                g_proc->write<double>(va, (double)numF);
            ry += 20.0f;
        }
        else if (!offline && selCls == "IntValue")
        {
            static uintptr_t lastInt = 0;
            static float intF = 0.0f;
            int cur = g_proc->read<int>(va);
            if (lastInt != s_selected)
            {
                lastInt = s_selected;
                intF = (float)cur;
            }
            float lo = intF - 50.0f, hi = intF + 50.0f;
            if (hi - lo < 20.0f) { lo -= 10.0f; hi += 10.0f; }
            DrawOutlinedText(dl, f, 12.0f, ImVec2(rx, ry), TextDimU32(), col_outline, "value");
            ry += 13.0f;
            float before = intF;
            DrawSliderFloat("##exp_int", dl, ImVec2(rx, ry), rw, &intF, lo, hi,
                nullptr, "%.0f", f, fs);
            if (intF != before)
                g_proc->write<int>(va, (int)intF);
            ry += 20.0f;
        }
        else if (!offline && selCls == "BoolValue")
        {
            bool b = g_proc->read<uint8_t>(va) != 0;
            DrawCheckbox(dl, ImVec2(rx, ry), &b, "value", f, fs);
            g_proc->write<uint8_t>(va, b ? 1 : 0);
            ry += 20.0f;
        }
        ry += 4.0f;
    }
    else
    {
        row("path", "-", true);
        row("name", "-", true);
        row("class", "-", true);
        row("parent", "-", true);
        row("address", "-", true);
        row("children", "-", true);
        ry -= 6.0f;
        DrawOutlinedText(dl, f, 12.0f, ImVec2(rx, ry), TextDimU32(), col_outline,
            "select an instance");
        ry += 20.0f;
    }
    const float bh = 20.0f, gap = 6.0f;
    const float half = (rw - gap) * 0.5f;
    auto copy_btn = [&](const char* txt, float bx, float bw, const std::string& v) {
        if (DrawButton(dl, ImVec2(bx, ry), bw, bh, txt, f, fs) && !v.empty())
            ImGui::SetClipboardText(v.c_str());
    };
    if (hasSel)
    {
        char addrBuf[32];
        snprintf(addrBuf, sizeof(addrBuf), "0x%llX", (unsigned long long)s_selected);
        std::string selPath = view_path(s_selected);
        copy_btn("copy name", rx, half, selName);
        copy_btn("copy class", rx + half + gap, half, selCls);
        ry += bh + gap;
        copy_btn("copy path", rx, half, selPath);
        copy_btn("copy address", rx + half + gap, half, addrBuf);
        ry += bh + gap;
    }
    else
    {
        copy_btn("copy name", rx, half, "");
        copy_btn("copy class", rx + half + gap, half, "");
        ry += bh + gap;
        copy_btn("copy path", rx, half, "");
        copy_btn("copy address", rx + half + gap, half, "");
        ry += bh + gap;
    }
    if (DrawButton(dl, ImVec2(rx, ry), rw, bh,
            s_dumping.load() ? "dumping..." : "dump", f, fs) && !s_dumping.load())
    {
        if (offline)
            set_status("dump needs live game");
        else
            dump_all();
    }
    ry += bh + gap;
    bool wantRefresh = DrawButton(dl, ImVec2(rx, ry), half, bh,
        s_snapRunning.load() ? "scanning..." : "refresh", f, fs);
    bool wantLoad = DrawButton(dl, ImVec2(rx + half + gap, ry), half, bh,
        s_fileLoading.load() ? "loading..." : "load dump", f, fs);
    ry += bh + gap;
    if (wantRefresh)
    {
        if (offline)
            set_status("refresh needs live game");
        else
        {
            s_snapReady.store(false);
            s_snapDm = 0;
            {
                std::lock_guard<std::mutex> lk(s_snapPubMtx);
                s_snapAtomic.store(std::shared_ptr<const SnapMap>{});
            }
            set_status("rescanning...");
        }
    }
    if (wantLoad && !s_fileLoading.load())
    {
        std::string picked;
        if (pick_dump_file(picked))
            load_dump_file(picked);
        else
            set_status("pick cancelled");
    }
    if (!s_fileRoot)
        s_useFile = false;
    DrawCheckbox(dl, ImVec2(rx, ry), &s_useFile, "use dump", f, 12.0f);
    ry += 20.0f;
    {
        std::string src = "src: live game";
        if (s_fileRoot)
        {
            char nb[96];
            std::snprintf(nb, sizeof(nb), "src: %s (%zu)", s_fileName.c_str(), s_fileCount);
            src = offline ? nb : std::string("src: live game | ") + nb + " ready";
        }
        else if (offline)
            src = "src: live game";
        std::string t = trunc_fit(f, 11.0f, src, rw);
        DrawOutlinedText(dl, f, 11.0f, ImVec2(rx, ry), TextDimU32(), col_outline, t.c_str());
        ry += 15.0f;
    }
    if (ry + 28.0f <= smax.y - 6.0f)
    {
        size_t cacheN = 0;
        {
            std::lock_guard<std::mutex> lk(s_cacheMtx);
            cacheN = s_cache.size();
        }
        char d1[80], d2[80];
        std::snprintf(d1, sizeof(d1), "dm 0x%llX players %zu",
            (unsigned long long)s_lastRootDbg, s_knownPlayers.size());
        std::snprintf(d2, sizeof(d2), "cache %zu shown %d",
            cacheN, s_rendered);
        DrawOutlinedText(dl, f, 11.0f, ImVec2(rx, ry), TextDimU32(), col_outline, d1);
        DrawOutlinedText(dl, f, 11.0f, ImVec2(rx, ry + 13.0f), TextDimU32(), col_outline, d2);
    }
}
}


#include "../../../utility/cache/cache.h"
#include "../../../utility/global/globals.h"
#include "../../../utility/logger/logger.h"
#include "../../../menu/overlay/settings.h"
#include "../../../menu/core/gui/menu.h"

#include <Windows.h>
#include <algorithm>
#include <chrono>

namespace thenwefuckin::misc::fly
{
    namespace
    {
        constexpr int MODE_VELOCITY = 0;
        constexpr int MODE_CFRAME = 1;

        constexpr int FLIGHT_MODE = MODE_CFRAME;

        bool s_wasEnabled = false;

        uintptr_t s_lastRootPrim = 0;

        math::vec3 s_flightPos{};
        bool s_haveFlightPos = false;

        std::chrono::steady_clock::time_point s_lastTick{};

        bool key_down(int key)
        {
            return (GetAsyncKeyState(key) & 0x8000) != 0;
        }

        bool roblox_foreground()
        {
            if (!g_proc || !g_proc->connected())
                return false;

            HWND fg = GetForegroundWindow();

            if (!fg)
                return false;

            DWORD pid = 0;
            GetWindowThreadProcessId(fg, &pid);

            return pid != 0 && pid == g_proc->pid();
        }

        void stop_motion(uintptr_t prim)
        {
            if (!prim)
                return;

            g_proc->write<math::vec3>(
                prim + Offsets::Primitive::AssemblyLinearVelocity,
                math::vec3{}
            );

            g_proc->write<math::vec3>(
                prim + Offsets::Primitive::AssemblyAngularVelocity,
                math::vec3{}
            );
        }

        bool get_camera_direction(
            math::vec3& forward,
            math::vec3& right
        )
        {
            if (!g_ctx.camera)
                return false;

            math::frame cf = g_proc->read<math::frame>(
                g_ctx.camera.addr + Offsets::Camera::Rotation
            );

            forward = {
                -cf.rot[2],
                -cf.rot[5],
                -cf.rot[8]
            };

            right = {
                cf.rot[0],
                cf.rot[3],
                cf.rot[6]
            };

            if (forward.length() < 0.000001f ||
                right.length() < 0.000001f)
                return false;

            forward = forward.normalized();
            right = right.normalized();

            return true;
        }

        math::vec3 get_movement(
            const math::vec3& forward,
            const math::vec3& right
        )
        {
            float fwd = 0.0f;
            float side = 0.0f;
            float vertical = 0.0f;

            if (!g_menuOpen && roblox_foreground())
            {
                if (key_down('W')) fwd += 1.0f;
                if (key_down('S')) fwd -= 1.0f;

                if (key_down('D')) side += 1.0f;
                if (key_down('A')) side -= 1.0f;

                if (key_down(VK_SPACE) || key_down('E'))
                    vertical += 1.0f;

                if (key_down(VK_SHIFT) ||
                    key_down(VK_CONTROL) ||
                    key_down('C') ||
                    key_down('Q'))
                    vertical -= 1.0f;
            }

            const math::vec3 worldUp{
                0.0f, 1.0f, 0.0f
            };

            math::vec3 direction =
                forward * fwd +
                right * side +
                worldUp * vertical;

            if (direction.length() > 0.000001f)
                direction = direction.normalized();

            return direction;
        }

        void velocity_mode(
            uintptr_t prim,
            const math::vec3& direction,
            float speed
        )
        {
            math::vec3 velocity{};

            if (direction.length() > 0.000001f)
                velocity = direction * speed;

            g_proc->write<math::vec3>(
                prim + Offsets::Primitive::AssemblyLinearVelocity,
                velocity
            );

            g_proc->write<math::vec3>(
                prim + Offsets::Primitive::AssemblyAngularVelocity,
                math::vec3{}
            );
        }

        void cframe_mode(
            uintptr_t prim,
            const math::vec3& direction,
            float speed,
            float dt
        )
        {
          
            if (!s_haveFlightPos)
            {
                s_flightPos = g_proc->read<math::vec3>(
                    prim + Offsets::Primitive::Position
                );

                s_haveFlightPos = true;
            }

 
            if (direction.length() > 0.000001f)
            {
                s_flightPos += direction * (speed * dt);
            }

            g_proc->write<math::vec3>(
                prim + Offsets::Primitive::Position,
                s_flightPos
            );

       
            stop_motion(prim);
        }
    }

    void run()
    {
        bool active = settings::fly_enabled;

        if (active && settings::fly_key != 0)
        {
            active = Menu::IsMenuKeyActive(
                "##fly_key",
                settings::fly_key,
                settings::fly_key_mode
            );
        }

        if (!g_proc || !g_proc->connected())
        {
            s_wasEnabled = false;
            s_haveFlightPos = false;
            s_lastRootPrim = 0;
            return;
        }

        if (!active)
        {
            if (!s_wasEnabled)
                return;

            node root = g_ctx.local_root;

            if (root)
                stop_motion(root.primitive());

            LOG("fly", "disabled");

            s_wasEnabled = false;
            s_haveFlightPos = false;
            s_lastRootPrim = 0;

            return;
        }

        if (!g_ctx.ready ||
            !g_ctx.local_root ||
            !g_ctx.camera)
            return;

        node root = g_ctx.local_root;
        node humanoid = g_ctx.local_humanoid;

        if (humanoid)
        {
            float hp = g_proc->read<float>(
                humanoid.addr + Offsets::Humanoid::Health
            );

            uintptr_t seat = g_proc->read<uintptr_t>(
                humanoid.addr + Offsets::Humanoid::SeatPart
            );

            if (hp <= 0.0f || seat != 0)
            {
                stop_motion(root.primitive());
                return;
            }
        }

        uintptr_t prim = root.primitive();

        if (!prim)
            return;

    
        if (prim != s_lastRootPrim)
        {
            s_lastRootPrim = prim;
            s_haveFlightPos = false;
        }

        auto now = std::chrono::steady_clock::now();

        float dt = 1.0f / 60.0f;

        if (s_wasEnabled)
        {
            dt = std::chrono::duration<float>(
                now - s_lastTick
            ).count();

            dt = std::clamp(dt, 0.001f, 0.05f);
        }

        s_lastTick = now;

    
        math::vec3 forward{};
        math::vec3 right{};

        if (!get_camera_direction(forward, right))
        {
            stop_motion(prim);
            return;
        }

        math::vec3 direction = get_movement(
            forward,
            right
        );

        const float speed = std::clamp(
            settings::fly_speed,
            5.0f,
            500.0f
        );

        if constexpr (FLIGHT_MODE == MODE_VELOCITY)
        {
            velocity_mode(
                prim,
                direction,
                speed
            );
        }
        else
        {
            cframe_mode(
                prim,
                direction,
                speed,
                dt
            );
        }

        if (!s_wasEnabled)
            LOG("fly", "enabled");

        s_wasEnabled = true;
    }
}

#include "../../../utility/cache/cache.h"
#include "../../../menu/overlay/settings.h"
#include "../../../menu/core/gui/menu.h"
#include <Windows.h>
#include <cmath>
#include <algorithm>
namespace thenwefuckin::misc::fov
{
    namespace
    {
        bool s_keyPrev = false;
        bool s_keyToggled = false;
        bool s_wasEnabled = false;
        float s_originalStored = 0.0f;
        bool s_haveOriginalBase = false;
        uintptr_t s_lastCamera = 0;
    }
    static inline float deg_to_stored(float deg)
    {
        return std::tan((deg * 3.14159265358979323846f / 180.f) * 0.5f);
    }
    bool worker_key_down(int key)
    {
        if (key <= 0) return false;
        int vk = Menu::ImGuiKeyToVirtualKey(key);
        if (vk != 0) return (GetAsyncKeyState(vk) & 0x8000) != 0;
        return false;
    }
    bool worker_want_active()
    {
        if (!settings::fov_enabled)
        {
            s_keyPrev = false;
            s_keyToggled = false;
            return false;
        }
        int key = settings::fov_key;
        int mode = settings::fov_key_mode;
        if (mode == 0) return true;
        if (key <= 0) return false;
        bool down = worker_key_down(key);
        if (mode == 2) return down;
        if (down && !s_keyPrev) s_keyToggled = !s_keyToggled;
        s_keyPrev = down;
        return s_keyToggled;
    }
    bool is_active()
    {
        return s_wasEnabled;
    }
    void tick_fast(bool want)
    {
        if (!want && !s_wasEnabled)
            return;
        if (!g_proc || !g_proc->connected())
        {
            s_wasEnabled = false;
            return;
        }
        if (!want)
        {
            node cam = g_ctx.resolve_camera();
            if (cam)
                g_proc->write<float>(cam.addr + Offsets::Camera::FieldOfView, s_haveOriginalBase ? s_originalStored : deg_to_stored(70.0f));
            s_wasEnabled = false;
            s_lastCamera = 0;
            return;
        }
        if (!g_ctx.ready || !g_ctx.camera)
            return;
        if (g_ctx.camera.addr != s_lastCamera)
        {
            s_wasEnabled = false;
            s_lastCamera = g_ctx.camera.addr;
        }
        float targetDeg = std::clamp(settings::fov_value, 30.0f, 120.0f);
        float targetStored = deg_to_stored(targetDeg);
        if (!s_wasEnabled)
        {
            float curStored = g_proc->read<float>(g_ctx.camera.addr + Offsets::Camera::FieldOfView);
            if (curStored > 0.05f && curStored < 5.0f)
            {
                s_originalStored = curStored;
                s_haveOriginalBase = true;
            }
        }
        g_proc->write<float>(g_ctx.camera.addr + Offsets::Camera::FieldOfView, targetStored);
        s_wasEnabled = true;
    }
}

#include "../../../utility/cache/cache.h"
#include "../../../utility/global/globals.h"
#include "../../../menu/overlay/settings.h"
#include "../../../menu/core/gui/menu.h"
#include <Windows.h>
#include <algorithm>
#include <atomic>
#include <chrono>
#include <cmath>
#include <thread>
namespace thenwefuckin::misc::freecam
{
    namespace
    {
        bool s_active = false;
        math::vec3 s_pos{};
        float s_yaw = 0.0f;
        float s_pitch = 0.0f;
        float s_savedWalkSpeed = 16.0f;
        bool s_speedLocked = false;
        std::chrono::steady_clock::time_point s_lastTick{};
        uint64_t s_tickCount = 0;
        math::vec3 s_lastWritten{};
        float s_lastWrittenYaw = 0.0f;
        float s_lastWrittenPitch = 0.0f;
        bool s_haveWritten = false;
        bool s_keyPrev = false;
        bool s_keyToggled = false;
        float s_savedWalkSpeedCheck = 16.0f;
        uintptr_t s_savedSubject = 0;
        int s_savedCamType = 0;
        bool s_haveSavedCam = false;
        uintptr_t s_hrpPrim = 0;
        bool s_hrpWasAnchored = false;
        uintptr_t s_camAddr = 0;
        uintptr_t s_camPrim = 0;
        bool s_camIsPart = false;
        bool s_savedIsPart = false;
        std::chrono::steady_clock::time_point s_lastCamResolve{};
        static constexpr int kCamTypeScriptable = 6;
        void set_hrp_anchored(uintptr_t prim, bool anchored)
        {
            if (!prim || !g_proc || !g_proc->connected() || !Offsets::Primitive::Flags)
                return;
            uint8_t flags = g_proc->read<uint8_t>(prim + Offsets::Primitive::Flags);
            bool has = (flags & Offsets::PrimitiveFlags::Anchored) != 0;
            if (has == anchored)
                return;
            uint8_t next = anchored
                ? static_cast<uint8_t>(flags | Offsets::PrimitiveFlags::Anchored)
                : static_cast<uint8_t>(flags & ~Offsets::PrimitiveFlags::Anchored);
            g_proc->write<uint8_t>(prim + Offsets::Primitive::Flags, next);
        }
        void zero_hrp_velocity(uintptr_t prim)
        {
            if (!prim || !g_proc || !g_proc->connected())
                return;
            math::vec3 zero{};
            g_proc->write<math::vec3>(prim + Offsets::Primitive::AssemblyLinearVelocity, zero);
        }
        uintptr_t resolve_hrp_prim()
        {
            node root = g_ctx.local_root;
            if (!root)
                return 0;
            return root.primitive();
        }
        bool roblox_foreground()
        {
            if (!g_proc || !g_proc->connected())
                return false;
            HWND fg = GetForegroundWindow();
            if (!fg)
                return false;
            DWORD pid = 0;
            GetWindowThreadProcessId(fg, &pid);
            return pid != 0 && pid == g_proc->pid();
        }
        void read_yaw_pitch(float& yaw, float& pitch)
        {
            math::frame cf{};
            if (s_camIsPart && s_camPrim)
                cf = g_proc->read<math::frame>(s_camPrim + Offsets::Primitive::Rotation);
            else if (g_ctx.camera)
                cf = g_proc->read<math::frame>(g_ctx.camera.addr + Offsets::Camera::Rotation);
            else
                return;
            math::vec3 fwd{ -cf.rot[2], -cf.rot[5], -cf.rot[8] };
            float len = fwd.length();
            if (len < 0.000001f)
                return;
            fwd = fwd / len;
            pitch = asinf(std::clamp(fwd.y, -1.0f, 1.0f));
            yaw = atan2f(fwd.x, -fwd.z);
        }
        math::vec3 read_cam_pos()
        {
            if (s_camIsPart && s_camPrim)
                return g_proc->read<math::vec3>(s_camPrim + Offsets::Primitive::Position);
            if (g_ctx.camera)
                return g_proc->read<math::vec3>(g_ctx.camera.addr + Offsets::Camera::Position);
            return {};
        }
        void write_cam_rot(const float blob12[12])
        {
            if (s_camIsPart && s_camPrim)
                g_proc->write_buf(s_camPrim + Offsets::Primitive::Rotation, blob12, sizeof(float) * 12);
            else if (g_ctx.camera)
                g_proc->write_buf(g_ctx.camera.addr + Offsets::Camera::Rotation, blob12, sizeof(float) * 12);
        }
        bool resolve_cam_target(bool force)
        {
            auto now = std::chrono::steady_clock::now();
            if (!force && s_camAddr != 0 &&
                std::chrono::duration_cast<std::chrono::milliseconds>(now - s_lastCamResolve).count() < 2000)
                return true;
            s_lastCamResolve = now;
            s_camAddr = 0;
            s_camPrim = 0;
            s_camIsPart = false;
            if (!g_ctx.workspace)
                return false;
            uintptr_t camParent = 0;
            for (auto& ch : g_ctx.workspace.children())
            {
                if (ch.class_name() == "Camera")
                {
                    camParent = ch.addr;
                    break;
                }
            }
            if (!camParent && g_ctx.camera)
                camParent = g_ctx.camera.addr;
            if (!camParent)
                return false;
            for (auto& ch : node{ camParent }.children())
            {
                if (ch.name() == "Part")
                {
                    uintptr_t prim = ch.primitive();
                    if (prim)
                    {
                        s_camAddr = ch.addr;
                        s_camPrim = prim;
                        s_camIsPart = true;
                        return true;
                    }
                    break;
                }
            }
            s_camAddr = camParent;
            s_camIsPart = false;
            return true;
        }
    }
    void tick(bool want);
    void run()
    {
        bool want = settings::freecam_enabled;
        if (want && settings::freecam_key != 0)
        {
            want = Menu::IsMenuKeyActive("##freecam_key", settings::freecam_key, settings::freecam_key_mode);
        }
        tick(want);
    }
    bool worker_key_down(int key)
    {
        if (key <= 0) return false;
        int vk = Menu::ImGuiKeyToVirtualKey(key);
        if (vk != 0) return (GetAsyncKeyState(vk) & 0x8000) != 0;
        return false;
    }
    bool worker_want_active()
    {
        if (!settings::freecam_enabled)
        {
            s_keyPrev = false;
            s_keyToggled = false;
            return false;
        }
        int key = settings::freecam_key;
        int mode = settings::freecam_key_mode;
        if (mode == 0) return true;
        if (key <= 0) return false;
        bool down = worker_key_down(key);
        if (mode == 2) return down;
        if (down && !s_keyPrev) s_keyToggled = !s_keyToggled;
        s_keyPrev = down;
        return s_keyToggled;
    }
    void thread_main(std::atomic<bool>& stop)
    {
        HANDLE self = GetCurrentThread();
        SetThreadPriority(self, THREAD_PRIORITY_ABOVE_NORMAL);
        while (!stop.load(std::memory_order_relaxed))
        {
            bool want = worker_want_active();
            bool fovWant = fov::worker_want_active();
            bool zoomWant = zoom::worker_want_active();
            if (!want && !s_active && !fovWant && !fov::is_active() && !zoomWant && !zoom::is_active())
            {
                std::this_thread::sleep_for(std::chrono::milliseconds(5));
                continue;
            }
            if (want || s_active)
            {
                tick(want);
            }
            fov::tick_fast(fovWant);
            zoom::tick_fast(zoomWant);
        }
        fov::tick_fast(false);
        zoom::tick_fast(false);
        SetThreadPriority(self, THREAD_PRIORITY_NORMAL);
    }
    void tick(bool want)
    {
        if (!want && !s_active)
            return;
        if (!g_proc || !g_proc->connected())
        {
            s_active = false;
            s_speedLocked = false;
            return;
        }
        if (!want)
        {
            if (s_speedLocked)
            {
                node humanoid = g_ctx.resolve_local_humanoid();
                if (humanoid)
                {
                  //  g_proc->write<float>(humanoid.addr + Offsets::Humanoid::Walkspeed, s_savedWalkSpeed);
                  //  g_proc->write<float>(humanoid.addr + Offsets::Humanoid::WalkspeedCheck, s_savedWalkSpeedCheck);
                }
                s_speedLocked = false;
            }
            if (s_hrpPrim)
            {
                set_hrp_anchored(s_hrpPrim, s_hrpWasAnchored);
                zero_hrp_velocity(s_hrpPrim);
                s_hrpPrim = 0;
            }
            if (s_haveSavedCam && !s_savedIsPart && g_ctx.camera)
            {
                if (Offsets::Camera::CameraType)
                    g_proc->write<int>(g_ctx.camera.addr + Offsets::Camera::CameraType, s_savedCamType);
                g_proc->write<uintptr_t>(g_ctx.camera.addr + Offsets::Camera::CameraSubject, s_savedSubject);
                s_haveSavedCam = false;
            }
            s_active = false;
            s_haveWritten = false;
            s_camAddr = 0;
            s_camPrim = 0;
            s_camIsPart = false;
            return;
        }
        if (!g_ctx.ready || !g_ctx.camera)
            return;
        auto now = std::chrono::steady_clock::now();
        if (!s_active)
        {
            if (!resolve_cam_target(true))
                return;
            s_pos = read_cam_pos();
            if (s_pos.x == 0.0f && s_pos.y == 0.0f && s_pos.z == 0.0f)
                return;
            read_yaw_pitch(s_yaw, s_pitch);
            node humanoid = g_ctx.local_humanoid;
            if (humanoid)
            {
                float ws = g_proc->read<float>(humanoid.addr + Offsets::Humanoid::Walkspeed);
                s_savedWalkSpeed = (ws > 0.0f && ws <= 500.0f) ? ws : 16.0f;
                float wsc = g_proc->read<float>(humanoid.addr + Offsets::Humanoid::WalkspeedCheck);
                s_savedWalkSpeedCheck = (wsc > 0.0f && wsc <= 500.0f) ? wsc : s_savedWalkSpeed;
            }
            s_haveSavedCam = false;
            s_savedIsPart = s_camIsPart;
            s_hrpPrim = 0;
            if (!s_camIsPart)
            {
                s_savedSubject = g_proc->read<uintptr_t>(g_ctx.camera.addr + Offsets::Camera::CameraSubject);
                if (Offsets::Camera::CameraType)
                    s_savedCamType = g_proc->read<int>(g_ctx.camera.addr + Offsets::Camera::CameraType);
                s_haveSavedCam = true;
            }
            {
                s_hrpPrim = resolve_hrp_prim();
                if (s_hrpPrim && Offsets::Primitive::Flags)
                {
                    uint8_t flags = g_proc->read<uint8_t>(s_hrpPrim + Offsets::Primitive::Flags);
                    s_hrpWasAnchored = (flags & Offsets::PrimitiveFlags::Anchored) != 0;
                    set_hrp_anchored(s_hrpPrim, true);
                    zero_hrp_velocity(s_hrpPrim);
                }
            }
            s_lastTick = now;
            s_active = true;
        }
        float dt = std::chrono::duration<float>(now - s_lastTick).count();
        s_lastTick = now;
        if (dt > 0.05f) dt = 0.05f;
        if (dt <= 0.0f) dt = 0.000001f;
        ++s_tickCount;
        resolve_cam_target(false);
        if (!s_camIsPart)
        {
            if (Offsets::Camera::CameraType)
                g_proc->write<int>(g_ctx.camera.addr + Offsets::Camera::CameraType, kCamTypeScriptable);
            g_proc->write<uintptr_t>(g_ctx.camera.addr + Offsets::Camera::CameraSubject, 0);
        }
        if ((s_tickCount & 15) == 0 || !s_speedLocked)
        {
            node humanoid = g_ctx.local_humanoid;
            if (humanoid)
            {
             //   g_proc->write<float>(humanoid.addr + Offsets::Humanoid::Walkspeed, 0.0f);
             //   g_proc->write<float>(humanoid.addr + Offsets::Humanoid::WalkspeedCheck, 0.0f);
                s_speedLocked = true;
            }
            if (!s_hrpPrim)
            {
                s_hrpPrim = resolve_hrp_prim();
                if (s_hrpPrim && Offsets::Primitive::Flags)
                {
                    uint8_t flags = g_proc->read<uint8_t>(s_hrpPrim + Offsets::Primitive::Flags);
                    s_hrpWasAnchored = (flags & Offsets::PrimitiveFlags::Anchored) != 0;
                }
            }
            if (s_hrpPrim)
            {
                set_hrp_anchored(s_hrpPrim, true);
                zero_hrp_velocity(s_hrpPrim);
            }
        }
        bool canInput = roblox_foreground() && !g_menuOpen;
        if (canInput)
        {
            long rdx = 0, rdy = 0;
            Overlay::ConsumeMouseDelta(rdx, rdy);
            if (rdx != 0 || rdy != 0)
            {
                float sens = std::clamp(settings::freecam_sensitivity, 0.0005f, 0.01f) * 0.25f;
                s_yaw += static_cast<float>(rdx) * sens;
                s_pitch -= static_cast<float>(rdy) * sens;
                s_pitch = std::clamp(s_pitch, -1.5f, 1.5f);
            }
            float fwdIn = 0.0f, sideIn = 0.0f, upIn = 0.0f;
            if (GetAsyncKeyState('W') & 0x8000) fwdIn += 1.0f;
            if (GetAsyncKeyState('S') & 0x8000) fwdIn -= 1.0f;
            if (GetAsyncKeyState('D') & 0x8000) sideIn += 1.0f;
            if (GetAsyncKeyState('A') & 0x8000) sideIn -= 1.0f;
            if (GetAsyncKeyState(VK_SPACE) & 0x8000) upIn += 1.0f;
            if ((GetAsyncKeyState(VK_LCONTROL) & 0x8000) || (GetAsyncKeyState(VK_RCONTROL) & 0x8000)) upIn -= 1.0f;
            if (fwdIn != 0.0f || sideIn != 0.0f || upIn != 0.0f)
            {
                float cp = cosf(s_pitch);
                math::vec3 forward{ sinf(s_yaw) * cp, sinf(s_pitch), -cosf(s_yaw) * cp };
                math::vec3 right{ cosf(s_yaw), 0.0f, sinf(s_yaw) };
                math::vec3 up{ 0.0f, 1.0f, 0.0f };
                math::vec3 move = forward * fwdIn + right * sideIn + up * upIn;
                float len = move.length();
                if (len > 0.000001f)
                {
                    move = move / len;
                    float spd = std::clamp(settings::freecam_speed, 5.0f, 500.0f);
                    s_pos = s_pos + move * (spd * dt);
                }
            }
        }
        {
            float cp = cosf(s_pitch);
            math::vec3 look{
                sinf(s_yaw) * cp,
                sinf(s_pitch),
                -cosf(s_yaw) * cp
            };
            look = look.normalized();
            math::vec3 worldUp{ 0.0f, 1.0f, 0.0f };
            math::vec3 right{
                look.y * worldUp.z - look.z * worldUp.y,
                look.z * worldUp.x - look.x * worldUp.z,
                look.x * worldUp.y - look.y * worldUp.x
            };
            float rightLen = right.length();
            if (rightLen > 0.000001f)
            {
                right = right / rightLen;
                math::vec3 up{
                    right.y * look.z - right.z * look.y,
                    right.z * look.x - right.x * look.z,
                    right.x * look.y - right.y * look.x
                };
                float upLen = up.length();
                if (upLen > 0.000001f)
                {
                    up = up / upLen;
                    math::vec3 back = look * -1.0f;
                    float blob[12] = {
                        right.x, up.x, back.x,
                        right.y, up.y, back.y,
                        right.z, up.z, back.z,
                        s_pos.x, s_pos.y, s_pos.z
                    };
                    write_cam_rot(blob);
                }
            }
        }
    }
}

#include "../../../utility/cache/cache.h"
#include "../../../menu/overlay/settings.h"
#include "../../../menu/core/gui/menu.h"
namespace thenwefuckin::misc::gravity
{
    void run()
    {
        static bool wasEnabled = false;
        static float originalGravity = 196.2f;
        static uintptr_t lastWorld = 0;
        bool active = settings::gravity_enabled;
        if (active && settings::gravity_key != 0)
        {
            active = Menu::IsMenuKeyActive("##gravity_key", settings::gravity_key, settings::gravity_key_mode);
        }
        if (!active && !wasEnabled)
            return;
        if (!g_proc || !g_proc->connected())
        {
            wasEnabled = false;
            return;
        }
        if (!active)
        {
            if (g_ctx.workspace && lastWorld)
            {
                const uintptr_t world = g_proc->read<uintptr_t>(g_ctx.workspace.addr + Offsets::Workspace::World);
                if (world && world == lastWorld)
                    g_proc->write<float>(world + Offsets::World::Gravity, originalGravity);
            }
            wasEnabled = false;
            lastWorld = 0;
            return;
        }
        if (!g_ctx.ready || !g_ctx.workspace)
            return;
        const uintptr_t world = g_proc->read<uintptr_t>(g_ctx.workspace.addr + Offsets::Workspace::World);
        if (!world)
            return;
        if (world != lastWorld)
        {
            wasEnabled = false;
            lastWorld = world;
        }
        float cur = g_proc->read<float>(world + Offsets::World::Gravity);
        if (!wasEnabled)
        {
            if (cur > 0.0f && cur <= 2000.0f)
                originalGravity = cur;
            else
                originalGravity = 196.2f;
        }
        if (cur != settings::gravity_value)
        {
            g_proc->write<float>(world + Offsets::World::Gravity, settings::gravity_value);
        }
        wasEnabled = true;
    }
}

#include "../../../utility/cache/cache.h"
#include "../../../menu/overlay/settings.h"
#include "../../../menu/core/gui/menu.h"
#include <algorithm>
namespace thenwefuckin::misc::hipheight
{
    void run()
    {
        static bool wasEnabled = false;
        static float originalHipHeight = 0.0f;
        static uintptr_t lastHumanoid = 0;
        bool active = settings::hipheight_enabled;
        if (active && settings::hipheight_key != 0)
        {
            active = Menu::IsMenuKeyActive("##hipheight_key", settings::hipheight_key, settings::hipheight_key_mode);
        }
        if (!active && !wasEnabled)
            return;
        if (!g_proc || !g_proc->connected())
        {
            wasEnabled = false;
            return;
        }
        if (!active)
        {
            node humanoid = g_ctx.resolve_local_humanoid();
            if (humanoid)
                g_proc->write<float>(humanoid.addr + Offsets::Humanoid::HipHeight, originalHipHeight);
            wasEnabled = false;
            lastHumanoid = 0;
            return;
        }
        if (!g_ctx.ready)
            return;
        node humanoid = g_ctx.local_humanoid;
        if (!humanoid)
            return;
        if (humanoid.addr != lastHumanoid)
        {
            wasEnabled = false;
            lastHumanoid = humanoid.addr;
        }
        float cur = g_proc->read<float>(humanoid.addr + Offsets::Humanoid::HipHeight);
        if (!wasEnabled)
        {
            if (cur >= 0.0f && cur <= 50.0f)
                originalHipHeight = cur;
            else
                originalHipHeight = 0.0f;
        }
        float target = std::clamp(settings::hipheight_value, 0.0f, 20.0f);
        if (cur != target)
            g_proc->write<float>(humanoid.addr + Offsets::Humanoid::HipHeight, target);
        wasEnabled = true;
    }
}

#include "../../aim/aim.h"
#include "../../../utility/cache/cache.h"
#include "../../../menu/overlay/settings.h"
#include "../../../menu/core/gui/menu.h"
#include <Windows.h>
#include <mmsystem.h>
#include <filesystem>
#include <fstream>
#include <cmath>
#include <unordered_map>
#include <chrono>
#include <algorithm>
#pragma comment(lib, "winmm.lib")
namespace thenwefuckin::misc::hitsound
{
    static std::vector<std::string> g_sounds;
    static bool g_initialized = false;
    static void create_default_wav(const std::string& path, float freq)
    {
        uint32_t sampleRate = 44100;
        float duration = 0.12f;
        uint32_t numSamples = static_cast<uint32_t>(sampleRate * duration);
        uint32_t dataSize = numSamples * 2;
        uint32_t fileSize = 36 + dataSize;
        std::ofstream f(path, std::ios::binary);
        if (!f.is_open()) return;
        f.write("RIFF", 4);
        f.write(reinterpret_cast<const char*>(&fileSize), 4);
        f.write("WAVE", 4);
        f.write("fmt ", 4);
        uint32_t sub1 = 16;
        f.write(reinterpret_cast<const char*>(&sub1), 4);
        uint16_t audioFormat = 1;
        f.write(reinterpret_cast<const char*>(&audioFormat), 2);
        uint16_t numChannels = 1;
        f.write(reinterpret_cast<const char*>(&numChannels), 2);
        f.write(reinterpret_cast<const char*>(&sampleRate), 4);
        uint32_t byteRate = sampleRate * 2;
        f.write(reinterpret_cast<const char*>(&byteRate), 4);
        uint16_t blockAlign = 2;
        f.write(reinterpret_cast<const char*>(&blockAlign), 2);
        uint16_t bits = 16;
        f.write(reinterpret_cast<const char*>(&bits), 2);
        f.write("data", 4);
        f.write(reinterpret_cast<const char*>(&dataSize), 4);
        for (uint32_t i = 0; i < numSamples; ++i)
        {
            float t = static_cast<float>(i) / static_cast<float>(sampleRate);
            float env = expf(-t * 30.0f);
            float wave = sinf(2.0f * 3.14159265f * freq * t);
            int16_t sample = static_cast<int16_t>(wave * env * 28000.0f);
            f.write(reinterpret_cast<const char*>(&sample), 2);
        }
    }
    void refresh_sounds()
    {
        g_sounds.clear();
        std::error_code ec;
        if (!std::filesystem::exists("sounds", ec))
        {
            std::filesystem::create_directories("sounds", ec);
        }
        bool hasFiles = false;
        for (const auto& entry : std::filesystem::directory_iterator("sounds", ec))
        {
            if (entry.is_regular_file())
            {
                auto ext = entry.path().extension().string();
                std::transform(ext.begin(), ext.end(), ext.begin(), ::tolower);
                if (ext == ".wav")
                {
                    hasFiles = true;
                    break;
                }
            }
        }
        if (!hasFiles)
        {
            create_default_wav("sounds/ding.wav", 1200.0f);
            create_default_wav("sounds/bell.wav", 850.0f);
        }
        for (const auto& entry : std::filesystem::directory_iterator("sounds", ec))
        {
            if (entry.is_regular_file())
            {
                auto ext = entry.path().extension().string();
                std::transform(ext.begin(), ext.end(), ext.begin(), ::tolower);
                if (ext == ".wav")
                {
                    g_sounds.push_back(entry.path().filename().string());
                }
            }
        }
        std::sort(g_sounds.begin(), g_sounds.end());
    }
    std::vector<std::string> get_sound_list()
    {
        if (!g_initialized || g_sounds.empty())
        {
            refresh_sounds();
            g_initialized = true;
        }
        return g_sounds;
    }
    void play()
    {
        auto list = get_sound_list();
        if (list.empty())
            return;
        int idx = settings::hitsound_selected;
        if (idx < 0 || idx >= static_cast<int>(list.size()))
            idx = 0;
        std::string fullPath = "sounds/" + list[idx];
        DWORD vol16 = static_cast<DWORD>(std::clamp(settings::hitsound_volume / 100.0f, 0.0f, 1.0f) * 65535.0f);
        DWORD vol = (vol16 & 0xFFFF) | ((vol16 & 0xFFFF) << 16);
        waveOutSetVolume(0, vol);
        PlaySoundA(fullPath.c_str(), NULL, SND_FILENAME | SND_ASYNC | SND_NODEFAULT);
    }
    void open_folder()
    {
        std::error_code ec;
        if (!std::filesystem::exists("sounds", ec))
        {
            std::filesystem::create_directories("sounds", ec);
        }
        char full[MAX_PATH]{};
        GetFullPathNameA("sounds", MAX_PATH, full, NULL);
        ShellExecuteA(NULL, "open", full, NULL, NULL, SW_SHOWNORMAL);
    }
    static bool aimed_at(const node& character)
    {
        if (!character || !g_ctx.camera)
            return false;
        node head = character.find_child("Head");
        if (!head)
            return false;
        uintptr_t prim = head.primitive();
        if (!prim)
            return false;
        math::vec3 hp = g_proc->read<math::vec3>(prim + Offsets::Primitive::Position);
        if (hp.x == 0.0f && hp.y == 0.0f && hp.z == 0.0f)
            return false;
        int sw = GetSystemMetrics(SM_CXSCREEN);
        int sh = GetSystemMetrics(SM_CYSCREEN);
        if (sw <= 0 || sh <= 0)
            return false;
        math::vec2 sp{};
        if (!projection::to_screen(hp, g_ctx.view, (float)sw, (float)sh, sp))
            return false;
        float dx = sp.x - (float)sw * 0.5f;
        float dy = sp.y - (float)sh * 0.5f;
        float d = sqrtf(dx * dx + dy * dy);
        return d <= settings::aim_fov + 50.0f;
    }
    void run()
    {
        if (!settings::hitsound_enabled)
            return;
        static bool lastShootDown = false;
        bool shootDown = (GetAsyncKeyState(VK_LBUTTON) & 0x8000) != 0;
        if (settings::aim_autoshoot_key != 0 && Menu::IsKeybindDown(settings::aim_autoshoot_key))
            shootDown = true;
        bool justShot = shootDown && !lastShootDown;
        lastShootDown = shootDown;
        if (settings::hitsound_mode == 1)
        {
            if (justShot)
                play();
            return;
        }
        if (!g_ctx.ready || !g_proc || !g_proc->connected())
            return;
        {
            static auto lastScan = std::chrono::steady_clock::now() - std::chrono::seconds(1);
            auto now0 = std::chrono::steady_clock::now();
            if (std::chrono::duration_cast<std::chrono::milliseconds>(now0 - lastScan).count() < 10)
                return;
            lastScan = now0;
        }
        static std::unordered_map<uintptr_t, float> prevHp;
        static auto lastShotTime = std::chrono::steady_clock::now();
        if (shootDown)
            lastShotTime = std::chrono::steady_clock::now();
        auto now = std::chrono::steady_clock::now();
        bool shootingRecently = std::chrono::duration_cast<std::chrono::milliseconds>(now - lastShotTime).count() < 350;
        auto list = g_ctx.player_list();
        bool damageDetected = false;
        bool aimInUse = thenwefuckin::aim::debug_in_use();
        for (auto& entry : list)
        {
            if (entry.addr == g_ctx.local_player.addr)
            {
                prevHp.erase(entry.addr);
                continue;
            }
            node character{ g_proc->read<uintptr_t>(entry.addr + Offsets::Player::ModelInstance) };
            if (!character)
                continue;
            float hp = 0.0f;
            node humanoid = find_live_humanoid(character, &hp, nullptr);
            if (!humanoid)
                continue;
            auto it = prevHp.find(entry.addr);
            if (it != prevHp.end() && it->second > 0.1f && hp == 0.0f)
            {
                hp = g_proc->read<float>(humanoid.addr + Offsets::Humanoid::Health);
            }
            if (it != prevHp.end())
            {
                if (it->second > 0.1f && hp < it->second - 0.5f)
                {
                    if (shootingRecently)
                    {
                        bool mine = thenwefuckin::aim::debug_recent_player(entry.addr);
                        if (!mine && !aimInUse)
                            mine = aimed_at(character);
                        if (mine)
                            damageDetected = true;
                    }
                }
            }
            prevHp[entry.addr] = hp;
        }
        if (damageDetected)
        {
            play();
        }
        for (auto it = prevHp.begin(); it != prevHp.end();)
        {
            bool found = false;
            for (auto& p : list)
            {
                if (p.addr == it->first)
                {
                    found = true;
                    break;
                }
            }
            if (!found)
                it = prevHp.erase(it);
            else
                ++it;
        }
    }
}

#include "../../../utility/cache/cache.h"
#include "../../../menu/overlay/settings.h"
#include "../../../menu/core/gui/menu.h"
#include <Windows.h>
#include <algorithm>
namespace thenwefuckin::misc::infjump
{
    void run()
    {
        bool active = settings::infjump_enabled;
        if (active && settings::infjump_key != 0)
        {
            active = Menu::IsMenuKeyActive("##infjump_key", settings::infjump_key, settings::infjump_key_mode);
        }
        if (!active)
            return;
        if (!g_proc || !g_proc->connected() || !g_ctx.ready)
            return;
        if ((GetAsyncKeyState(VK_SPACE) & 0x8000) == 0)
            return;
        node root = g_ctx.local_root;
        if (!root)
            return;
        uintptr_t prim = root.primitive();
        if (!prim)
            return;
        float jumpPower = 50.0f;
        node humanoid = g_ctx.local_humanoid;
        if (humanoid)
        {
            float jp = g_proc->read<float>(humanoid.addr + Offsets::Humanoid::JumpPower);
            if (jp > 0.0f && jp < 1000.0f)
                jumpPower = jp;
        }
        math::vec3 vel = g_proc->read<math::vec3>(prim + Offsets::Primitive::AssemblyLinearVelocity);
        vel.y = jumpPower;
        g_proc->write<math::vec3>(prim + Offsets::Primitive::AssemblyLinearVelocity, vel);
    }
}

#include "../../../utility/cache/cache.h"
#include "../../../menu/overlay/settings.h"
#include "../../../menu/core/gui/menu.h"
namespace thenwefuckin::misc::jumppower
{
    void run()
    {
        static bool wasEnabled = false;
        static float originalJumpPower = 50.0f;
        static float originalJumpHeight = 7.2f;
        static uint8_t originalUseJumpPower = 0;
        static uintptr_t lastHumanoid = 0;
        bool active = settings::jumppower_enabled;
        if (active && settings::jumppower_key != 0)
        {
            active = Menu::IsMenuKeyActive("##jumppower_key", settings::jumppower_key, settings::jumppower_key_mode);
        }
        if (!active && !wasEnabled)
            return;
        if (!g_proc || !g_proc->connected())
        {
            wasEnabled = false;
            return;
        }
        if (!active)
        {
            node humanoid = g_ctx.resolve_local_humanoid();
            if (humanoid)
            {
                g_proc->write<uint8_t>(humanoid.addr + Offsets::Humanoid::UseJumpPower, originalUseJumpPower);
                g_proc->write<float>(humanoid.addr + Offsets::Humanoid::JumpPower, originalJumpPower);
                g_proc->write<float>(humanoid.addr + Offsets::Humanoid::JumpHeight, originalJumpHeight);
            }
            wasEnabled = false;
            lastHumanoid = 0;
            return;
        }
        if (!g_ctx.ready)
            return;
        node humanoid = g_ctx.local_humanoid;
        if (!humanoid)
            return;
        if (humanoid.addr != lastHumanoid)
        {
            wasEnabled = false;
            lastHumanoid = humanoid.addr;
        }
        if (!wasEnabled)
        {
            float jp = g_proc->read<float>(humanoid.addr + Offsets::Humanoid::JumpPower);
            float jh = g_proc->read<float>(humanoid.addr + Offsets::Humanoid::JumpHeight);
            uint8_t ujp = g_proc->read<uint8_t>(humanoid.addr + Offsets::Humanoid::UseJumpPower);
            if (jp > 0.0f && jp < 1000.0f) originalJumpPower = jp;
            if (jh > 0.0f && jh < 500.0f) originalJumpHeight = jh;
            originalUseJumpPower = ujp;
        }
        float cur = g_proc->read<float>(humanoid.addr + Offsets::Humanoid::JumpPower);
        if (cur != settings::jumppower_value)
        {
            g_proc->write<uint8_t>(humanoid.addr + Offsets::Humanoid::UseJumpPower, 1);
            g_proc->write<float>(humanoid.addr + Offsets::Humanoid::JumpPower, settings::jumppower_value);
            g_proc->write<float>(humanoid.addr + Offsets::Humanoid::JumpHeight, settings::jumppower_value * 0.144f);
        }
        wasEnabled = true;
    }
}

#include "../../../utility/cache/cache.h"
#include "../../../menu/overlay/settings.h"
#include "../../../menu/core/gui/menu.h"
namespace thenwefuckin::misc::noclip
{
    static void set_collide(node character, bool collide)
    {
        if (!character || !Offsets::Primitive::Flags)
            return;
        for (auto& part : character.children())
        {
            uintptr_t prim = part.primitive();
            if (!prim)
                continue;
            uint8_t flags = g_proc->read<uint8_t>(prim + Offsets::Primitive::Flags);
            bool has = (flags & Offsets::PrimitiveFlags::CanCollide) != 0;
            if (has == collide)
                continue;
            uint8_t next = collide
                ? static_cast<uint8_t>(flags | Offsets::PrimitiveFlags::CanCollide)
                : static_cast<uint8_t>(flags & ~Offsets::PrimitiveFlags::CanCollide);
            g_proc->write<uint8_t>(prim + Offsets::Primitive::Flags, next);
        }
    }
    void run()
    {
        static bool wasEnabled = false;
        bool active = settings::noclip_enabled;
        if (active && settings::noclip_key != 0)
        {
            active = Menu::IsMenuKeyActive("##noclip_key", settings::noclip_key, settings::noclip_key_mode);
        }
        if (!active && !wasEnabled)
            return;
        if (!g_proc || !g_proc->connected())
        {
            wasEnabled = false;
            return;
        }
        if (!g_ctx.ready)
            return;
        node character = g_ctx.get_character(g_ctx.local_player);
        if (!character)
            return;
        if (!active)
        {
            set_collide(character, true);
            wasEnabled = false;
            return;
        }
        set_collide(character, false);
        wasEnabled = true;
    }
}

#include "../../../utility/cache/cache.h"
#include "../../../menu/overlay/settings.h"
#include "../../../menu/core/gui/menu.h"
#include <algorithm>
namespace thenwefuckin::misc::nofall
{
    void run()
    {
        bool active = settings::nofall_enabled;
        if (active && settings::nofall_key != 0)
        {
            active = Menu::IsMenuKeyActive("##nofall_key", settings::nofall_key, settings::nofall_key_mode);
        }
        if (!active)
            return;
        if (!g_proc || !g_proc->connected() || !g_ctx.ready || !g_ctx.local_root)
            return;
        const uintptr_t prim = g_ctx.local_root.primitive();
        if (!prim)
            return;
        const float cap = std::clamp(settings::nofall_value, 0.0f, 200.0f);
        math::vec3 vel = g_proc->read<math::vec3>(prim + Offsets::Primitive::AssemblyLinearVelocity);
        if (vel.y < -cap)
        {
            vel.y = -cap;
            g_proc->write<math::vec3>(prim + Offsets::Primitive::AssemblyLinearVelocity, vel);
        }
    }
}

#include "../../../utility/cache/cache.h"
#include "../../../utility/global/globals.h"
#include "../../../utility/struct/offsets.h"
#include "../../../menu/overlay/settings.h"
#include <cmath>
namespace thenwefuckin::misc::spectate
{
    namespace
    {
        uintptr_t s_target = 0;

        bool target_present(uintptr_t playerAddr)
        {
            if (!playerAddr)
                return false;
            for (auto& pl : g_ctx.player_list())
            {
                if (pl.addr == playerAddr)
                    return true;
            }
            return false;
        }

        uintptr_t subject_for(uintptr_t playerAddr)
        {
            node pl{ playerAddr };
            node ch = g_ctx.get_character(pl);
            if (!ch)
                return 0;
            node hum = find_live_humanoid(ch);
            if (hum)
                return hum.addr;
            return 0;
        }

        uintptr_t local_subject()
        {
            if (g_ctx.local_humanoid)
                return g_ctx.local_humanoid.addr;
            node hum = g_ctx.resolve_local_humanoid();
            if (hum)
                return hum.addr;
            return 0;
        }

        void write_subject(uintptr_t subject)
        {
            if (!g_ctx.camera)
                return;
            g_proc->write<uintptr_t>(g_ctx.camera.addr + Offsets::Camera::CameraSubject, subject);
        }
    }

    void toggle(uintptr_t playerAddr)
    {
        if (!playerAddr)
            return;
        if (s_target == playerAddr)
        {
            stop();
            return;
        }
        if (g_ctx.local_player && playerAddr == g_ctx.local_player.addr)
        {
            stop();
            return;
        }
        s_target = playerAddr;

        settings::freecam_enabled = false;
        if (g_proc && g_proc->connected() && g_ctx.ready && g_ctx.camera)
        {
            uintptr_t subj = subject_for(s_target);
            if (subj)
                write_subject(subj);
        }
    }

    void stop()
    {
        if (!s_target)
            return;
        s_target = 0;
        if (g_proc && g_proc->connected() && g_ctx.ready && g_ctx.camera)
        {
            uintptr_t back = local_subject();
            if (back)
                write_subject(back);
        }
    }

    bool active()
    {
        return s_target != 0;
    }

    bool is_spectating(uintptr_t playerAddr)
    {
        return playerAddr != 0 && s_target == playerAddr;
    }

    uintptr_t target()
    {
        return s_target;
    }

    bool teleport_to(uintptr_t playerAddr)
    {
        if (!playerAddr || !g_proc || !g_proc->connected() || !g_ctx.ready)
            return false;

        if (s_target)
            stop();
        node pl{ playerAddr };
        node ch = g_ctx.get_character(pl);
        if (!ch)
            return false;
        node anchor = ch.find_child("HumanoidRootPart");
        if (!anchor)
            anchor = ch.find_child("Head");
        if (!anchor)
            anchor = ch.find_child("Torso");
        if (!anchor)
            anchor = ch.find_child("UpperTorso");
        if (!anchor)
            return false;
        uintptr_t anchorPrim = anchor.primitive();
        if (!anchorPrim)
            return false;
        math::vec3 dst = g_proc->read<math::vec3>(anchorPrim + Offsets::Primitive::Position);
        if (dst.x == 0.0f && dst.y == 0.0f && dst.z == 0.0f)
            return false;
        if (!g_ctx.local_root)
            return false;
        uintptr_t myPrim = g_ctx.local_root.primitive();
        if (!myPrim)
            return false;

        math::vec3 land{ dst.x + 3.0f, dst.y + 4.0f, dst.z + 3.0f };
        g_proc->write<math::vec3>(myPrim + Offsets::Primitive::Position, land);
        math::vec3 zero{};
        g_proc->write<math::vec3>(myPrim + Offsets::Primitive::AssemblyLinearVelocity, zero);
        g_proc->write<math::vec3>(myPrim + Offsets::Primitive::AssemblyAngularVelocity, zero);
        return true;
    }

    void run()
    {
        if (!s_target)
            return;
        if (!g_proc || !g_proc->connected())
        {
            s_target = 0;
            return;
        }
        if (!g_ctx.ready || !g_ctx.camera)
            return;

        if (settings::freecam_enabled)
            return;
        if (g_ctx.local_player && s_target == g_ctx.local_player.addr)
        {
            s_target = 0;
            return;
        }
        if (!target_present(s_target))
        {
            stop();
            return;
        }
        uintptr_t subj = subject_for(s_target);
        if (!subj)
            return;
        write_subject(subj);
    }
}

#include "../../../utility/cache/cache.h"
#include "../../../menu/overlay/settings.h"
#include "../../../menu/core/gui/menu.h"
namespace thenwefuckin::misc::walkspeed
{
    void run()
    {
        static bool wasEnabled = false;
        static float originalWalkSpeed = 16.0f;
        static uintptr_t lastHumanoid = 0;
        bool active = settings::walkspeed_enabled;
        if (active && settings::walkspeed_key != 0)
        {
            active = Menu::IsMenuKeyActive("##walkspeed_key", settings::walkspeed_key, settings::walkspeed_key_mode);
        }
        if (!active && !wasEnabled)
            return;
        if (!g_proc || !g_proc->connected())
        {
            wasEnabled = false;
            return;
        }
        if (!active)
        {
            node humanoid = g_ctx.resolve_local_humanoid();
            if (humanoid)
            {
                g_proc->write<float>(humanoid.addr + Offsets::Humanoid::Walkspeed, originalWalkSpeed);
                if (Offsets::Humanoid::WalkspeedCheck)
                    g_proc->write<float>(humanoid.addr + Offsets::Humanoid::WalkspeedCheck, originalWalkSpeed);
            }
            wasEnabled = false;
            lastHumanoid = 0;
            return;
        }
        if (!g_ctx.ready)
            return;
        node humanoid = g_ctx.local_humanoid;
        if (!humanoid)
            return;
        if (humanoid.addr != lastHumanoid)
        {
            wasEnabled = false;
            lastHumanoid = humanoid.addr;
        }
        float cur = g_proc->read<float>(humanoid.addr + Offsets::Humanoid::Walkspeed);
        if (!wasEnabled)
        {
            if (cur > 0.0f && cur <= 100.0f)
                originalWalkSpeed = cur;
            else
                originalWalkSpeed = 16.0f;
        }
        if (cur != settings::walkspeed_value)
        {
            g_proc->write<float>(humanoid.addr + Offsets::Humanoid::Walkspeed, settings::walkspeed_value);
            if (Offsets::Humanoid::WalkspeedCheck)
                g_proc->write<float>(humanoid.addr + Offsets::Humanoid::WalkspeedCheck, settings::walkspeed_value);
        }
        wasEnabled = true;
    }
}

#include "../../../utility/cache/cache.h"
#include "../../../menu/overlay/settings.h"
#include "../../../menu/core/gui/menu.h"
#include <Windows.h>
#include <cmath>
#include <algorithm>
namespace thenwefuckin::misc::zoom
{
    namespace
    {
        bool s_keyPrev = false;
        bool s_keyToggled = false;
        bool s_wasEnabled = false;
        float s_originalStored = 0.0f;
        bool s_haveOriginalBase = false;
        uintptr_t s_lastCamera = 0;
    }
    static inline float deg_to_stored(float deg)
    {
        return std::tan((deg * 3.14159265358979323846f / 180.f) * 0.5f);
    }
    bool worker_key_down(int key)
    {
        if (key <= 0) return false;
        int vk = Menu::ImGuiKeyToVirtualKey(key);
        if (vk != 0) return (GetAsyncKeyState(vk) & 0x8000) != 0;
        return false;
    }
    bool worker_want_active()
    {
        if (!settings::zoom_enabled)
        {
            s_keyPrev = false;
            s_keyToggled = false;
            return false;
        }
        int key = settings::zoom_key;
        int mode = settings::zoom_key_mode;
        if (mode == 0) return true;
        if (key <= 0) return false;
        bool down = worker_key_down(key);
        if (mode == 2) return down;
        if (down && !s_keyPrev) s_keyToggled = !s_keyToggled;
        s_keyPrev = down;
        return s_keyToggled;
    }
    bool is_active()
    {
        return s_wasEnabled;
    }
    void tick_fast(bool want)
    {
        if (!want && !s_wasEnabled)
            return;
        if (!g_proc || !g_proc->connected())
        {
            s_wasEnabled = false;
            return;
        }
        if (!want)
        {
            node cam = g_ctx.resolve_camera();
            if (cam)
                g_proc->write<float>(cam.addr + Offsets::Camera::FieldOfView, s_haveOriginalBase ? s_originalStored : deg_to_stored(70.0f));
            s_wasEnabled = false;
            s_lastCamera = 0;
            return;
        }
        if (!g_ctx.ready || !g_ctx.camera)
            return;
        if (g_ctx.camera.addr != s_lastCamera)
        {
            s_wasEnabled = false;
            s_lastCamera = g_ctx.camera.addr;
        }
        float targetDeg = std::clamp(settings::zoom_value, 5.0f, 60.0f);
        float targetStored = deg_to_stored(targetDeg);
        if (!s_wasEnabled)
        {
            float curStored = g_proc->read<float>(g_ctx.camera.addr + Offsets::Camera::FieldOfView);
            if (curStored > 0.05f && curStored < 5.0f)
            {
                s_originalStored = curStored;
                s_haveOriginalBase = true;
            }
        }
        g_proc->write<float>(g_ctx.camera.addr + Offsets::Camera::FieldOfView, targetStored);
        s_wasEnabled = true;
    }
}

#include "../../visual/core/visual.h"
namespace thenwefuckin::misc
{
    void run()
    {
        walkspeed::run();
        jumppower::run();
        gravity::run();
        antiafk::run();
        nofall::run();
        hitsound::run();
        noclip::run();
        fly::run();
        spectate::run();
        hipheight::run();
        infjump::run();
        world::time::run();
    }
}

