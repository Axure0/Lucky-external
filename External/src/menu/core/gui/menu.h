#pragma once


#ifndef IMGUI_DEFINE_MATH_OPERATORS
#define IMGUI_DEFINE_MATH_OPERATORS
#endif
#include <algorithm>
#include <cctype>
#include <cstdint>
#include <cfloat>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <cstdlib>
#include <ctime>
#include <string>
#include <vector>
#include <unordered_map>
#include <limits>
#include <mutex>
#include <shlobj.h>
#include <shellapi.h>
#include <mmsystem.h>
#include <dwmapi.h>
#ifdef _MSC_VER
#pragma comment(lib, "dwmapi.lib")
#pragma comment(lib, "shell32.lib")
#endif
#include "../../imgui/imgui.h"
#include "../../imgui/imgui_internal.h"
#include "../../../utility/global/globals.h"
#include "../../../utility/logger/logger.h"
#include "../overlay/overlay.h"
#include "resources/font.h"
#include "../../../menu/overlay/settings.h"
#include "../../../features/visual/core/visual.h"
#include "../../../features/misc/core/misc.h"
#include "./mascot.h"
#include "features/aim/aim.h"
#include "../../../features/lua/lua_editor.h"
#include "../../../features/lua/vm/lua_vm.h"
#include "../../../utility/cache/cache.h"
namespace S = thenwefuckin::settings;
namespace V = thenwefuckin::visual;
namespace Menu
{
    // Shared registry for color-picker rainbow animation. Alpha is intentionally preserved.
    inline std::unordered_map<float*, float> g_rainbowColors;

    inline void TickRainbowColors()
    {
        const float t = static_cast<float>(ImGui::GetTime());
        for (auto& entry : g_rainbowColors)
        {
            float* rgba = entry.first;
            if (!rgba) continue;
            const float hue = std::fmod(t * 0.14f + entry.second, 1.0f);
            ImGui::ColorConvertHSVtoRGB(hue, 1.0f, 1.0f, rgba[0], rgba[1], rgba[2]);
        }
    }

    inline bool IsRainbow(const float* rgba)
    {
        return rgba && g_rainbowColors.find(const_cast<float*>(rgba)) != g_rainbowColors.end();
    }

    inline void ToggleRainbow(float* rgba)
    {
        if (!rgba) return;
        const auto it = g_rainbowColors.find(rgba);
        if (it != g_rainbowColors.end())
        {
            g_rainbowColors.erase(it);
            return;
        }

        float hue = 0.0f, saturation = 0.0f, value = 0.0f;
        ImGui::ColorConvertRGBtoHSV(rgba[0], rgba[1], rgba[2], hue, saturation, value);
        g_rainbowColors[rgba] = hue - std::fmod(static_cast<float>(ImGui::GetTime()) * 0.14f, 1.0f);
    }
    inline void OpenFontsFolder()
    {
        char docs[MAX_PATH]{};
        if (SHGetFolderPathA(nullptr, CSIDL_PERSONAL, nullptr, SHGFP_TYPE_CURRENT, docs) != S_OK)
            return;
        const std::string root = std::string(docs) + "\\Matcha";
        const std::string folder = root + "\\Fonts";
        CreateDirectoryA(root.c_str(), nullptr);
        CreateDirectoryA(folder.c_str(), nullptr);
        ShellExecuteA(nullptr, "open", folder.c_str(), nullptr, nullptr, SW_SHOWNORMAL);
    }
    inline int g_activeTab = 0;
    inline bool g_navBarHov = false;
    inline bool g_navHidden = false;
    inline bool g_settingsOpen = false;
    inline float g_setAnim = 0.0f;
    inline ImVec2 g_setPos = ImVec2(-1.0f, -1.0f);
    inline ImVec2 g_setSize = ImVec2(400.0f, 440.0f);
    inline bool g_setDragging = false;
    inline ImVec2 g_setDragOff = ImVec2(0.0f, 0.0f);
    inline bool g_themeOpen = false;
    inline float g_themeAnim = 0.0f;
    inline ImVec2 g_themePos = ImVec2(-1.0f, -1.0f);
    inline ImVec2 g_themeSize = ImVec2(392.0f, 525.0f);
    inline bool g_themeDragging = false;
    inline ImVec2 g_themeDragOff = ImVec2(0.0f, 0.0f);
    inline bool g_explorerOpen = false;
    inline ImVec2 g_explorerPos = ImVec2(-1.0f, -1.0f);
    inline ImVec2 g_explorerSize = ImVec2(680.0f, 560.0f);
    inline bool g_explorerDragging = false;
    inline ImVec2 g_explorerDragOff = ImVec2(0.0f, 0.0f);
    inline bool g_playerPreviewOpen = false;
    inline ImVec2 g_playerPreviewPos = ImVec2(-1.0f, -1.0f);
    inline ImVec2 g_playerPreviewSize = ImVec2(280.0f, 380.0f);
    inline bool g_playerPreviewDragging = false;
    inline ImVec2 g_playerPreviewDragOff = ImVec2(0.0f, 0.0f);
    inline bool g_playersOpen = false;
    inline ImVec2 g_playersPos = ImVec2(-1.0f, -1.0f);
    inline ImVec2 g_playersSize = ImVec2(980.0f, 700.0f);
    inline bool g_playersGrid = false;
    inline bool g_playersOnlyPriority = false;
    inline bool g_playersOnlyWhitelist = false;
    inline char g_playersSearch[96] = "";
    inline bool g_playersDragging = false;
    inline ImVec2 g_playersDragOff = ImVec2(0.0f, 0.0f);
    inline bool g_luaOpen = false;
    inline ImVec2 g_luaPos = ImVec2(-1.0f, -1.0f);
    inline ImVec2 g_luaSize = ImVec2(560.0f, 520.0f);
    inline bool g_luaDragging = false;
    inline ImVec2 g_luaDragOff = ImVec2(0.0f, 0.0f);
    inline bool g_previewSpin = false;
    inline bool g_previewAnimateHp = true;
    inline ImVec2 g_pos = ImVec2(-1.0f, -1.0f);
    inline float g_menuAnim = 0.0f;
    inline bool g_dragging = false;
    inline ImVec2 g_dragOff = ImVec2(0.0f, 0.0f);
    inline ImVec2 g_menuSize = ImVec2(590.0f, 777.0f);
    inline bool g_menuResizing = false;
    inline bool g_menuTransparency = false;
    inline bool g_menuGlow = true;
    inline float g_glowIntensity = 0.88f;
    inline bool g_menuGradient = true;
    inline bool g_sectionGradient = true;
    inline float g_gradientStrength = 0.52f;
    inline bool g_hoverOutlineGlow = true;
    inline float g_hoverGlowIntensity = 0.72f;
    inline bool g_textGradient = true;
    inline ImVec4 g_textGradientSecond = ImVec4(1.0f, 0.81f, 0.92f, 1.0f);
    inline bool g_preserveLoadedGradient = false;
    inline float g_menuNativeFontPx = 13.0f;

    inline bool g_accentGradient = true;
    inline ImVec4 g_accentSecond = ImVec4(1.0f, 0.80f, 0.90f, 1.0f);
    inline ImVec4 g_backgroundGradientTop = ImVec4(0.085f, 0.045f, 0.095f, 1.0f);
    inline ImVec4 g_backgroundGradientBottom = ImVec4(0.016f, 0.012f, 0.027f, 1.0f);
    inline ImVec4 g_sectionGradientTop = ImVec4(0.13f, 0.07f, 0.135f, 1.0f);
    inline ImVec4 g_sectionGradientBottom = ImVec4(0.036f, 0.028f, 0.052f, 1.0f);
    inline bool g_overlayBlur = true;
    inline float g_overlayDimStrength = 0.27f;
    inline bool g_menuFontOverride = false;
    inline float g_menuFontExtraPx = 0.0f;
    inline float MenuBodyFontPx() { return 10.0f + (g_menuFontOverride ? g_menuFontExtraPx : 0.0f); }
    inline float MenuChromeFontPx() { return 10.0f + (g_menuFontOverride ? g_menuFontExtraPx : 0.0f); }
    inline float MenuSubtabFontPx() { return 10.0f + (g_menuFontOverride ? g_menuFontExtraPx : 0.0f); }
    inline float MenuScale(); // Defined below, shared by the main and auxiliary windows.
    inline float OverlayFontPx() { return MenuBodyFontPx() * MenuScale(); }
    inline float TargetHudFontPx() { return (13.0f + (g_menuFontOverride ? g_menuFontExtraPx : 0.0f)) * MenuScale(); }


    using OverlayBlurDrawFn = void (*)(ImDrawList*, ImVec2, ImVec2, float);
    inline OverlayBlurDrawFn g_overlayBlurDraw = nullptr;
    inline void SetOverlayBlurRenderer(OverlayBlurDrawFn callback) { g_overlayBlurDraw = callback; }


    inline bool g_customCrosshair = false;
    inline bool g_crosshairFollowMouse = false;
    inline int g_crosshairShape = 0;
    inline bool g_crosshairDot = false;
    inline int g_crosshairDotShape = 0;
    inline float g_crosshairDotSize = 2.0f;
    inline bool g_crosshairSpin = false;
    inline float g_crosshairSpinSpeed = 85.0f;
    inline float g_crosshairGap = 5.0f;
    inline float g_crosshairLength = 9.0f;
    inline float g_crosshairThickness = 2.0f;
    inline bool g_crosshairGlow = true;
    inline float g_crosshairGlowIntensity = 0.95f;
    inline bool g_crosshairGradient = true;
    inline bool g_crosshairOutline = true;
    inline ImVec4 g_crosshairColor = ImVec4(0.97f, 0.61f, 0.78f, 1.0f);
    inline ImVec4 g_crosshairSecondColor = ImVec4(0.96f, 0.86f, 0.94f, 1.0f);
    inline bool g_crosshairShowTarget = false;
    inline bool g_crosshairShowText = false;
    inline char g_crosshairText[128] = "";
    inline bool g_crosshairLabelMatchName = true;
    inline int g_crosshairLabelFont = 0;
    inline float g_crosshairLabelFontSize = 13.0f;
    inline bool g_crosshairLabelGradient = true;
    inline float g_crosshairLabelGradientEnd[4] = { 1.0f, 0.35f, 0.67f, 1.0f };
    inline int g_menuFontChoice = -1;

    inline int g_menuScaleChoice = 2;
    inline constexpr float kMenuScales[] = { 0.65f, 0.75f, 1.0f, 1.20f, 1.50f };
    inline constexpr const char* kMenuScaleLabels[] = { "65%", "75%", "100%", "120%", "150%" };
    inline float MenuScale() { return kMenuScales[std::clamp(g_menuScaleChoice, 0, 4)]; }
    inline float g_menuFrameScale = 1.0f;
    inline float UiPx(float value) { return value * g_menuFrameScale; }
    inline ImVec2 g_menuLogicalSize = ImVec2(590.0f, 777.0f);
    inline bool g_menuScaleInitialized = false;
    inline bool g_menuPositionInitialized = false;
    inline bool g_espTextDefaultsPending = true;
    inline bool g_espOutlineDefaultsPending = true;
    struct DocumentFontEntry { std::string label; ImFont* font = nullptr; };
    inline std::vector<DocumentFontEntry> g_documentFonts;

    inline bool IsProggyTinyName(const char* name)
    {
        if (!name) return false;
        std::string normal;
        for (const unsigned char* p = (const unsigned char*)name; *p; ++p)
            if (std::isalnum(*p)) normal.push_back((char)std::tolower(*p));
        return normal.find("proggytiny") != std::string::npos;
    }

    inline int DefaultMenuFontChoice()
    {
        for (size_t i = 0; i < g_documentFonts.size(); ++i)
            if (IsProggyTinyName(g_documentFonts[i].label.c_str())) return (int)i + 5;
        for (int i = 0; i < 5; ++i)
            if (IsProggyTinyName(MatchaMenuFonts::labels[i])) return i;
        return 0;
    }


    inline int RegisterDocumentFontsBeforeAtlasBuild(ImGuiIO& io)
    {
        if (!g_documentFonts.empty() || !io.Fonts) return (int)g_documentFonts.size();
        char docs[MAX_PATH] = {};
        if (SHGetFolderPathA(nullptr, CSIDL_PERSONAL, nullptr, SHGFP_TYPE_CURRENT, docs) != S_OK)
            return 0;
        const std::string dir = std::string(docs) + "\\Matcha\\Fonts\\";
        for (const char* mask : { "*.ttf", "*.otf" })
        {
            WIN32_FIND_DATAA entry = {};
            HANDLE find = FindFirstFileA((dir + mask).c_str(), &entry);
            if (find == INVALID_HANDLE_VALUE) continue;
            do
            {
                if ((entry.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) != 0) continue;
                if (g_documentFonts.size() >= 40) break;
                ImFontConfig cfg = {};
                cfg.OversampleH = 2;
                cfg.OversampleV = 2;

                const std::string fullPath = dir + entry.cFileName;
                ImFont* loaded = io.Fonts->AddFontFromFileTTF(fullPath.c_str(), IsProggyTinyName(entry.cFileName) ? 10.0f : 17.0f, &cfg);
                if (loaded) g_documentFonts.push_back({ entry.cFileName, loaded });
            } while (FindNextFileA(find, &entry));
            FindClose(find);
        }
        if (g_menuFontChoice < 0) g_menuFontChoice = DefaultMenuFontChoice();
        return (int)g_documentFonts.size();
    }
    inline ImFont* SelectedMenuFont()
    {
        if (g_menuFontChoice < 0) g_menuFontChoice = DefaultMenuFontChoice();
        if (g_menuFontChoice >= 5)
        {
            const int idx = g_menuFontChoice - 5;
            return idx >= 0 && idx < (int)g_documentFonts.size() ? g_documentFonts[idx].font : nullptr;
        }
        return MatchaMenuFonts::Get(std::clamp(g_menuFontChoice, 0, 4));
    }
    inline bool g_textOutline = true;
    inline bool g_checkbox1 = false;
    inline bool g_checkbox2 = false;
    inline bool g_checkbox3 = false;
    inline bool g_checkbox4 = false;
    inline bool g_checkbox5 = false;
    inline bool g_subOption1 = false;
    inline bool g_watermark = true;
    inline bool g_watermarkFps = true;
    inline bool g_watermarkPlayers = true;
    inline bool g_watermarkDate = false;
    inline bool g_keybinds = false;
    inline ImVec2 g_bindsPos = ImVec2(20.0f, 260.0f);
    inline ImVec2 g_bindsSize = ImVec2(146.0f, 23.0f);
    inline bool g_bindsDragging = false;
    inline ImVec2 g_bindsDragOff = ImVec2(0.0f, 0.0f);
    inline ImVec2 g_targetHudPos = ImVec2(-1.0f, -1.0f);
    inline ImVec2 g_targetHudSize = ImVec2(322.0f, 124.0f);
    inline bool g_targetHudDragging = false;
    inline ImVec2 g_targetHudDragOff = ImVec2(0.0f, 0.0f);
    inline bool g_internalDebug = false;
    inline double g_dbgMsRefresh = 0.0;
    inline double g_dbgMsPf = 0.0;
    inline double g_dbgMsMenu = 0.0;
    inline double g_dbgMsAim = 0.0;
    inline double g_dbgMsVisual = 0.0;
    inline double g_dbgMsMisc = 0.0;
    inline ImVec2 g_debugPos = ImVec2(20.0f, 520.0f);
    inline ImVec2 g_debugSize = ImVec2(270.0f, 180.0f);
    inline bool g_debugDragging = false;
    inline ImVec2 g_debugDragOff = ImVec2(0.0f, 0.0f);
    inline bool g_movement = false;
    inline bool g_movementVelocityOpt = true;
    inline bool g_movementGraphOpt = true;
    inline bool g_movementKeysOpt = true;
    inline float g_movementVelocity = -1.0f;
    inline ImVec2 g_movementPos = ImVec2(20.0f, 320.0f);
    inline ImVec2 g_movementSize = ImVec2(190.0f, 190.0f);
    inline bool g_movementDragging = false;
    inline ImVec2 g_movementDragOff = ImVec2(0.0f, 0.0f);
    inline int g_keybind1_key = 0;
    inline int g_keybind1_mode = 0;
    inline int g_slider1 = 50;
    inline int g_sliderMin = 20;
    inline int g_sliderMax = 80;
    inline int g_dropdown1 = (1 << 0);
    inline char g_textinput1[64] = "";
    inline char g_configName[64] = "default";

    inline ImVec4 g_color1 = ImVec4(239.0f / 255.0f, 158.0f / 255.0f, 194.0f / 255.0f, 1.0f);
    inline ImVec4 g_colorTeam = ImVec4(83.0f / 255.0f, 153.0f / 255.0f, 98.0f / 255.0f, 1.0f);
    inline ImVec4 g_colorEnemy = ImVec4(195.0f / 255.0f, 75.0f / 255.0f, 75.0f / 255.0f, 1.0f);
    inline int g_themeMask = (1 << 0);
    inline ImVec4 g_accent1 = ImVec4(239.0f / 255.0f, 158.0f / 255.0f, 194.0f / 255.0f, 1.0f);
    inline ImVec4 g_colFrame = ImVec4(8.0f / 255.0f, 7.0f / 255.0f, 11.0f / 255.0f, 1.0f);
    inline ImVec4 g_colGroup = ImVec4(15.0f / 255.0f, 13.0f / 255.0f, 19.0f / 255.0f, 1.0f);
    inline ImVec4 g_colCtrl = ImVec4(24.0f / 255.0f, 21.0f / 255.0f, 29.0f / 255.0f, 1.0f);
    inline ImVec4 g_colCtrlHov = ImVec4(39.0f / 255.0f, 32.0f / 255.0f, 44.0f / 255.0f, 1.0f);
    inline ImVec4 g_colBorder = ImVec4(77.0f / 255.0f, 55.0f / 255.0f, 70.0f / 255.0f, 0.72f);
    inline ImVec4 g_colControlBorder = ImVec4(84.0f / 255.0f, 65.0f / 255.0f, 81.0f / 255.0f, 0.75f);
    inline ImVec4 g_colChrome = ImVec4(5.0f / 255.0f, 4.0f / 255.0f, 7.0f / 255.0f, 1.0f);
    inline ImVec4 g_colText = ImVec4(245.0f / 255.0f, 234.0f / 255.0f, 241.0f / 255.0f, 1.0f);
    inline ImVec4 g_colTextDim = ImVec4(173.0f / 255.0f, 153.0f / 255.0f, 169.0f / 255.0f, 1.0f);
    inline const char* g_activeBindId = nullptr;
    inline int g_bindStartFrame = 0;
    inline bool g_menuToggleRebindPending = false; // Block a newly captured toggle key until released.
    inline bool g_inQuestionPopup = false;
    inline bool g_modalAtFrameStart = false;
    inline bool IsModalActive()
    {
        if (g_inQuestionPopup) return false;
        if (g_modalAtFrameStart) return true;
        if (g_activeBindId != nullptr) return true;
        return ImGui::IsPopupOpen(nullptr, ImGuiPopupFlags_AnyPopup);
    }
    inline ImU32 AccentU32() { return ImGui::ColorConvertFloat4ToU32(g_accent1); }
    inline ImU32 AccentDimU32()
    {
        int r = (int)(g_accent1.x * 178.0f);
        int g = (int)(g_accent1.y * 178.0f);
        int b = (int)(g_accent1.z * 178.0f);
        if (r < 0) r = 0; if (r > 255) r = 255;
        if (g < 0) g = 0; if (g > 255) g = 255;
        if (b < 0) b = 0; if (b > 255) b = 255;
        return IM_COL32(r, g, b, 255);
    }
    inline ImU32 FrameU32() { return ImGui::ColorConvertFloat4ToU32(g_colFrame); }
    inline ImU32 ChromeU32()
    {
        ImVec4 c = g_colChrome;

        if (g_menuTransparency) c.w *= 0.72f;
        return ImGui::ColorConvertFloat4ToU32(c);
    }
    inline ImU32 ControlBorderU32() { return ImGui::ColorConvertFloat4ToU32(g_colControlBorder); }
    inline ImVec4 SectionOutlineColor()
    {

        return ImVec4(g_accent1.x, g_accent1.y, g_accent1.z, 0.14f);
    }
    inline ImU32 SectionOutlineU32() { return ImGui::ColorConvertFloat4ToU32(SectionOutlineColor()); }
    inline ImU32 SurfaceU32() { return ImGui::ColorConvertFloat4ToU32(ImVec4(g_colFrame.x, g_colFrame.y, g_colFrame.z, (g_menuTransparency ? 0.82f : 1.0f))); }
    inline ImU32 GroupU32() { return ImGui::ColorConvertFloat4ToU32(g_colGroup); }
    inline ImU32 CtrlBgU32() { return ImGui::ColorConvertFloat4ToU32(g_colCtrl); }
    inline ImU32 CtrlHovU32() { return ImGui::ColorConvertFloat4ToU32(g_colCtrlHov); }
    inline ImU32 BorderU32() { return ImGui::ColorConvertFloat4ToU32(g_colBorder); }
    inline ImU32 TextU32() { return ImGui::ColorConvertFloat4ToU32(g_colText); }
    inline ImU32 TextDimU32() { return ImGui::ColorConvertFloat4ToU32(g_colTextDim); }
    inline ImU32 BrightenU32(const ImVec4& c, float f)
    {
        int r = (int)(c.x * 255.0f * f);
        int g = (int)(c.y * 255.0f * f);
        int b = (int)(c.z * 255.0f * f);
        if (r < 0) r = 0; if (r > 255) r = 255;
        if (g < 0) g = 0; if (g > 255) g = 255;
        if (b < 0) b = 0; if (b > 255) b = 255;
        return IM_COL32(r, g, b, 255);
    }
    inline ImU32 BorderHovU32() { return BrightenU32(g_colBorder, 1.2f); }
    inline ImU32 FadeU32(ImU32 col, float mul)
    {
        if (mul < 0.0f) mul = 0.0f;
        if (mul > 1.0f) mul = 1.0f;
        ImVec4 c = ImGui::ColorConvertU32ToFloat4(col);
        c.w *= mul;
        if (c.w < 0.0f) c.w = 0.0f;
        if (c.w > 1.0f) c.w = 1.0f;
        return ImGui::ColorConvertFloat4ToU32(c);
    }
    inline void DrawGlowLine(ImDrawList* dl, float x0, float x1, float y, ImU32 col)
    {
        float xi0 = floorf(x0);
        float xi1 = floorf(x1);
        if (xi1 <= xi0 + 1.0f || !dl)
            return;
        ImVec4 c = ImGui::ColorConvertU32ToFloat4(col);
        ImU32 soft0 = ImGui::ColorConvertFloat4ToU32(ImVec4(c.x, c.y, c.z, 0.10f));
        ImU32 soft1 = ImGui::ColorConvertFloat4ToU32(ImVec4(c.x, c.y, c.z, 0.18f));
        dl->AddRectFilled(ImVec2(xi0, floorf(y - 2.0f)), ImVec2(xi1, floorf(y + 3.0f)), soft0);
        dl->AddRectFilled(ImVec2(xi0, floorf(y - 1.0f)), ImVec2(xi1, floorf(y + 2.0f)), soft1);
        const int segs = 24;
        float w = xi1 - xi0;
        float yc = floorf(y);
        for (int i = 0; i < segs; i++)
        {
            float t0 = (float)i / (float)segs;
            float t1 = (float)(i + 1) / (float)segs;
            float a0 = sinf(t0 * 3.14159265f);
            float a1 = sinf(t1 * 3.14159265f);
            float am = (a0 + a1) * 0.5f;
            am *= am;
            if (am < 0.02f)
                continue;
            dl->AddRectFilled(ImVec2(xi0 + t0 * w, yc), ImVec2(xi0 + t1 * w, yc + 1.0f), FadeU32(col, am));
        }
    }
    inline ImU32 AccentLightU32() { return BrightenU32(g_accent1, 1.18f); }
    inline ImU32 AccentAlphaU32(int a)
    {
        int r = (int)(g_accent1.x * 255.0f);
        int g = (int)(g_accent1.y * 255.0f);
        int b = (int)(g_accent1.z * 255.0f);
        if (r < 0) r = 0; if (r > 255) r = 255;
        if (g < 0) g = 0; if (g > 255) g = 255;
        if (b < 0) b = 0; if (b > 255) b = 255;
        if (a < 0) a = 0; if (a > 255) a = 255;
        return IM_COL32(r, g, b, a);
    }

    inline void ResetThemeColors()
    {
        g_accent1 = ImVec4(239.0f / 255.0f, 158.0f / 255.0f, 194.0f / 255.0f, 1.0f);
        g_color1 = g_accent1;
        g_colFrame = ImVec4(8.0f / 255.0f, 7.0f / 255.0f, 11.0f / 255.0f, 1.0f);
        g_colGroup = ImVec4(15.0f / 255.0f, 13.0f / 255.0f, 19.0f / 255.0f, 1.0f);
        g_colCtrl = ImVec4(24.0f / 255.0f, 21.0f / 255.0f, 29.0f / 255.0f, 1.0f);
        g_colCtrlHov = ImVec4(39.0f / 255.0f, 32.0f / 255.0f, 44.0f / 255.0f, 1.0f);
        g_colBorder = ImVec4(77.0f / 255.0f, 55.0f / 255.0f, 70.0f / 255.0f, 0.72f);
        g_colControlBorder = ImVec4(84.0f / 255.0f, 65.0f / 255.0f, 81.0f / 255.0f, 0.75f);
        g_colChrome = ImVec4(5.0f / 255.0f, 4.0f / 255.0f, 7.0f / 255.0f, 1.0f);
        g_colText = ImVec4(245.0f / 255.0f, 234.0f / 255.0f, 241.0f / 255.0f, 1.0f);
        g_colTextDim = ImVec4(173.0f / 255.0f, 153.0f / 255.0f, 169.0f / 255.0f, 1.0f);
    }
    inline void ApplyThemePalette(int sel)
    {
        ResetThemeColors();
        if (sel == 1)
        {
            g_accent1 = ImVec4(56.0f / 255.0f, 189.0f / 255.0f, 248.0f / 255.0f, 1.0f);
            g_colFrame = ImVec4(40.0f / 255.0f, 48.0f / 255.0f, 64.0f / 255.0f, 1.0f);
            g_colGroup = ImVec4(50.0f / 255.0f, 60.0f / 255.0f, 80.0f / 255.0f, 1.0f);
            g_colCtrl = ImVec4(26.0f / 255.0f, 32.0f / 255.0f, 44.0f / 255.0f, 1.0f);
            g_colCtrlHov = ImVec4(36.0f / 255.0f, 44.0f / 255.0f, 60.0f / 255.0f, 1.0f);
            g_colBorder = ImVec4(95.0f / 255.0f, 120.0f / 255.0f, 160.0f / 255.0f, 1.0f);
            g_colText = ImVec4(235.0f / 255.0f, 240.0f / 255.0f, 255.0f / 255.0f, 1.0f);
            g_colTextDim = ImVec4(175.0f / 255.0f, 175.0f / 255.0f, 180.0f / 255.0f, 1.0f);
        }
        else if (sel == 2)
        {
            g_accent1 = ImVec4(170.0f / 255.0f, 130.0f / 255.0f, 255.0f / 255.0f, 1.0f);
            g_colFrame = ImVec4(48.0f / 255.0f, 40.0f / 255.0f, 64.0f / 255.0f, 1.0f);
            g_colGroup = ImVec4(60.0f / 255.0f, 50.0f / 255.0f, 80.0f / 255.0f, 1.0f);
            g_colCtrl = ImVec4(32.0f / 255.0f, 26.0f / 255.0f, 44.0f / 255.0f, 1.0f);
            g_colCtrlHov = ImVec4(44.0f / 255.0f, 36.0f / 255.0f, 60.0f / 255.0f, 1.0f);
            g_colBorder = ImVec4(120.0f / 255.0f, 95.0f / 255.0f, 160.0f / 255.0f, 1.0f);
            g_colText = ImVec4(240.0f / 255.0f, 235.0f / 255.0f, 255.0f / 255.0f, 1.0f);
            g_colTextDim = ImVec4(170.0f / 255.0f, 150.0f / 255.0f, 190.0f / 255.0f, 1.0f);
        }
        else if (sel == 3)
        {
            g_accent1 = ImVec4(90.0f / 255.0f, 210.0f / 255.0f, 140.0f / 255.0f, 1.0f);
            g_colFrame = ImVec4(40.0f / 255.0f, 60.0f / 255.0f, 50.0f / 255.0f, 1.0f);
            g_colGroup = ImVec4(50.0f / 255.0f, 78.0f / 255.0f, 62.0f / 255.0f, 1.0f);
            g_colCtrl = ImVec4(26.0f / 255.0f, 42.0f / 255.0f, 32.0f / 255.0f, 1.0f);
            g_colCtrlHov = ImVec4(36.0f / 255.0f, 58.0f / 255.0f, 44.0f / 255.0f, 1.0f);
            g_colBorder = ImVec4(95.0f / 255.0f, 160.0f / 255.0f, 125.0f / 255.0f, 1.0f);
            g_colText = ImVec4(235.0f / 255.0f, 250.0f / 255.0f, 240.0f / 255.0f, 1.0f);
            g_colTextDim = ImVec4(150.0f / 255.0f, 190.0f / 255.0f, 165.0f / 255.0f, 1.0f);
        }
        else if (sel == 4)
        {
            g_accent1 = ImVec4(240.0f / 255.0f, 115.0f / 255.0f, 125.0f / 255.0f, 1.0f);
            g_colFrame = ImVec4(64.0f / 255.0f, 40.0f / 255.0f, 44.0f / 255.0f, 1.0f);
            g_colGroup = ImVec4(80.0f / 255.0f, 50.0f / 255.0f, 56.0f / 255.0f, 1.0f);
            g_colCtrl = ImVec4(44.0f / 255.0f, 26.0f / 255.0f, 30.0f / 255.0f, 1.0f);
            g_colCtrlHov = ImVec4(60.0f / 255.0f, 36.0f / 255.0f, 40.0f / 255.0f, 1.0f);
            g_colBorder = ImVec4(160.0f / 255.0f, 95.0f / 255.0f, 105.0f / 255.0f, 1.0f);
            g_colText = ImVec4(255.0f / 255.0f, 235.0f / 255.0f, 238.0f / 255.0f, 1.0f);
            g_colTextDim = ImVec4(190.0f / 255.0f, 150.0f / 255.0f, 158.0f / 255.0f, 1.0f);
        }
        else if (sel == 5)
        {
            g_accent1 = ImVec4(245.0f / 255.0f, 175.0f / 255.0f, 90.0f / 255.0f, 1.0f);
            g_colFrame = ImVec4(62.0f / 255.0f, 50.0f / 255.0f, 38.0f / 255.0f, 1.0f);
            g_colGroup = ImVec4(80.0f / 255.0f, 62.0f / 255.0f, 48.0f / 255.0f, 1.0f);
            g_colCtrl = ImVec4(44.0f / 255.0f, 34.0f / 255.0f, 26.0f / 255.0f, 1.0f);
            g_colCtrlHov = ImVec4(60.0f / 255.0f, 46.0f / 255.0f, 36.0f / 255.0f, 1.0f);
            g_colBorder = ImVec4(160.0f / 255.0f, 130.0f / 255.0f, 95.0f / 255.0f, 1.0f);
            g_colText = ImVec4(255.0f / 255.0f, 242.0f / 255.0f, 230.0f / 255.0f, 1.0f);
            g_colTextDim = ImVec4(190.0f / 255.0f, 170.0f / 255.0f, 150.0f / 255.0f, 1.0f);
        }
        else if (sel == 6)
        {
            g_accent1 = ImVec4(255.0f / 255.0f, 122.0f / 255.0f, 0.0f / 255.0f, 1.0f);
            g_colFrame = ImVec4(46.0f / 255.0f, 20.0f / 255.0f, 10.0f / 255.0f, 1.0f);
            g_colGroup = ImVec4(58.0f / 255.0f, 26.0f / 255.0f, 12.0f / 255.0f, 1.0f);
            g_colCtrl = ImVec4(30.0f / 255.0f, 15.0f / 255.0f, 10.0f / 255.0f, 1.0f);
            g_colCtrlHov = ImVec4(52.0f / 255.0f, 28.0f / 255.0f, 16.0f / 255.0f, 1.0f);
            g_colBorder = ImVec4(255.0f / 255.0f, 122.0f / 255.0f, 0.0f / 255.0f, 1.0f);
            g_colText = ImVec4(255.0f / 255.0f, 236.0f / 255.0f, 190.0f / 255.0f, 1.0f);
            g_colTextDim = ImVec4(205.0f / 255.0f, 150.0f / 255.0f, 100.0f / 255.0f, 1.0f);
        }


        if (sel != 0)
            g_colChrome = ImVec4(g_colFrame.x * 0.68f, g_colFrame.y * 0.68f,
                g_colFrame.z * 0.68f, g_colFrame.w);
        g_color1 = g_accent1;
        g_accentSecond = ImVec4(g_accent1.x * 0.50f + 0.50f,
            g_accent1.y * 0.50f + 0.50f, g_accent1.z * 0.50f + 0.50f, 1.0f);
        g_backgroundGradientTop = ImVec4(
            ImSaturate(g_colFrame.x * 0.80f + g_accent1.x * 0.11f),
            ImSaturate(g_colFrame.y * 0.80f + g_accent1.y * 0.11f),
            ImSaturate(g_colFrame.z * 0.80f + g_accent1.z * 0.11f), 1.0f);
        g_backgroundGradientBottom = ImVec4(g_colFrame.x * 0.45f,
            g_colFrame.y * 0.45f, g_colFrame.z * 0.48f, 1.0f);
        g_sectionGradientTop = ImVec4(
            ImSaturate(g_colGroup.x * 0.8f + g_accent1.x * 0.13f),
            ImSaturate(g_colGroup.y * 0.8f + g_accent1.y * 0.13f),
            ImSaturate(g_colGroup.z * 0.8f + g_accent1.z * 0.13f), 1.0f);
        g_sectionGradientBottom = ImVec4(g_colGroup.x * 0.68f,
            g_colGroup.y * 0.68f, g_colGroup.z * 0.68f, 1.0f);
        g_textGradientSecond = ImVec4(g_accentSecond.x, g_accentSecond.y,
            g_accentSecond.z, 1.0f);
    }
    inline float Clamp(float v, float mn, float mx) { return (v < mn) ? mn : (v > mx) ? mx : v; }
    inline const char* GetKeyDisplayName(int key);


    inline void DrawThemedText(ImDrawList* dl, ImFont* font, float fontSize,
        ImVec2 pos, ImU32 color, const char* text, const char* end = nullptr)
    {
        if (!dl || !text || !*text) return;
        if (!font) font = ImGui::GetFont();
        if (fontSize <= 0.0f) fontSize = ImGui::GetFontSize();
        if (g_textOutline)
        {
            const ImU32 outline = IM_COL32(0, 0, 0, fontSize <= 10.0f ? 105 : 176);
            const float offset = fontSize <= 10.0f ? 0.65f : 0.85f;
            dl->AddText(font, fontSize, pos + ImVec2(-offset, -offset), outline, text, end);
            dl->AddText(font, fontSize, pos + ImVec2(offset, -offset), outline, text, end);
            dl->AddText(font, fontSize, pos + ImVec2(-offset, offset), outline, text, end);
            dl->AddText(font, fontSize, pos + ImVec2(offset, offset), outline, text, end);
        }
        const int start = dl->VtxBuffer.Size;
        dl->AddText(font, fontSize, pos, color, text, end);
        if (!g_textGradient || g_textGradientSecond.w <= 0.0f) return;
        const float timePhase = (float)ImGui::GetTime() * 0.82f;
        const float waveLength = ImMax(90.0f, fontSize * 10.0f);
        const float strength = fontSize >= 11.0f ? 0.57f : 0.30f;
        for (int i = start; i < dl->VtxBuffer.Size; ++i)
        {
            ImDrawVert& v = dl->VtxBuffer[i];
            const float phase = (v.pos.x - pos.x) * (6.28318530718f / waveLength) - timePhase;
            const float gradient = 0.5f + 0.5f * sinf(phase);
            const float mix = strength * (0.12f + 0.88f * gradient);
            ImVec4 c = ImGui::ColorConvertU32ToFloat4(v.col);
            c.x += (g_textGradientSecond.x - c.x) * mix;
            c.y += (g_textGradientSecond.y - c.y) * mix;
            c.z += (g_textGradientSecond.z - c.z) * mix;
            v.col = ImGui::ColorConvertFloat4ToU32(c);
        }
    }
    inline void DrawThemedText(ImDrawList* dl, ImVec2 pos, ImU32 color,
        const char* text, const char* end = nullptr)
    {
        DrawThemedText(dl, nullptr, 0.0f, pos, color, text, end);
    }
    inline ImVec4 MixColor(const ImVec4& a, const ImVec4& b, float t)
    {
        t = ImSaturate(t);
        return ImVec4(a.x + (b.x - a.x) * t, a.y + (b.y - a.y) * t,
            a.z + (b.z - a.z) * t, a.w + (b.w - a.w) * t);
    }


    inline void DrawRoundedGradient(ImDrawList* dl, ImVec2 mn, ImVec2 mx,
        ImVec4 top, ImVec4 bottom, float rounding, float alpha)
    {
        if (!dl || mx.x <= mn.x || mx.y <= mn.y || alpha <= 0.0f) return;
        const float radius = std::clamp(rounding, 0.0f,
            0.5f * ImMin(mx.x - mn.x, mx.y - mn.y));
        top.w = ImSaturate(top.w * alpha);
        bottom.w = ImSaturate(bottom.w * alpha);
        const int start = dl->VtxBuffer.Size;
        dl->AddRectFilled(mn, mx, ImGui::ColorConvertFloat4ToU32(top), radius);
        const float height = mx.y - mn.y;
        for (int i = start; i < dl->VtxBuffer.Size; ++i)
        {
            ImDrawVert& v = dl->VtxBuffer[i];
            const float t = ImSaturate((v.pos.y - mn.y) / height);
            const ImVec4 c(top.x + (bottom.x - top.x) * t,
                top.y + (bottom.y - top.y) * t,
                top.z + (bottom.z - top.z) * t,
                top.w + (bottom.w - top.w) * t);
            v.col = ImGui::ColorConvertFloat4ToU32(c);
        }
    }
    inline void DrawSoftSurfaceGradient(ImDrawList* dl, ImVec2 mn, ImVec2 mx,
        bool section = false, float rounding = 8.0f)
    {
        if (!dl || !(section ? g_sectionGradient : g_menuGradient)) return;
        const ImVec4 top = section ? g_sectionGradientTop : g_backgroundGradientTop;
        const ImVec4 bottom = section ? g_sectionGradientBottom : g_backgroundGradientBottom;

        DrawRoundedGradient(dl, mn, mx, top, bottom, rounding,
            ImSaturate(g_gradientStrength) * (section ? 0.86f : 0.92f));
    }
    inline void DrawAccentGradientFill(ImDrawList* dl, ImVec2 mn, ImVec2 mx, float rounding = 0.0f,
        float alpha = 1.0f)
    {
        if (!dl) return;
        const ImVec4 secondary = g_accentGradient ? g_accentSecond : g_accent1;
        DrawRoundedGradient(dl, mn, mx, g_accent1, secondary, rounding, alpha);
    }


    inline void DrawProximityEdgeGlow(ImDrawList* dl, ImVec2 mn, ImVec2 mx,
        float rounding = 4.0f, bool forcedHover = false)
    {
        if (!g_hoverOutlineGlow || !dl || !g_menuOpen ||
            g_hoverGlowIntensity <= 0.0f || mx.x <= mn.x || mx.y <= mn.y ||
            !ImGui::IsMousePosValid()) return;

        const ImVec2 mouse = ImGui::GetIO().MousePos;
        const ImVec2 nearest(std::clamp(mouse.x, mn.x, mx.x),
            std::clamp(mouse.y, mn.y, mx.y));
        const float influence = UiPx(43.0f);
        if (ImLengthSqr(mouse - nearest) > influence * influence) return;

        const float radius = std::clamp(rounding, 0.0f,
            ImMin(mx.x - mn.x, mx.y - mn.y) * 0.5f);
        const float sigma = UiPx(ImMin(21.0f, ImMax(11.0f, ImMin(mx.x - mn.x, mx.y - mn.y) * 0.70f)));
        const float invSigma = 0.5f / (sigma * sigma);
        const float intensity = std::clamp(g_hoverGlowIntensity, 0.0f, 2.5f);

        ImVec2 path[512];
        int count = 0;
        const auto point = [&](float x, float y) {
            if (count < 512) path[count++] = ImVec2(x, y);
            };
        const auto line = [&](float x, float y) {
            const ImVec2 from = path[count - 1];
            const ImVec2 to(x, y);
            const float length = sqrtf(ImLengthSqr(to - from));
            const int steps = std::clamp((int)ceilf(length / ImMax(1.0f, UiPx(6.0f))), 1, 96);
            for (int i = 1; i <= steps; ++i)
            {
                const float t = (float)i / (float)steps;
                point(from.x + (to.x - from.x) * t, from.y + (to.y - from.y) * t);
            }
            };
        const auto corner = [&](float cx, float cy, float start) {
            for (int i = 1; i <= 8; ++i)
            {
                const float a = start + (1.57079632679f * (float)i / 8.0f);
                point(cx + radius * cosf(a), cy + radius * sinf(a));
            }
            };

        point(mn.x + radius, mn.y);
        line(mx.x - radius, mn.y);
        corner(mx.x - radius, mn.y + radius, -1.57079632679f);
        line(mx.x, mx.y - radius);
        corner(mx.x - radius, mx.y - radius, 0.0f);
        line(mn.x + radius, mx.y);
        corner(mn.x + radius, mx.y - radius, 1.57079632679f);
        line(mn.x, mn.y + radius);
        corner(mn.x + radius, mn.y + radius, 3.14159265359f);

        const float alpha[4] = { 0.30f, 0.13f, 0.06f, 0.022f };
        const float width[4] = { 1.0f, 2.0f, 3.7f, 6.2f };
        for (int i = 1; i < count; ++i)
        {
            const ImVec2 a = path[i - 1];
            const ImVec2 b = path[i];
            if (ImLengthSqr(b - a) < 0.0001f) continue;
            const ImVec2 midpoint = (a + b) * 0.5f;
            const float weight = expf(-ImLengthSqr(midpoint - mouse) * invSigma);
            if (weight < 0.012f) continue;
            for (int layer = 3; layer >= 0; --layer)
            {
                const float opacity = ImSaturate(alpha[layer] * intensity * weight);
                dl->AddLine(a, b, ImGui::ColorConvertFloat4ToU32(
                    ImVec4(g_accent1.x, g_accent1.y, g_accent1.z, opacity)),
                    ImMax(1.0f, UiPx(width[layer])));
            }
        }
        (void)forcedHover;
    }

    inline void DrawSoftWindowGlow(ImDrawList* dl, ImVec2 min, ImVec2 max,
        float rounding, const ImVec4* tint, float power);

    inline void DrawSoftSelectionGlow(ImDrawList* dl, ImVec2 mn, ImVec2 mx, float rounding)
    {
        if (!dl || mx.x <= mn.x || mx.y <= mn.y) return;
        for (int i = 8; i >= 1; --i)
        {
            const float f = (float)i / 8.0f;
            const float spread = UiPx((float)i * 1.15f);
            const float a = 0.017f * (1.0f - f) * (1.0f - f);
            dl->AddRect(mn - ImVec2(spread, spread), mx + ImVec2(spread, spread),
                ImGui::ColorConvertFloat4ToU32(ImVec4(g_accent1.x,
                    g_accent1.y, g_accent1.z, a)), rounding + spread,
                ImDrawFlags_RoundCornersAll, UiPx(1.6f));
        }
    }

    namespace col
    {
        constexpr ImU32 white(int alpha) { return IM_COL32(255, 255, 255, alpha); }

        inline ImU32 border = white(30);
        inline ImU32 panel = white(10);
        inline ImU32 outline = white(25);
        constexpr ImU32 divider = white(8);
        inline ImU32 control = white(15);
        inline ImU32 button = IM_COL32(21, 21, 21, 255);
        inline ImU32 hovered = white(24);
        inline ImU32 frame = white(14);
        constexpr ImU32 check = white(46);
        inline ImU32 popup = IM_COL32(21, 21, 21, 255);
        inline ImU32 checked = IM_COL32(244, 98, 168, 255);
        inline ImU32 fill = IM_COL32(216, 78, 141, 255);
        inline ImU32 text = IM_COL32(238, 231, 242, 255);
        inline ImU32 bright = IM_COL32(255, 249, 255, 255);
        inline ImU32 dim = IM_COL32(155, 144, 164, 255);
        inline ImU32 faint = IM_COL32(109, 100, 119, 255);
        inline ImU32 accent = IM_COL32(244, 98, 168, 255);
        inline ImU32 accent_dim = IM_COL32(171, 69, 117, 255);
        inline ImU32 tint = IM_COL32(244, 98, 168, 24);
        constexpr ImU32 yellow = IM_COL32(181, 150, 57, 255);
        constexpr ImU32 red = IM_COL32(195, 75, 75, 255);
        constexpr ImU32 green = IM_COL32(83, 153, 98, 255);
        constexpr ImU32 error = IM_COL32(255, 0, 0, 255);
    }


    namespace icon
    {
        constexpr const char* chevron = "v";
    }

    namespace ui
    {
        constexpr float fill_height = -1.0f;

        namespace detail
        {
            inline ImGuiID binding = 0;

            inline ImGuiWindow* window() { return ImGui::GetCurrentWindow(); }
            inline float text_width(const char* str) { return ImGui::CalcTextSize(str, nullptr, true).x; }
            inline void draw_text(ImDrawList* dl, ImVec2 pos, ImU32 color, const char* str)
            {
                DrawThemedText(dl, ImFloor(pos), color, str, ImGui::FindRenderedTextEnd(str));
            }
            inline float centered(const ImRect& bb) { return bb.Min.y + (bb.GetHeight() - ImGui::GetFontSize()) * 0.5f; }

            inline ImRect row;
            inline float row_right = 0.0f;

            inline void set_row(const ImRect& bb)
            {
                row = bb;
                row_right = window()->WorkRect.Max.x;
            }
            inline ImRect trailing(float width, float height, float overhang = 0.0f)
            {
                ImGuiWindow* w = window();
                const float x = row_right + overhang - width;

                if (x < row.Max.x + UiPx(8.0f) || x < w->WorkRect.Min.x)
                {
                    ImVec2 p = w->DC.CursorPos;
                    ImVec2 mn = ImFloor(ImVec2(w->WorkRect.Max.x - width, p.y + UiPx(2.0f)));
                    ImGui::ItemSize(ImVec2(1.0f, height + UiPx(3.0f)));
                    row_right = mn.x - UiPx(6.0f);
                    return ImRect(mn, mn + ImVec2(width, height));
                }
                ImVec2 mn = ImFloor(ImVec2(x, row.GetCenter().y - height * 0.5f));
                row_right = mn.x - UiPx(6.0f);
                return ImRect(mn, mn + ImVec2(width, height));
            }
            inline void frame(ImDrawList* dl, const ImRect& bb, ImU32 fillc, ImU32 bordc, float rounding = UiPx(4.0f))
            {
                dl->AddRectFilled(bb.Min, bb.Max, fillc, rounding);
                dl->AddRect(bb.Min, bb.Max, bordc, rounding);
                DrawProximityEdgeGlow(dl, bb.Min, bb.Max, rounding);
            }
            inline bool entry(const char* label_, bool selected, float height, float pad)
            {
                ImGuiWindow* w = window();
                ImGuiID id = w->GetID(label_);
                ImVec2 pos = w->DC.CursorPos;
                ImRect bb(pos, ImVec2(w->WorkRect.Max.x, pos.y + height));

                ImGui::ItemSize(bb.GetSize());
                if (!ImGui::ItemAdd(bb, id))
                    return false;

                bool hov, held;
                bool pressed = ImGui::ButtonBehavior(bb, id, &hov, &held);
                if (hov || selected)
                    w->DrawList->AddRectFilled(bb.Min, bb.Max, col::white(selected ? 20 : 12), UiPx(4.0f));
                if (hov) DrawProximityEdgeGlow(w->DrawList, bb.Min, bb.Max, UiPx(4.0f));

                draw_text(w->DrawList, ImVec2(bb.Min.x + pad, centered(bb)), selected ? col::accent : col::text, label_);
                return pressed;
            }


            inline float content_top = UiPx(12.0f);
            inline float content_bottom = UiPx(650.0f);
            inline float view_width = UiPx(760.0f);
            inline float column_gap = UiPx(12.0f);
            inline float bottom_max = content_top;
            inline float first_column_bottom = content_top;
            inline bool single_column = false;

            struct LayoutState { float x, y, width; };
            inline LayoutState layout;
            inline float content_y = 0.0f;

            inline void header(ImDrawList* dl, float y)
            {
                ImGuiWindow* w = window();
                dl->AddLine(ImVec2(w->WorkRect.Min.x, w->Pos.y + y), ImVec2(w->WorkRect.Max.x, w->Pos.y + y), col::divider);
                w->DC.CursorPos.y = w->DC.CursorMaxPos.y = content_y = w->Pos.y + y + UiPx(10.0f);
            }

            inline void begin_child(const char* id, float height)
            {
                if (height == fill_height)
                    height = content_bottom - layout.y;

                ImGui::SetCursorPos(ImVec2(layout.x, layout.y));
                const ImRect parentClip = ImGui::GetCurrentWindow()->InnerClipRect;
                ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(UiPx(9.0f), 0.0f));
                ImGui::PushStyleColor(ImGuiCol_Border, SectionOutlineColor());
                ImGui::BeginChild(id, ImVec2(layout.width, height),
                    ImGuiChildFlags_Borders | ImGuiChildFlags_AlwaysUseWindowPadding |
                    (height > 0.0f ? 0 : ImGuiChildFlags_AutoResizeY),
                    ImGuiWindowFlags_None);
                ImGuiWindow* child = ImGui::GetCurrentWindow();
                if (child)
                {
                    ImGui::SetWindowFontScale(MenuBodyFontPx() / ImMax(1.0f, g_menuNativeFontPx));
                    child->DrawList->PushClipRect(parentClip.Min, parentClip.Max, true);
                    DrawSoftSurfaceGradient(child->DrawList, child->Pos,
                        child->Pos + child->Size, true, UiPx(7.0f));
                    child->DrawList->AddRect(child->Pos + ImVec2(1.0f, 1.0f),
                        child->Pos + child->Size - ImVec2(1.0f, 1.0f),
                        AccentAlphaU32(27), UiPx(7.0f));
                    child->DrawList->PopClipRect();
                }
                ImGui::PopStyleColor();
                ImGui::PopStyleVar();
            }
        }

        inline void label(const char* text_, ImU32 color = col::text)
        {
            using namespace detail;
            ImGuiWindow* w = window();
            ImVec2 pos = w->DC.CursorPos;
            ImRect bb(pos, pos + ImVec2(text_width(text_), UiPx(14.0f)));
            ImGui::ItemSize(bb.GetSize());
            set_row(bb);
            draw_text(w->DrawList, ImVec2(pos.x, pos.y - UiPx(3.0f)), color, text_);
        }

        inline void row(const char* str, ImU32 color = col::text)
        {
            using namespace detail;
            ImGuiWindow* w = window();
            ImVec2 pos = w->DC.CursorPos;
            ImRect bb(pos, pos + ImVec2(text_width(str), ImMax(UiPx(18.0f), ImGui::GetFontSize() + UiPx(4.0f))));
            ImGui::ItemSize(bb.GetSize());
            set_row(bb);
            draw_text(w->DrawList, ImVec2(pos.x, centered(bb)), color, str);
        }

        inline void center(const char* str, ImU32 color = col::text)
        {
            using namespace detail;
            ImGuiWindow* w = window();
            ImVec2 pos = w->DC.CursorPos;
            float x = (w->WorkRect.Min.x + w->WorkRect.Max.x - text_width(str)) * 0.5f;
            ImGui::ItemSize(ImVec2(0.0f, UiPx(14.0f)));
            draw_text(w->DrawList, ImVec2(x, pos.y - UiPx(3.0f)), color, str);
        }

        inline void spacing(float height) { ImGui::ItemSize(ImVec2(0.0f, height)); }

        inline void separator()
        {
            using namespace detail;
            ImGuiWindow* w = window();
            float y = w->DC.CursorPos.y;
            w->DrawList->AddLine(ImVec2(w->WorkRect.Min.x, y), ImVec2(w->WorkRect.Max.x, y), col::frame);
            ImGui::ItemSize(ImVec2(0.0f, 1.0f));
        }

        inline void section(const char* title)
        {
            ImGui::Spacing();
            const float fs = MenuBodyFontPx();
            const ImVec2 pos = ImGui::GetCursorScreenPos();
            ImGui::ItemSize(ImVec2(0.0f, fs + UiPx(5.0f)));
            DrawThemedText(ImGui::GetWindowDrawList(), SelectedMenuFont(), fs,
                pos + ImVec2(0.0f, UiPx(1.0f)), AccentU32(), title);
            separator();
            ImGui::Spacing();
        }

        inline void column(int index)
        {
            using namespace detail;
            const float pad = UiPx(14.0f);
            const float body_width = ImMax(UiPx(95.0f), view_width - pad * 2.0f);

            single_column = false;
            if (index == 0)
            {
                first_column_bottom = content_top;
                bottom_max = content_top;
            }
            const float col_width = ImMax(UiPx(42.0f), (body_width - column_gap) * 0.5f);
            const float x = single_column || index == 0 ? pad : pad + col_width + column_gap;
            layout = { x, (single_column && index == 1) ? first_column_bottom : content_top, col_width };
        }

        inline void begin_panel(const char* title, float height = 0.0f)
        {
            using namespace detail;
            begin_child(title, height);
            ImGuiWindow* w = window();
            const float fs = MenuBodyFontPx();
            DrawThemedText(w->DrawList, SelectedMenuFont(), fs,
                ImVec2(w->WorkRect.Min.x, w->Pos.y + UiPx(10.0f)), col::text, title);
            header(w->DrawList, ImMax(UiPx(30.0f), fs + UiPx(17.0f)));
        }

        inline void begin_panel(const char* id, const char* const tabs[], int count, int* tab, float height = 0.0f)
        {
            using namespace detail;
            begin_child(id, height);
            ImGuiWindow* w = window();
            ImDrawList* dl = w->DrawList;
            const float tabFont = MenuSubtabFontPx();
            ImFont* tabFace = SelectedMenuFont();
            if (!tabFace) tabFace = ImGui::GetFont();
            const float gap = UiPx(4.0f);
            const float rowH = ImMax(UiPx(27.0f), tabFont + UiPx(10.0f));
            const float sidePad = UiPx(7.0f);
            const float maxWidth = ImMax(UiPx(40.0f), w->Size.x - UiPx(16.0f));
            float testX = 0.0f;
            int rowCount = 1;
            for (int i = 0; i < count; ++i)
            {
                const float tw = ImMin(maxWidth,
                    tabFace->CalcTextSizeA(tabFont, FLT_MAX, 0.0f, tabs[i]).x + sidePad * 2.0f);
                if (i && testX + tw > maxWidth)
                {
                    ++rowCount;
                    testX = 0.0f;
                }
                testX += tw + gap;
            }
            const float tabAreaHeight = rowH * rowCount + UiPx(10.0f);
            ImGui::SetCursorPos(ImVec2(UiPx(8.0f), UiPx(6.0f)));
            ImGui::PushStyleColor(ImGuiCol_ChildBg, ImVec4(0, 0, 0, 0));
            ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(0, 0));
            ImGui::BeginChild("##panel_tabs", ImVec2(maxWidth, tabAreaHeight),
                ImGuiChildFlags_None, ImGuiWindowFlags_NoScrollbar | ImGuiWindowFlags_NoScrollWithMouse | ImGuiWindowFlags_NoBackground);
            ImGui::SetWindowFontScale(MenuBodyFontPx() / ImMax(1.0f, g_menuNativeFontPx));
            float cursorX = 0.0f;
            float cursorY = UiPx(4.0f);
            for (int i = 0; i < count; ++i)
            {
                const float labelWidth = tabFace->CalcTextSizeA(tabFont, FLT_MAX, 0.0f, tabs[i]).x;
                const float buttonWidth = ImMin(maxWidth, labelWidth + sidePad * 2.0f);
                if (i && cursorX + buttonWidth > maxWidth)
                {
                    cursorX = 0.0f;
                    cursorY += rowH;
                }
                ImGui::PushID(i);
                ImGui::SetCursorPos(ImVec2(cursorX, cursorY));
                const ImVec2 p = ImGui::GetCursorScreenPos();
                ImGui::InvisibleButton("##subtab", ImVec2(buttonWidth, rowH - UiPx(2.0f)));
                const bool hovered = ImGui::IsItemHovered();
                if (ImGui::IsItemClicked()) *tab = i;
                const bool selected = *tab == i;
                const ImVec2 maxP = p + ImVec2(buttonWidth, rowH - UiPx(2.0f));
                if (selected)
                {
                    DrawSoftSelectionGlow(dl, p, maxP, UiPx(6.0f));
                    dl->AddRectFilled(p, maxP, AccentAlphaU32(30), UiPx(6.0f));
                    dl->AddRect(p, maxP, AccentAlphaU32(100), UiPx(6.0f));
                }
                else if (hovered)
                {
                    dl->AddRectFilled(p, maxP, AccentAlphaU32(12), UiPx(6.0f));
                }
                DrawProximityEdgeGlow(dl, p, maxP, UiPx(6.0f));
                dl->PushClipRect(p + ImVec2(sidePad, 0), maxP - ImVec2(UiPx(2.0f), 0), true);
                DrawThemedText(dl, tabFace, tabFont,
                    p + ImVec2(sidePad, (rowH - UiPx(2.0f) - tabFont) * 0.5f),
                    selected ? AccentU32() : hovered ? TextU32() : TextDimU32(), tabs[i]);
                dl->PopClipRect();
                ImGui::PopID();
                cursorX += buttonWidth + gap;
            }
            ImGui::EndChild();
            ImGui::PopStyleVar();
            ImGui::PopStyleColor();
            header(dl, tabAreaHeight + UiPx(13.0f));
        }

        inline void end_panel(float gap = UiPx(9.0f))
        {
            spacing(UiPx(8.0f));
            ImGui::EndChild();
            detail::layout.y = ImGui::GetItemRectMax().y - ImGui::GetWindowPos().y + ImGui::GetScrollY() + gap;
            detail::bottom_max = ImMax(detail::bottom_max, detail::layout.y);
            if (detail::layout.x < UiPx(30.0f))
                detail::first_column_bottom = ImMax(detail::first_column_bottom, detail::layout.y);
        }

        inline void begin_box(const char* id, float height, float padding = 14.0f)
        {
            ImGui::PushStyleColor(ImGuiCol_ChildBg, ImColor(col::control).Value);
            ImGui::PushStyleColor(ImGuiCol_Border, SectionOutlineColor());
            ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(padding, padding + 1.0f));
            ImGui::PushStyleVar(ImGuiStyleVar_ChildRounding, UiPx(8.0f));
            ImGui::BeginChild(id, ImVec2(-FLT_MIN, height), ImGuiChildFlags_Borders | ImGuiChildFlags_AlwaysUseWindowPadding);
        }
        inline void end_box()
        {
            ImGui::EndChild();
            ImGui::PopStyleVar(2);
            ImGui::PopStyleColor(2);
        }


        inline bool checkbox(const char* label_, bool* value, ImU32 color = col::text)
        {
            using namespace detail;
            ImGuiWindow* w = window();
            ImGuiID id = w->GetID(label_);
            ImVec2 pos = w->DC.CursorPos;
            ImRect bb(pos, pos + ImVec2(UiPx(26.0f) + text_width(label_),
                ImMax(UiPx(18.0f), ImGui::GetFontSize() + UiPx(4.0f))));

            ImGui::ItemSize(bb.GetSize());
            set_row(bb);
            if (!ImGui::ItemAdd(bb, id))
                return false;

            bool hov, held;
            bool pressed = ImGui::ButtonBehavior(bb, id, &hov, &held);
            if (pressed)
                *value = !*value;

            static std::unordered_map<ImGuiID, float> s_anim;
            float& t = s_anim[id];
            float target = *value ? 1.0f : 0.0f;
            float speed = ImGui::GetIO().DeltaTime * 8.0f;
            t += (target - t) * ImMin(speed, 1.0f);
            if (fabsf(t - target) < 0.004f) t = target;

            ImVec4 off_c = ImGui::ColorConvertU32ToFloat4(col::control);
            ImVec4 on_c = g_accent1;
            ImVec4 mix(off_c.x + (on_c.x - off_c.x) * t,
                off_c.y + (on_c.y - off_c.y) * t,
                off_c.z + (on_c.z - off_c.z) * t,
                1.0f);
            ImU32 box = ImGui::ColorConvertFloat4ToU32(mix);
            w->DrawList->AddRectFilled(pos, pos + ImVec2(UiPx(18.0f), UiPx(18.0f)), box, UiPx(4.0f));
            w->DrawList->AddRect(pos, pos + ImVec2(UiPx(18.0f), UiPx(18.0f)), ControlBorderU32(), UiPx(4.0f));
            DrawProximityEdgeGlow(w->DrawList, pos, pos + ImVec2(UiPx(18.0f), UiPx(18.0f)), UiPx(4.0f), hov);
            draw_text(w->DrawList, ImVec2(pos.x + UiPx(26.0f), centered(bb)), color, label_);
            return pressed;
        }

        // Inline editing: click the number and type directly in its original bounds.
        // Unlike the old popup this never creates a floating window.
        inline std::string g_inlineSliderId;
        inline char g_inlineSliderBuffer[96]{};
        inline bool g_inlineSliderFresh = false;
        inline std::string SliderEditorKey(const char* id)
        {
            return std::to_string((unsigned int)ImGui::GetCurrentWindow()->ID) + "/" + (id ? id : "");
        }
        inline bool IsEditingSlider(const char* id)
        {
            return g_inlineSliderId == SliderEditorKey(id);
        }
        inline bool InlineEditText(const char* id, ImVec2 where, float width,
            bool openEditor, const char* initial, bool& accepted)
        {
            const std::string key = SliderEditorKey(id);
            if (openEditor)
            {
                g_inlineSliderId = key;
                snprintf(g_inlineSliderBuffer, sizeof(g_inlineSliderBuffer), "%s", initial);
                g_inlineSliderFresh = true;
            }
            if (g_inlineSliderId != key) return false;
            ImGui::PushID(id);
            const ImVec2 oldCursor = ImGui::GetCursorScreenPos();
            ImGui::SetCursorScreenPos(where);
            ImGui::SetNextItemWidth((std::max)(32.0f, width));
            if (g_inlineSliderFresh) ImGui::SetKeyboardFocusHere();
            const bool enter = ImGui::InputText("##numeric_value", g_inlineSliderBuffer,
                sizeof(g_inlineSliderBuffer), ImGuiInputTextFlags_EnterReturnsTrue |
                ImGuiInputTextFlags_AutoSelectAll);
            const bool escape = ImGui::IsKeyPressed(ImGuiKey_Escape);
            const bool lostFocus = !g_inlineSliderFresh && ImGui::IsItemDeactivated();
            g_inlineSliderFresh = false;
            accepted = enter || (lostFocus && !escape);
            if (enter || escape || lostFocus) g_inlineSliderId.clear();
            ImGui::SetCursorScreenPos(oldCursor);
            ImGui::PopID();
            return accepted;
        }
        inline bool SliderValueEditor(const char* id, ImVec2 anchor, bool openEditor,
            int* value, int minValue, int maxValue, float width = 74.0f)
        {
            if (!value) return false;
            char label[64]; snprintf(label, sizeof(label), "%d", *value);
            bool commit = false;
            InlineEditText(id, anchor, width, openEditor, label, commit);
            if (!commit) return false;
            char* end = nullptr;
            const long long entered = std::strtoll(g_inlineSliderBuffer, &end, 10);
            if (end == g_inlineSliderBuffer || *end != '\0') return false;
            // The track keeps its normal range; typed values may exceed it.
            const long long bounded = std::clamp(entered, -10000000LL, 10000000LL);
            const int next = (int)bounded;
            const bool changed = next != *value;
            *value = next;
            return changed;
        }
        inline bool SliderValueEditor(const char* id, ImVec2 anchor, bool openEditor,
            float* value, float minValue, float maxValue, const char* fmt = "%.2f", float width = 74.0f)
        {
            if (!value) return false;
            char label[64]; snprintf(label, sizeof(label), "%.6g", (double)*value);
            bool commit = false;
            InlineEditText(id, anchor, width, openEditor, label, commit);
            if (!commit) return false;
            char* end = nullptr;
            const double entered = std::strtod(g_inlineSliderBuffer, &end);
            if (end == g_inlineSliderBuffer || *end != '\0' || !std::isfinite(entered)) return false;
            const float next = (float)std::clamp(entered, -10000000.0, 10000000.0);
            const bool changed = next != *value;
            *value = next;
            return changed;
        }
        inline bool SliderRangeValueEditor(const char* id, ImVec2 anchor, bool openEditor,
            int* lo, int* hi, int minValue, int maxValue, float width = 104.0f)
        {
            if (!lo || !hi) return false;
            char label[64]; snprintf(label, sizeof(label), "%d, %d", *lo, *hi);
            bool commit = false;
            InlineEditText(id, anchor, width, openEditor, label, commit);
            if (!commit) return false;
            long long a = 0, b = 0; char extra = 0;
            if (sscanf_s(g_inlineSliderBuffer, " %lld , %lld %c", &a, &b, &extra, (unsigned int)sizeof(extra)) != 2) return false;
            int newLo = (int)std::clamp(a, -10000000LL, 10000000LL);
            int newHi = (int)std::clamp(b, (long long)newLo, 10000000LL);
            const bool changed = *lo != newLo || *hi != newHi;
            *lo = newLo; *hi = newHi;
            return changed;
        }

        inline bool slider(const char* label_, float* value, float mn, float mx, const char* fmt = "%.0f")
        {
            using namespace detail;
            ImGuiWindow* w = window();
            ImGuiID id = w->GetID(label_);
            ImVec2 pos = w->DC.CursorPos;
            ImRect bb(pos, ImVec2(w->WorkRect.Max.x, pos.y + UiPx(30.0f)));
            ImRect track(ImVec2(pos.x, pos.y + UiPx(17.0f)), ImVec2(bb.Max.x, pos.y + UiPx(25.0f)));

            ImGui::ItemSize(bb.GetSize());
            if (!ImGui::ItemAdd(bb, id))
                return false;

            char valueText[64];
            ImFormatString(valueText, sizeof(valueText), fmt, *value);
            const float valueWidth = ImMax(UiPx(30.0f), text_width(valueText) + UiPx(12.0f));
            const ImRect valueBox(ImVec2(track.Max.x - valueWidth, pos.y - UiPx(6.0f)),
                ImVec2(track.Max.x, pos.y + UiPx(16.0f)));
            const bool editValue = !IsModalActive() && ImGui::IsMouseClicked(0) &&
                ImGui::IsMouseHoveringRect(valueBox.Min, valueBox.Max, false);
            if (ImGui::IsMouseHoveringRect(valueBox.Min, valueBox.Max, false))
                ImGui::SetMouseCursor(ImGuiMouseCursor_TextInput);

            bool hov, held;
            ImGui::ButtonBehavior(ImRect(track.Min - ImVec2(0, 5), track.Max + ImVec2(0, 5)), id, &hov, &held, ImGuiButtonFlags_PressedOnClick);

            const float span = (std::max)(mx - mn, 0.001f);
            const float dragMin = (*value < mn) ? mn - std::ceil((mn - *value) / span) * span : mn;
            const float dragMax = (*value > mx) ? mx + std::ceil((*value - mx) / span) * span : mx;
            bool changed = false;
            if (held && !editValue && !IsEditingSlider(label_))
            {
                float t = ImSaturate((ImGui::GetIO().MousePos.x - track.Min.x) / track.GetWidth());
                float v = dragMin + (dragMax - dragMin) * t;
                if (fmt[0] == '%' && fmt[1] == '.' && fmt[2] == '0') v = roundf(v);
                changed = v != *value;
                *value = v;
            }

            char buf[32];
            ImFormatString(buf, sizeof(buf), fmt, *value);

            ImDrawList* dl = w->DrawList;
            draw_text(dl, ImVec2(pos.x, pos.y - UiPx(3.0f)), col::text, label_);
            if (!IsEditingSlider(label_))
                draw_text(dl, ImVec2(track.Max.x - text_width(buf), pos.y - UiPx(3.0f)), col::text, buf);
            const float pillRadius = 0.5f * track.GetHeight();
            dl->AddRectFilled(track.Min, track.Max, col::control, pillRadius);

            float t = (dragMax > dragMin) ? ImSaturate((*value - dragMin) / (dragMax - dragMin)) : 0.0f;
            if (t > 0.0f)
            {
                const ImVec2 fillMin = track.Min + ImVec2(UiPx(1.0f), UiPx(1.0f));
                const ImVec2 innerMax = track.Max - ImVec2(UiPx(1.0f), UiPx(1.0f));
                const float innerWidth = innerMax.x - fillMin.x;
                const float width = std::clamp(innerWidth * t, 0.0f, innerWidth);
                const ImVec2 fillMax(fillMin.x + width, innerMax.y);
                if (width >= 0.75f)
                {
                    const float radius = 0.5f * ImMin(innerMax.y - fillMin.y, width);
                    dl->PushClipRect(fillMin, innerMax, true);
                    if (g_accentGradient)
                        DrawAccentGradientFill(dl, fillMin, fillMax, radius, 1.0f);
                    else
                        dl->AddRectFilled(fillMin, fillMax, col::fill, radius);
                    dl->PopClipRect();
                }
            }
            dl->AddRect(track.Min, track.Max, ControlBorderU32(), pillRadius);
            DrawProximityEdgeGlow(dl, track.Min, track.Max, pillRadius, hov || held);
            changed |= SliderValueEditor(label_, valueBox.Min, editValue, value, mn, mx, fmt, valueBox.GetWidth());
            return changed;
        }
        inline bool slider(const char* label_, int* value, int mn, int mx)
        {
            if (!value) return false;
            // Keep the exact integer value: float conversion loses precision
            // for large manually entered numbers.
            const int old = *value;
            float v = static_cast<float>(*value);
            slider(label_, &v, static_cast<float>(mn), static_cast<float>(mx));
            // Inline text editor runs in the float overload. Values that cannot
            // be represented exactly as float should not be overwritten at rest.
            if (v != static_cast<float>(old)) *value = (int)std::clamp((double)v,
                (double)(std::numeric_limits<int>::min)(), (double)(std::numeric_limits<int>::max)());
            return *value != old;
        }

        inline bool combo(const char* label_, int* current, const char* const items[], int count)
        {
            using namespace detail;
            ImGuiWindow* w = window();
            ImGuiID id = w->GetID(label_);
            ImVec2 pos = w->DC.CursorPos;
            ImRect box(ImVec2(pos.x, pos.y + UiPx(20.0f)), ImVec2(w->WorkRect.Max.x, pos.y + UiPx(48.0f)));

            ImGui::ItemSize(ImVec2(box.GetWidth(), UiPx(50.0f)));
            if (!ImGui::ItemAdd(box, id))
                return false;

            bool hov, held;
            if (ImGui::ButtonBehavior(box, id, &hov, &held))
                ImGui::OpenPopupEx(id);

            bool open = ImGui::IsPopupOpen(id, ImGuiPopupFlags_None);
            ImDrawList* dl = w->DrawList;
            draw_text(dl, ImVec2(pos.x, pos.y - UiPx(3.0f)), col::text, label_);
            frame(dl, box, open ? col::hovered : col::control, ControlBorderU32());
            if (count > 0 && *current >= 0 && *current < count)
            {
                dl->PushClipRect(box.Min + ImVec2(UiPx(10.0f), 1.0f), box.Max - ImVec2(UiPx(29.0f), 1.0f), true);
                draw_text(dl, ImVec2(box.Min.x + UiPx(12.0f), centered(box)), col::text, items[*current]);
                dl->PopClipRect();
            }
            ImVec2 triangle(box.Max.x - UiPx(17.0f), box.GetCenter().y + 1.0f);
            dl->AddTriangleFilled(triangle + ImVec2(-UiPx(5.0f), -UiPx(3.0f)), triangle + ImVec2(UiPx(5.0f), -UiPx(3.0f)), triangle + ImVec2(0.0f, UiPx(3.0f)), open ? col::accent : col::dim);

            if (!open)
                return false;

            bool changed = false;
            const ImVec2 display = ImGui::GetIO().DisplaySize;
            const float popup_h = ImMin(UiPx(320.0f), count * UiPx(26.0f) + UiPx(18.0f));
            const float pos_y = (box.Max.y + popup_h + UiPx(6.0f) > display.y && box.Min.y - popup_h > UiPx(4.0f))
                ? box.Min.y - popup_h - UiPx(4.0f) : box.Max.y + UiPx(4.0f);
            ImGui::SetNextWindowPos(ImVec2(std::clamp(box.Min.x, UiPx(4.0f), ImMax(UiPx(4.0f), display.x - box.GetWidth() - UiPx(4.0f))), pos_y));
            ImGui::SetNextWindowSizeConstraints(ImVec2(box.GetWidth(), 0.0f),
                ImVec2(box.GetWidth(), ImMin(UiPx(320.0f), ImMax(UiPx(100.0f), display.y - UiPx(16.0f)))));
            static std::unordered_map<ImGuiID, float> s_comboAnim;
            float& ct = s_comboAnim[id];
            ct += (1.0f - ct) * ImMin(ImGui::GetIO().DeltaTime * 12.0f, 1.0f);
            if (ct > 0.99f) ct = 1.0f;
            ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(UiPx(4.0f), UiPx(4.0f)));
            ImGui::PushStyleVar(ImGuiStyleVar_ItemSpacing, ImVec2(0.0f, UiPx(2.0f)));
            ImGui::PushStyleVar(ImGuiStyleVar_Alpha, ct);
            if (ImGui::BeginPopupEx(id, ImGuiWindowFlags_AlwaysAutoResize | ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoSavedSettings))
            {
                for (int i = 0; i < count; ++i)
                {
                    if (entry(items[i], i == *current, UiPx(24.0f), UiPx(8.0f)))
                    {
                        *current = i;
                        changed = true;
                        ImGui::CloseCurrentPopup();
                    }
                }
                ImGui::EndPopup();
            }
            else
            {
                ct = 0.0f;
            }
            ImGui::PopStyleVar(3);
            return changed;
        }

        inline bool combo_multi(const char* label_, int* mask, const char* const items[], int count)
        {
            using namespace detail;
            ImGuiWindow* w = window();
            ImGuiID id = w->GetID(label_);
            ImVec2 pos = w->DC.CursorPos;
            ImRect box(ImVec2(pos.x, pos.y + UiPx(20.0f)), ImVec2(w->WorkRect.Max.x, pos.y + UiPx(48.0f)));

            ImGui::ItemSize(ImVec2(box.GetWidth(), UiPx(50.0f)));
            if (!ImGui::ItemAdd(box, id))
                return false;

            bool hov, held;
            if (ImGui::ButtonBehavior(box, id, &hov, &held))
                ImGui::OpenPopupEx(id);

            bool open = ImGui::IsPopupOpen(id, ImGuiPopupFlags_None);
            ImDrawList* dl = w->DrawList;
            draw_text(dl, ImVec2(pos.x, pos.y - UiPx(3.0f)), col::text, label_);
            frame(dl, box, open ? col::hovered : col::control, ControlBorderU32());

            std::string preview;
            int selCount = 0;
            for (int i = 0; i < count; ++i)
                if (*mask & (1 << i)) selCount++;
            if (selCount == 0)
                preview = "none";
            else if (selCount == count)
                preview = "all";
            else
            {
                for (int i = 0; i < count; ++i)
                {
                    if (*mask & (1 << i))
                    {
                        if (!preview.empty()) preview += ", ";
                        preview += items[i];
                    }
                }
            }
            dl->PushClipRect(box.Min + ImVec2(UiPx(10.0f), 1.0f), box.Max - ImVec2(UiPx(29.0f), 1.0f), true);
            draw_text(dl, ImVec2(box.Min.x + UiPx(12.0f), centered(box)), col::text, preview.c_str());
            dl->PopClipRect();

            ImVec2 triangle(box.Max.x - UiPx(17.0f), box.GetCenter().y + 1.0f);
            dl->AddTriangleFilled(triangle + ImVec2(-UiPx(5.0f), -UiPx(3.0f)), triangle + ImVec2(UiPx(5.0f), -UiPx(3.0f)), triangle + ImVec2(0.0f, UiPx(3.0f)), open ? col::accent : col::dim);

            if (!open)
                return false;

            bool changed = false;
            const ImVec2 display = ImGui::GetIO().DisplaySize;
            const float popup_h = ImMin(UiPx(320.0f), count * UiPx(26.0f) + UiPx(18.0f));
            const float pos_y = (box.Max.y + popup_h + UiPx(6.0f) > display.y && box.Min.y - popup_h > UiPx(4.0f))
                ? box.Min.y - popup_h - UiPx(4.0f) : box.Max.y + UiPx(4.0f);
            ImGui::SetNextWindowPos(ImVec2(std::clamp(box.Min.x, UiPx(4.0f), ImMax(UiPx(4.0f), display.x - box.GetWidth() - UiPx(4.0f))), pos_y));
            ImGui::SetNextWindowSizeConstraints(ImVec2(box.GetWidth(), 0.0f),
                ImVec2(box.GetWidth(), ImMin(UiPx(320.0f), ImMax(UiPx(100.0f), display.y - UiPx(16.0f)))));
            ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(UiPx(4.0f), UiPx(4.0f)));
            ImGui::PushStyleVar(ImGuiStyleVar_ItemSpacing, ImVec2(0.0f, UiPx(2.0f)));
            if (ImGui::BeginPopupEx(id, ImGuiWindowFlags_AlwaysAutoResize | ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoSavedSettings))
            {
                for (int i = 0; i < count; ++i)
                {
                    bool sel = (*mask & (1 << i)) != 0;
                    if (entry(items[i], sel, UiPx(24.0f), UiPx(8.0f)))
                    {
                        int newMask = *mask ^ (1 << i);
                        if (newMask != 0) // keep at least one part selected
                        {
                            *mask = newMask;
                            changed = true;
                        }
                    }
                }
                ImGui::EndPopup();
            }
            ImGui::PopStyleVar(2);
            return changed;
        }

        inline bool button(const char* label_, float width = 0.0f, float height = UiPx(26.0f))
        {
            using namespace detail;
            ImGuiWindow* w = window();
            ImGuiID id = w->GetID(label_);
            ImVec2 pos = w->DC.CursorPos;
            if (width <= 0.0f)
                width = w->WorkRect.Max.x - pos.x;
            ImRect bb(pos, pos + ImVec2(width, height));

            ImGui::ItemSize(bb.GetSize());
            if (!ImGui::ItemAdd(bb, id))
                return false;

            bool hov, held;
            bool pressed = ImGui::ButtonBehavior(bb, id, &hov, &held);

            ImDrawList* dl = w->DrawList;
            frame(dl, bb, held ? col::control : col::button, ControlBorderU32());
            draw_text(dl, ImVec2(bb.GetCenter().x - text_width(label_) * 0.5f, centered(bb)), hov ? col::bright : col::text, label_);
            return pressed;
        }

        inline bool input(const char* id, char* buf, size_t size, const char* hint = "")
        {
            ImGui::PushStyleVar(ImGuiStyleVar_FramePadding, ImVec2(UiPx(10.0f), (UiPx(28.0f) - ImGui::GetFontSize()) * 0.5f));
            ImGui::PushStyleColor(ImGuiCol_Border, g_colControlBorder);
            ImGui::SetNextItemWidth(-FLT_MIN);
            bool changed = ImGui::InputTextWithHint(id, hint, buf, size);
            DrawProximityEdgeGlow(ImGui::GetWindowDrawList(),
                ImGui::GetItemRectMin(), ImGui::GetItemRectMax(), UiPx(4.0f));
            ImGui::PopStyleColor();
            ImGui::PopStyleVar();
            return changed;
        }

        inline void keybind(const char* id, int* key, int* mode)
        {
            using namespace detail;
            // Poll both physical sides: Alt/Ctrl/Shift may not generate a regular
            // ImGui IsKeyPressed event with every Win32 input backend.
            struct SideModifier { int vk; ImGuiKey imguiKey; };
            static constexpr SideModifier sideModifiers[] = {
                { VK_RMENU, ImGuiKey_RightAlt }, { VK_LMENU, ImGuiKey_LeftAlt },
                { VK_RSHIFT, ImGuiKey_RightShift }, { VK_LSHIFT, ImGuiKey_LeftShift },
                { VK_RCONTROL, ImGuiKey_RightCtrl }, { VK_LCONTROL, ImGuiKey_LeftCtrl },
                { VK_RWIN, ImGuiKey_RightSuper }, { VK_LWIN, ImGuiKey_LeftSuper }
            };
            static bool previousModifierDown[sizeof(sideModifiers) / sizeof(sideModifiers[0])] = {};
            ImGuiWindow* w = window();
            ImGuiID gid = w->GetID(id);
            if (key && mode && *key == 0) *mode = 0;
            bool waiting = (g_activeBindId != nullptr && strcmp(g_activeBindId, id) == 0);
            char namebuf[48];
            if (waiting) snprintf(namebuf, sizeof(namebuf), "...");
            else if (*key == 0) snprintf(namebuf, sizeof(namebuf), "none");
            else snprintf(namebuf, sizeof(namebuf), "%s", GetKeyDisplayName(*key));

            ImRect bb = trailing(ImMax(UiPx(40.0f), text_width(namebuf) + UiPx(20.0f)), UiPx(20.0f), UiPx(4.0f));
            if (ImGui::ItemAdd(bb, gid))
            {
                bool hov, held;
                if (ImGui::ButtonBehavior(bb, gid, &hov, &held))
                {
                    if (!waiting)
                    {
                        g_activeBindId = id;
                        g_bindStartFrame = ImGui::GetFrameCount();
                        if (strcmp(id, "##menu_toggle_key") == 0)
                            g_menuToggleRebindPending = true;
                        // Do not accidentally bind a modifier already being held
                        // while clicking the control.
                        for (size_t i = 0; i < sizeof(sideModifiers) / sizeof(sideModifiers[0]); ++i)
                            previousModifierDown[i] = (GetAsyncKeyState(sideModifiers[i].vk) & 0x8000) != 0;
                        waiting = true;
                    }
                    else
                    {
                        g_activeBindId = nullptr;
                        waiting = false;
                    }
                }

                if (hov && ImGui::IsMouseClicked(ImGuiMouseButton_Right))
                {
                    ImGui::OpenPopupEx(gid);
                }

                if (waiting && ImGui::GetFrameCount() > g_bindStartFrame)
                {
                    // Prefer right Alt before synthetic Ctrl (AltGr on some
                    // keyboard layouts triggers both). Detect rising edges.
                    int capturedKey = 0;
                    for (size_t i = 0; i < sizeof(sideModifiers) / sizeof(sideModifiers[0]); ++i)
                    {
                        const bool down = (GetAsyncKeyState(sideModifiers[i].vk) & 0x8000) != 0;
                        if (down && !previousModifierDown[i] && capturedKey == 0)
                            capturedKey = sideModifiers[i].imguiKey;
                        previousModifierDown[i] = down;
                    }
                    if (capturedKey == 0)
                    {
                        for (int k = ImGuiKey_NamedKey_BEGIN; k < ImGuiKey_NamedKey_END; ++k)
                        {
                            // Side-specific modifiers above are more reliable,
                            // especially when pressing Right Alt / AltGr.
                            if (k == ImGuiKey_LeftAlt || k == ImGuiKey_RightAlt ||
                                k == ImGuiKey_LeftCtrl || k == ImGuiKey_RightCtrl ||
                                k == ImGuiKey_LeftShift || k == ImGuiKey_RightShift ||
                                k == ImGuiKey_LeftSuper || k == ImGuiKey_RightSuper ||
                                k == ImGuiKey_ReservedForModCtrl || k == ImGuiKey_ReservedForModShift ||
                                k == ImGuiKey_ReservedForModAlt || k == ImGuiKey_ReservedForModSuper ||
                                k == ImGuiKey_MouseWheelX || k == ImGuiKey_MouseWheelY)
                                continue;
                            if (ImGui::IsKeyPressed(static_cast<ImGuiKey>(k), false))
                            {
                                capturedKey = k;
                                break;
                            }
                        }
                    }
                    if (capturedKey != 0)
                    {
                        *key = (capturedKey == ImGuiKey_Escape) ? 0 : capturedKey;
                        g_activeBindId = nullptr;
                    }
                    else if (ImGui::IsMouseClicked(0) && !hov)
                    {
                        *key = ImGuiKey_MouseLeft;
                        g_activeBindId = nullptr;
                    }
                    else if (ImGui::IsMouseClicked(1))
                    {
                        *key = ImGuiKey_MouseRight;
                        g_activeBindId = nullptr;
                    }
                }

                frame(w->DrawList, bb, hov ? col::hovered : col::control, ControlBorderU32(), 10.0f);
                draw_text(w->DrawList, ImVec2(bb.GetCenter().x - text_width(namebuf) * 0.5f, centered(bb)), waiting ? col::accent : col::text, namebuf);

                if (ImGui::IsPopupOpen(gid, ImGuiPopupFlags_None))
                {
                    const ImVec2 screen = ImGui::GetIO().DisplaySize;
                    ImVec2 popupPos(bb.Max.x - UiPx(144.0f), bb.Max.y + UiPx(5.0f));
                    popupPos.x = std::clamp(popupPos.x, UiPx(4.0f), ImMax(UiPx(4.0f), screen.x - UiPx(150.0f)));
                    popupPos.y = std::clamp(popupPos.y, UiPx(4.0f), ImMax(UiPx(4.0f), screen.y - UiPx(104.0f)));
                    ImGui::SetNextWindowPos(popupPos, ImGuiCond_Appearing);
                    ImGui::SetNextWindowSize(ImVec2(UiPx(144.0f), UiPx(98.0f)), ImGuiCond_Always);
                    ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(UiPx(6.0f), UiPx(6.0f)));
                    ImGui::PushStyleVar(ImGuiStyleVar_ItemSpacing, ImVec2(0.0f, UiPx(3.0f)));
                    ImGui::PushStyleColor(ImGuiCol_PopupBg, ImColor(col::popup).Value);
                    ImGui::PushStyleColor(ImGuiCol_Text, ImColor(col::text).Value);
                    if (ImGui::BeginPopupEx(gid, ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoSavedSettings | ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoResize))
                    {
                        static const char* const modes[] = { "Always", "Toggle", "Hold" };
                        for (int i = 0; i < 3; ++i)
                        {
                            if (ImGui::Selectable(modes[i], *mode == i, 0, ImVec2(UiPx(132.0f), UiPx(25.0f))))
                            {
                                *mode = i;
                                ImGui::CloseCurrentPopup();
                            }
                        }
                        ImGui::EndPopup();
                    }
                    ImGui::PopStyleColor(2);
                    ImGui::PopStyleVar(2);
                }
            }
        }

        inline bool color(const char* id, float col_[4])
        {
            using namespace detail;
            ImGuiWindow* w = window();
            ImGuiID gid = w->GetID(id);
            ImRect bb = trailing(UiPx(18.0f), UiPx(18.0f));

            if (!ImGui::ItemAdd(bb, gid))
                return false;

            bool hov, held;
            if (ImGui::ButtonBehavior(bb, gid, &hov, &held))
                ImGui::OpenPopupEx(gid);

            ImU32 u32 = ImGui::ColorConvertFloat4ToU32(ImVec4(col_[0], col_[1], col_[2], col_[3]));
            ImGui::RenderColorRectWithAlphaCheckerboard(w->DrawList, bb.Min, bb.Max, u32, UiPx(6.0f), ImVec2(0, 0), UiPx(4.0f));
            DrawProximityEdgeGlow(w->DrawList, bb.Min, bb.Max, UiPx(4.0f));

            if (!ImGui::IsPopupOpen(gid, ImGuiPopupFlags_None))
                return false;

            bool changed = false;
            ImVec2 display = ImGui::GetIO().DisplaySize;
            ImVec2 pop(std::clamp(bb.Max.x - UiPx(196.0f), UiPx(4.0f), ImMax(UiPx(4.0f), display.x - UiPx(202.0f))),
                std::clamp(bb.Max.y + UiPx(6.0f), UiPx(4.0f), ImMax(UiPx(4.0f), display.y - UiPx(290.0f))));
            ImGui::SetNextWindowPos(pop, ImGuiCond_Appearing);
            ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(UiPx(9.0f), UiPx(10.0f)));
            ImGui::PushStyleColor(ImGuiCol_Border,
                ImVec4(g_accent1.x, g_accent1.y, g_accent1.z, 0.32f));
            if (ImGui::BeginPopupEx(gid, ImGuiWindowFlags_AlwaysAutoResize | ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoSavedSettings))
            {
                ImGui::SetWindowFontScale(MenuBodyFontPx() / ImMax(1.0f, g_menuNativeFontPx));
                ImGui::SetNextItemWidth(UiPx(170.0f));
                changed = ImGui::ColorPicker4("##picker", col_,
                    ImGuiColorEditFlags_NoSidePreview | ImGuiColorEditFlags_NoInputs |
                    ImGuiColorEditFlags_AlphaBar);
                ImGui::EndPopup();
            }
            ImGui::PopStyleColor();
            ImGui::PopStyleVar();
            return changed;
        }

        inline void help(const char* tip)
        {
            using namespace detail;
            ImGuiWindow* w = window();
            ImGuiID id = w->GetID(tip);
            ImRect bb = trailing(text_width("?"), ImGui::GetFontSize(), -UiPx(2.0f));

            ImGui::ItemAdd(bb, id);
            bool hov = ImGui::ItemHoverable(bb, id, ImGuiItemFlags_None);
            draw_text(w->DrawList, bb.Min, hov ? col::text : col::faint, "?");

            if (hov)
                ImGui::SetTooltip("%s", tip);
        }

        inline bool chip(const char* label_)
        {
            using namespace detail;
            ImGuiWindow* w = window();
            ImGuiID id = w->GetID(label_);
            ImRect bb = trailing(text_width(label_) + UiPx(12.0f), UiPx(16.0f), UiPx(4.0f));

            if (!ImGui::ItemAdd(bb, id))
                return false;

            bool hov, held;
            bool pressed = ImGui::ButtonBehavior(bb, id, &hov, &held);
            frame(w->DrawList, bb, hov ? col::hovered : col::control, ControlBorderU32());
            draw_text(w->DrawList, ImVec2(bb.Min.x + UiPx(6.0f), centered(bb)), hov ? col::text : col::dim, label_);
            return pressed;
        }

        inline void value(const char* str, ImU32 color = col::text)
        {
            using namespace detail;
            ImRect bb = trailing(text_width(str), ImGui::GetFontSize());
            draw_text(window()->DrawList, bb.Min, color, str);
        }

        inline void draw_badge(ImDrawList* dl, ImVec2 pos, const char* str)
        {
            using namespace detail;
            ImRect bb(pos, pos + ImVec2(text_width(str) + UiPx(16.0f), UiPx(16.0f)));
            frame(dl, bb, col::tint, AccentAlphaU32(46));
            draw_text(dl, ImVec2(bb.Min.x + UiPx(8.0f), centered(bb)), col::accent, str);
        }

        inline const char* KeyName(int key) { return GetKeyDisplayName(key); }

        inline void PushStyle()
        {
            ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(0, 0));
            ImGui::PushStyleVar(ImGuiStyleVar_ItemSpacing, ImVec2(UiPx(8.0f), UiPx(8.0f)));
            ImGui::PushStyleVar(ImGuiStyleVar_ChildRounding, UiPx(6.0f));
            ImGui::PushStyleVar(ImGuiStyleVar_ChildBorderSize, 1.0f);
            ImGui::PushStyleVar(ImGuiStyleVar_PopupRounding, UiPx(4.0f));
            ImGui::PushStyleVar(ImGuiStyleVar_PopupBorderSize, 1.0f);
            ImGui::PushStyleVar(ImGuiStyleVar_FrameRounding, UiPx(4.0f));
            ImGui::PushStyleVar(ImGuiStyleVar_FrameBorderSize, 1.0f);
            ImGui::PushStyleVar(ImGuiStyleVar_ScrollbarSize, UiPx(4.0f));
            ImGui::PushStyleVar(ImGuiStyleVar_ScrollbarRounding, UiPx(2.0f));

            ImGui::PushStyleColor(ImGuiCol_Text, ImColor(col::text).Value);
            ImGui::PushStyleColor(ImGuiCol_TextDisabled, ImColor(col::dim).Value);
            ImGui::PushStyleColor(ImGuiCol_ChildBg, ImColor(col::panel).Value);
            ImGui::PushStyleColor(ImGuiCol_PopupBg, ImColor(col::popup).Value);
            ImGui::PushStyleColor(ImGuiCol_Border, ImColor(col::outline).Value);
            ImGui::PushStyleColor(ImGuiCol_FrameBg, ImColor(col::control).Value);
            ImGui::PushStyleColor(ImGuiCol_FrameBgActive, ImColor(col::control).Value);
            ImGui::PushStyleColor(ImGuiCol_FrameBgHovered, ImColor(col::hovered).Value);
            ImGui::PushStyleColor(ImGuiCol_TextSelectedBg, ImVec4(g_accent1.x, g_accent1.y, g_accent1.z, 0.30f));
            ImGui::PushStyleColor(ImGuiCol_ScrollbarBg, ImVec4(0, 0, 0, 0));
            ImGui::PushStyleColor(ImGuiCol_ScrollbarGrab, ImColor(col::check).Value);
            ImGui::PushStyleColor(ImGuiCol_ScrollbarGrabHovered, ImColor(col::check).Value);
            ImGui::PushStyleColor(ImGuiCol_ScrollbarGrabActive, ImColor(col::check).Value);
            ImGui::PushStyleColor(ImGuiCol_NavCursor, ImVec4(0, 0, 0, 0));
        }
        inline void PopStyle() { ImGui::PopStyleColor(14); ImGui::PopStyleVar(10); }
    }

    inline void DrawSoftWindowGlow(ImDrawList* dl, ImVec2 min, ImVec2 max,
        float rounding = 10.0f, const ImVec4* tint = nullptr, float power = 1.0f)
    {
        const float amount = std::clamp(power * g_glowIntensity, 0.0f, 2.0f);
        if (!dl || amount <= 0.005f || max.x <= min.x || max.y <= min.y) return;
        const ImVec4 c = tint ? *tint : g_accent1;
        const float radius = std::clamp(rounding, 0.0f,
            ImMin(max.x - min.x, max.y - min.y) * 0.5f);
        dl->PushClipRectFullScreen();


        for (int i = 24; i >= 1; --i)
        {
            const float t = (float)i / 24.0f;
            const float spread = 1.0f + 23.0f * t;
            const float a = std::clamp(amount * 0.018f * (1.0f - t) * (1.0f - t), 0.0f, 0.09f);
            dl->AddRect(min - ImVec2(spread, spread), max + ImVec2(spread, spread),
                ImGui::ColorConvertFloat4ToU32(ImVec4(c.x, c.y, c.z, a)),
                radius + spread, ImDrawFlags_RoundCornersAll, 1.0f);
        }
        dl->AddRect(min - ImVec2(0.5f, 0.5f), max + ImVec2(0.5f, 0.5f),
            ImGui::ColorConvertFloat4ToU32(ImVec4(c.x, c.y, c.z,
                std::clamp(amount * 0.24f, 0.0f, 0.48f))),
            radius + 0.5f, ImDrawFlags_RoundCornersAll, 1.25f);
        dl->PopClipRect();
    }

    inline void DrawOverlayBackdrop()
    {
        if (!g_overlayBlur || !g_menuOpen) return;
        static int lastFrame = -1;
        const int nowFrame = ImGui::GetFrameCount();
        if (lastFrame == nowFrame) return;
        lastFrame = nowFrame;
        ImDrawList* bg = ImGui::GetBackgroundDrawList();
        const ImVec2 screen = ImGui::GetIO().DisplaySize;
        if (screen.x <= 0.0f || screen.y <= 0.0f) return;
        if (g_overlayBlurDraw)
            g_overlayBlurDraw(bg, ImVec2(0, 0), screen, g_overlayDimStrength);
        else
            bg->AddRectFilled(ImVec2(0, 0), screen,
                IM_COL32(6, 4, 11, (int)(std::clamp(g_overlayDimStrength, 0.0f, 0.60f) * 255.0f)));
    }

    inline void DrawPixelBox(ImDrawList* dl, ImVec2 min, ImVec2 max, ImU32 bg_col, ImU32 border_light, ImU32 border_dark = IM_COL32(0, 0, 0, 255))
    {
        (void)border_dark;
        ImVec2 p0(floorf(min.x), floorf(min.y));
        ImVec2 p1(floorf(max.x), floorf(max.y));
        dl->AddRectFilled(p0, p1, bg_col, 8.0f);
        dl->AddRect(p0, p1, border_light, 8.0f);
    }
    inline void DrawOutlinedText(ImDrawList* dl, ImFont* font, float font_size, ImVec2 pos, ImU32 text_col, ImU32 outline_col, const char* text)
    {
        (void)outline_col;
        ImVec2 p(floorf(pos.x), floorf(pos.y));
        DrawThemedText(dl, font, font_size, p, text_col, text);
    }
    inline void DrawOutlinedText(ImDrawList* dl, ImVec2 pos, ImU32 text_col, ImU32 outline_col, const char* text)
    {
        DrawOutlinedText(dl, nullptr, 0.0f, pos, text_col, outline_col, text);
    }
    inline void DrawWaveText(ImDrawList* dl, ImFont* font, float font_size, ImVec2 pos, ImU32 text_col, ImU32 outline_col, const char* text)
    {
        (void)outline_col;
        if (!text || text[0] == '\0') return;
        ImFont* f = font ? font : ImGui::GetFont();
        float fs = (font_size > 0.0f) ? font_size : ImGui::GetFontSize();
        DrawThemedText(dl, f, fs, ImVec2(floorf(pos.x), floorf(pos.y)), text_col, text);
    }
    inline void DrawWaveText(ImDrawList* dl, ImVec2 pos, ImU32 text_col, ImU32 outline_col, const char* text)
    {
        DrawWaveText(dl, nullptr, 0.0f, pos, text_col, outline_col, text);
    }
#pragma comment(lib, "winmm.lib")
    inline void UiClick() {}
    inline void UiSliderTick() {}
    inline void DrawTabbedContainer(ImDrawList* dl, ImVec2 min, ImVec2 max, float tab_min_x, float tab_max_x, float tab_top_y, ImU32 bg_col, ImU32 border_light, ImU32 border_dark, ImU32 accent_col)
    {
        (void)border_dark;
        float x0 = floorf(min.x);
        float y0 = floorf(min.y);
        float x1 = floorf(max.x);
        float y1 = floorf(max.y);
        float tx0 = floorf(tab_min_x);
        float tx1 = floorf(tab_max_x);
        float ty0 = floorf(tab_top_y);
        dl->AddRectFilled(ImVec2(x0, y0), ImVec2(x1, y1), bg_col, 8.0f);
        dl->AddRect(ImVec2(x0, y0), ImVec2(x1, y1), border_light, 8.0f);
        dl->AddRectFilled(ImVec2(tx0, ty0), ImVec2(tx1, y0 + 4.0f), AccentAlphaU32(18), 4.0f);
        dl->AddRectFilled(ImVec2(tx0 + 2.0f, ty0), ImVec2(tx1 - 2.0f, ty0 + 2.0f), accent_col, 1.0f);
    }
    inline void DrawGroupBox(ImDrawList* dl, ImVec2 min, ImVec2 max, const char* title, ImFont* font, float font_size, ImU32 bg_col, ImU32 border_light, ImU32 border_dark = IM_COL32(0, 0, 0, 255), ImU32 text_col = TextU32())
    {
        (void)border_dark;
        float x0 = floorf(min.x);
        float y0 = floorf(min.y);
        float x1 = floorf(max.x);
        float y1 = floorf(max.y);
        dl->AddRectFilled(ImVec2(x0, y0), ImVec2(x1, y1), bg_col, 6.0f);
        dl->AddRect(ImVec2(x0, y0), ImVec2(x1, y1), border_light, 6.0f);
        if (title && title[0] != '\0')
        {
            ImFont* f = font ? font : ImGui::GetFont();
            float fs = (font_size > 0.0f) ? font_size : 13.0f;
            ImVec2 text_sz = f->CalcTextSizeA(fs, FLT_MAX, 0.0f, title);
            float text_x = x0 + 12.0f;
            float text_y = floorf(y0 - text_sz.y * 0.5f);
            dl->AddRectFilled(ImVec2(x0 + 6.0f, y0 - 1.0f), ImVec2(x1 - 6.0f, y0 + 1.0f), bg_col);
            DrawOutlinedText(dl, f, fs, ImVec2(text_x, text_y), text_col, border_dark, title);
        }
    }
    inline constexpr float kCheckboxLabelGap = 3.0f;
    inline constexpr float kLabelFontSize = 13.0f;
    inline constexpr float kLabelBandH = kLabelFontSize;
    inline constexpr float kLabeledCtrlH = kLabelBandH + 14.0f;
    inline constexpr float kLabeledBoxH = kLabelBandH + 20.0f;
    inline constexpr float kCheckRowH = 14.0f;
    inline constexpr float kRowGapCb = 4.0f;
    inline constexpr float kCheckRowPitch = kCheckRowH + kRowGapCb;
    inline constexpr float kLabelTextRise = 2.0f;
    inline bool DrawCheckbox(ImDrawList* dl, ImVec2 pos, bool* value, const char* label = nullptr, ImFont* font = nullptr, float font_size = 13.0f, bool ignore_modal = false)
    {
        float x0 = floorf(pos.x);
        float y0 = floorf(pos.y);
        float w = 14.0f;
        float h = 14.0f;
        float x1 = x0 + w;
        float y1 = y0 + h;
        ImGuiIO& io = ImGui::GetIO();
        ImVec2 m = io.MousePos;
        float total_w = w;
        ImFont* f = font ? font : ImGui::GetFont();
        float fs = (font_size > 0.0f) ? font_size : 13.0f;
        ImVec2 text_sz(0.0f, 0.0f);
        if (label && label[0] != '\0')
        {
            text_sz = f->CalcTextSizeA(fs, FLT_MAX, 0.0f, label);
            total_w += kCheckboxLabelGap + text_sz.x;
        }
        bool is_hov = (m.x >= x0 && m.x <= x0 + total_w && m.y >= y0 && m.y <= y1);
        if (!ignore_modal && IsModalActive()) is_hov = false;
        if (is_hov)
        {
            ImGui::SetMouseCursor(ImGuiMouseCursor_Hand);
            if (ImGui::IsMouseClicked(0))
            {
                *value = !*value;
                UiClick();
            }
        }
        const ImU32 border_dark = IM_COL32(0, 0, 0, 255);
        const ImU32 border_light = ControlBorderU32();
        if (*value)
        {
            dl->AddRectFilled(ImVec2(x0, y0), ImVec2(x1, y1), AccentU32(), 3.0f);
            dl->AddRect(ImVec2(x0, y0), ImVec2(x1, y1), border_light, 3.0f);
        }
        else
        {
            dl->AddRectFilled(ImVec2(x0, y0), ImVec2(x1, y1), CtrlBgU32(), 3.0f);
            dl->AddRect(ImVec2(x0, y0), ImVec2(x1, y1), border_light, 3.0f);
        }
        if (label && label[0] != '\0')
        {
            float text_x = x1 + kCheckboxLabelGap;
            float text_y = floorf(y0 + (h - text_sz.y) * 0.5f);
            ImU32 col_label = *value ? TextU32() : TextDimU32();
            DrawOutlinedText(dl, f, fs, ImVec2(text_x, text_y), col_label, border_dark, label);
        }
        return is_hov;
    }
    inline int HexVal(char c)
    {
        if (c >= '0' && c <= '9') return c - '0';
        if (c >= 'a' && c <= 'f') return c - 'a' + 10;
        if (c >= 'A' && c <= 'F') return c - 'A' + 10;
        return -1;
    }
    inline bool DrawColorPicker(const char* id, ImDrawList* dl, ImVec2 pos, ImVec2 size, ImVec4* col, bool* outline_opt = nullptr, ImVec4* outline_col = nullptr)
    {
        bool out_res = false;
        if (outline_col != nullptr && outline_opt != nullptr && *outline_opt)
        {
            char out_id[64];
            snprintf(out_id, sizeof(out_id), "%s_out", id ? id : "##cp");
            float out_x = pos.x - (size.x + 6.0f);
            float out_y = pos.y;
            out_res = DrawColorPicker(out_id, dl, ImVec2(out_x, out_y), size, outline_col, outline_opt, nullptr);
        }
        float x0 = floorf(pos.x);
        float y0 = floorf(pos.y);
        float x1 = floorf(x0 + size.x);
        float y1 = floorf(y0 + size.y);
        ImGuiIO& io = ImGui::GetIO();
        ImVec2 m = io.MousePos;
        char ctx_popup_id[64];
        snprintf(ctx_popup_id, sizeof(ctx_popup_id), "%s##cp_ctx", id);
        bool is_hov = (m.x >= x0 && m.x <= x1 && m.y >= y0 && m.y <= y1);
        bool own_open_cp = ImGui::IsPopupOpen(id) || ImGui::IsPopupOpen(ctx_popup_id);
        if (ImGui::IsPopupOpen(nullptr, ImGuiPopupFlags_AnyPopup) && !own_open_cp && !g_inQuestionPopup)
            is_hov = false;
        if (is_hov)
        {
            ImGui::SetMouseCursor(ImGuiMouseCursor_Hand);
            if (ImGui::IsMouseClicked(0))
            {
                ImGui::OpenPopup(id);
                UiClick();
            }
            else if (ImGui::IsMouseClicked(1))
            {
                ImGui::OpenPopup(ctx_popup_id);
            }
        }
        const ImU32 border_dark = IM_COL32(0, 0, 0, 255);
        const ImU32 border_light = BorderU32();
        ImU32 col_u32 = ImGui::ColorConvertFloat4ToU32(*col);
        dl->AddRectFilled(ImVec2(x0, y0), ImVec2(x1, y1), col_u32, 3.0f);
        dl->AddRect(ImVec2(x0, y0), ImVec2(x1, y1), border_light, 3.0f);
        const float sv_w = 160.0f;
        const float sv_h = 160.0f;
        const float bar_h = 10.0f;
        const float pad = 8.0f;
        const float margin = 8.0f;
        float popup_w = sv_w + margin * 2.0f;
        float popup_h = sv_h + pad + bar_h + pad + bar_h + margin * 2.0f;
        ImVec2 popup_pos(floorf(x1 - popup_w), floorf(y1 + 4.0f));
        ImGui::SetNextWindowPos(popup_pos, ImGuiCond_Appearing);
        ImGui::SetNextWindowSize(ImVec2(popup_w, popup_h), ImGuiCond_Always);
        ImGui::PushStyleColor(ImGuiCol_PopupBg, g_colCtrl);
        ImGui::PushStyleColor(ImGuiCol_Border, ImVec4(0.0f, 0.0f, 0.0f, 0.0f));
        ImGui::PushStyleVar(ImGuiStyleVar_WindowBorderSize, 0.0f);
        ImGui::PushStyleVar(ImGuiStyleVar_WindowRounding, 0.0f);
        ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(margin, margin));
        if (ImGui::BeginPopup(id, ImGuiWindowFlags_NoMove))
        {
            ImDrawList* pdl = ImGui::GetWindowDrawList();
            ImVec2 w_min = ImGui::GetWindowPos();
            w_min.x = floorf(w_min.x);
            w_min.y = floorf(w_min.y);
            ImVec2 w_max = ImVec2(w_min.x + popup_w, w_min.y + popup_h);
            DrawPixelBox(pdl, w_min, w_max, CtrlBgU32(), border_light, border_dark);
            ImGui::Dummy(ImVec2(sv_w, sv_h + pad + bar_h + pad + bar_h));
            float sv_x0 = w_min.x + margin;
            float sv_y0 = w_min.y + margin;
            float sv_x1 = sv_x0 + sv_w;
            float sv_y1 = sv_y0 + sv_h;
            float hue_y0 = sv_y1 + pad;
            float hue_y1 = hue_y0 + bar_h;
            float alpha_y0 = hue_y1 + pad;
            float alpha_y1 = alpha_y0 + bar_h;
            float h = 0.0f, s = 0.0f, v = 0.0f;
            ImGui::ColorConvertRGBtoHSV(col->x, col->y, col->z, h, s, v);
            static std::unordered_map<std::string, float> s_savedH;
            std::string hkey = id ? id : "##cp";
            auto hIt = s_savedH.find(hkey);
            if (hIt == s_savedH.end())
            {
                s_savedH[hkey] = h;
                hIt = s_savedH.find(hkey);
            }
            if (s > 0.001f)
            {
                hIt->second = h;
            }
            else
            {
                h = hIt->second;
            }
            static std::string s_activePid;
            static int s_activeHandle = 0;
            if (ImGui::IsMouseClicked(0))
            {
                if (m.x >= sv_x0 && m.x <= sv_x1 && m.y >= sv_y0 && m.y <= sv_y1)
                {
                    s_activePid = id ? id : "";
                    s_activeHandle = 1;
                }
                else if (m.x >= sv_x0 && m.x <= sv_x1 && m.y >= hue_y0 && m.y <= hue_y1)
                {
                    s_activePid = id ? id : "";
                    s_activeHandle = 2;
                }
                else if (m.x >= sv_x0 && m.x <= sv_x1 && m.y >= alpha_y0 && m.y <= alpha_y1)
                {
                    s_activePid = id ? id : "";
                    s_activeHandle = 3;
                }
            }
            if (!ImGui::IsMouseDown(0))
            {
                s_activePid.clear();
                s_activeHandle = 0;
            }
            bool own_drag = (!s_activePid.empty() && id != nullptr && s_activePid == id);
            int active_drag = own_drag ? s_activeHandle : 0;
            if (active_drag == 1)
            {
                s = Clamp((m.x - sv_x0) / sv_w, 0.0f, 1.0f);
                v = Clamp(1.0f - (m.y - sv_y0) / sv_h, 0.0f, 1.0f);
                float r, g, b;
                ImGui::ColorConvertHSVtoRGB(h, s, v, r, g, b);
                col->x = r;
                col->y = g;
                col->z = b;
            }
            else if (active_drag == 2)
            {
                h = Clamp((m.x - sv_x0) / sv_w, 0.0f, 0.999f);
                hIt->second = h;
                float r, g, b;
                ImGui::ColorConvertHSVtoRGB(h, s, v, r, g, b);
                col->x = r;
                col->y = g;
                col->z = b;
            }
            else if (active_drag == 3)
            {
                col->w = Clamp((m.x - sv_x0) / sv_w, 0.0f, 1.0f);
            }
            float pure_r, pure_g, pure_b;
            ImGui::ColorConvertHSVtoRGB(h, 1.0f, 1.0f, pure_r, pure_g, pure_b);
            ImU32 col_pure_hue = ImGui::ColorConvertFloat4ToU32(ImVec4(pure_r, pure_g, pure_b, 1.0f));
            ImU32 col_white = IM_COL32(255, 255, 255, 255);
            pdl->AddRectFilledMultiColor(ImVec2(sv_x0, sv_y0), ImVec2(sv_x1, sv_y1), col_white, col_pure_hue, col_pure_hue, col_white);
            pdl->AddRectFilledMultiColor(ImVec2(sv_x0, sv_y0), ImVec2(sv_x1, sv_y1), IM_COL32(0, 0, 0, 0), IM_COL32(0, 0, 0, 0), IM_COL32(0, 0, 0, 255), IM_COL32(0, 0, 0, 255));
            pdl->AddRectFilled(ImVec2(sv_x0, sv_y0), ImVec2(sv_x1, sv_y0 + 1.0f), border_dark);
            pdl->AddRectFilled(ImVec2(sv_x0, sv_y1 - 1.0f), ImVec2(sv_x1, sv_y1), border_dark);
            pdl->AddRectFilled(ImVec2(sv_x0, sv_y0), ImVec2(sv_x0 + 1.0f, sv_y1), border_dark);
            pdl->AddRectFilled(ImVec2(sv_x1 - 1.0f, sv_y0), ImVec2(sv_x1, sv_y1), border_dark);
            float cur_x = Clamp(sv_x0 + s * sv_w, sv_x0, sv_x1);
            float cur_y = Clamp(sv_y0 + (1.0f - v) * sv_h, sv_y0, sv_y1);
            pdl->AddCircle(ImVec2(cur_x, cur_y), 4.5f, IM_COL32(0, 0, 0, 255), 16, 2.5f);
            pdl->AddCircle(ImVec2(cur_x, cur_y), 4.5f, IM_COL32(255, 255, 255, 255), 16, 1.5f);
            float seg_w = sv_w / 6.0f;
            for (int i = 0; i < 6; i++)
            {
                float x_a = floorf(sv_x0 + (float)i * seg_w);
                float x_b = (i == 5) ? sv_x1 : floorf(sv_x0 + (float)(i + 1) * seg_w);
                float r0, g0, b0, r1, g1, b1;
                ImGui::ColorConvertHSVtoRGB((float)i / 6.0f, 1.0f, 1.0f, r0, g0, b0);
                ImGui::ColorConvertHSVtoRGB((float)(i + 1) / 6.0f, 1.0f, 1.0f, r1, g1, b1);
                ImU32 c0 = ImGui::ColorConvertFloat4ToU32(ImVec4(r0, g0, b0, 1.0f));
                ImU32 c1 = ImGui::ColorConvertFloat4ToU32(ImVec4(r1, g1, b1, 1.0f));
                pdl->AddRectFilledMultiColor(ImVec2(x_a, hue_y0), ImVec2(x_b, hue_y1), c0, c1, c1, c0);
            }
            pdl->AddRectFilled(ImVec2(sv_x0, hue_y0), ImVec2(sv_x1, hue_y0 + 1.0f), border_dark);
            pdl->AddRectFilled(ImVec2(sv_x0, hue_y1 - 1.0f), ImVec2(sv_x1, hue_y1), border_dark);
            pdl->AddRectFilled(ImVec2(sv_x0, hue_y0), ImVec2(sv_x0 + 1.0f, hue_y1), border_dark);
            pdl->AddRectFilled(ImVec2(sv_x1 - 1.0f, hue_y0), ImVec2(sv_x1, hue_y1), border_dark);
            float hue_cur_x = Clamp(sv_x0 + h * sv_w, sv_x0, sv_x1);
            float hue_cur_y = floorf((hue_y0 + hue_y1) * 0.5f);
            pdl->AddCircle(ImVec2(hue_cur_x, hue_cur_y), 4.5f, IM_COL32(0, 0, 0, 255), 16, 2.5f);
            pdl->AddCircle(ImVec2(hue_cur_x, hue_cur_y), 4.5f, IM_COL32(255, 255, 255, 255), 16, 1.5f);
            pdl->AddRectFilled(ImVec2(sv_x0, alpha_y0), ImVec2(sv_x1, alpha_y1), IM_COL32(20, 24, 32, 255));
            ImU32 c_a0 = ImGui::ColorConvertFloat4ToU32(ImVec4(col->x, col->y, col->z, 0.0f));
            ImU32 c_a1 = ImGui::ColorConvertFloat4ToU32(ImVec4(col->x, col->y, col->z, 1.0f));
            pdl->AddRectFilledMultiColor(ImVec2(sv_x0, alpha_y0), ImVec2(sv_x1, alpha_y1), c_a0, c_a1, c_a1, c_a0);
            pdl->AddRectFilled(ImVec2(sv_x0, alpha_y0), ImVec2(sv_x1, alpha_y0 + 1.0f), border_dark);
            pdl->AddRectFilled(ImVec2(sv_x0, alpha_y1 - 1.0f), ImVec2(sv_x1, alpha_y1), border_dark);
            pdl->AddRectFilled(ImVec2(sv_x0, alpha_y0), ImVec2(sv_x0 + 1.0f, alpha_y1), border_dark);
            pdl->AddRectFilled(ImVec2(sv_x1 - 1.0f, alpha_y0), ImVec2(sv_x1, alpha_y1), border_dark);
            float alpha_cur_x = Clamp(sv_x0 + col->w * sv_w, sv_x0, sv_x1);
            float alpha_cur_y = floorf((alpha_y0 + alpha_y1) * 0.5f);
            pdl->AddCircle(ImVec2(alpha_cur_x, alpha_cur_y), 4.5f, IM_COL32(0, 0, 0, 255), 16, 2.5f);
            pdl->AddCircle(ImVec2(alpha_cur_x, alpha_cur_y), 4.5f, IM_COL32(255, 255, 255, 255), 16, 1.5f);
            ImGui::EndPopup();
        }
        ImGui::PopStyleVar(3);
        ImGui::PopStyleColor(2);
        const float ctx_w = (outline_opt != nullptr) ? 96.0f : 85.0f;
        const float ctx_item_h = 18.0f;
        const float ctx_pad_y = 2.0f;
        int ctx_count = (outline_opt != nullptr) ? 3 : 2;
        float ctx_h = ctx_pad_y * 2.0f + ctx_item_h * (float)ctx_count;
        ImVec2 ctx_pos(floorf(x0), floorf(y1 + 4.0f));
        ImVec2 win_pos = ImGui::GetWindowPos();
        ImVec2 win_sz = ImGui::GetWindowSize();
        if (ctx_pos.x + ctx_w > win_pos.x + win_sz.x - 10.0f)
        {
            ctx_pos.x = floorf(x1 - ctx_w);
        }
        if (ctx_pos.y + ctx_h > win_pos.y + win_sz.y - 10.0f)
        {
            ctx_pos.y = floorf(y0 - ctx_h - 4.0f);
        }
        ImGui::SetNextWindowPos(ctx_pos, ImGuiCond_Appearing);
        ImGui::SetNextWindowSize(ImVec2(ctx_w, ctx_h), ImGuiCond_Always);
        ImGui::PushStyleColor(ImGuiCol_PopupBg, g_colCtrl);
        ImGui::PushStyleColor(ImGuiCol_Border, ImVec4(0.0f, 0.0f, 0.0f, 0.0f));
        ImGui::PushStyleVar(ImGuiStyleVar_WindowBorderSize, 0.0f);
        ImGui::PushStyleVar(ImGuiStyleVar_WindowRounding, 0.0f);
        ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(0.0f, 0.0f));
        if (ImGui::BeginPopup(ctx_popup_id, ImGuiWindowFlags_NoMove))
        {
            ImDrawList* pdl = ImGui::GetWindowDrawList();
            ImVec2 w_min = ImGui::GetWindowPos();
            w_min.x = floorf(w_min.x);
            w_min.y = floorf(w_min.y);
            ImVec2 w_max = ImVec2(w_min.x + ctx_w, w_min.y + ctx_h);
            DrawPixelBox(pdl, w_min, w_max, CtrlBgU32(), border_light, border_dark);
            ImGui::Dummy(ImVec2(ctx_w, ctx_h));
            const char* ctx_items[] = { "Copy hex", "Paste hex" };
            ImFont* f = g_fontSmall ? g_fontSmall : ImGui::GetFont();
            float fs = 13.0f;
            for (int i = 0; i < ctx_count; i++)
            {
                float it_y0 = floorf(w_min.y + ctx_pad_y + (float)i * ctx_item_h);
                float it_y1 = it_y0 + ctx_item_h;
                float it_x0 = w_min.x + 2.0f;
                float it_x1 = w_max.x - 2.0f;
                bool it_hov = (m.x >= it_x0 && m.x <= it_x1 && m.y >= it_y0 && m.y <= it_y1);
                if (it_hov)
                {
                    ImGui::SetMouseCursor(ImGuiMouseCursor_Hand);
                    pdl->AddRectFilled(ImVec2(it_x0, it_y0), ImVec2(it_x1, it_y1), CtrlHovU32());
                    if (ImGui::IsMouseClicked(0))
                    {
                        if (i == 0)
                        {
                            float cr = Clamp(col->x, 0.0f, 1.0f);
                            float cg = Clamp(col->y, 0.0f, 1.0f);
                            float cb = Clamp(col->z, 0.0f, 1.0f);
                            float ca = Clamp(col->w, 0.0f, 1.0f);
                            int ir = (int)(cr * 255.0f + 0.5f);
                            int ig = (int)(cg * 255.0f + 0.5f);
                            int ib = (int)(cb * 255.0f + 0.5f);
                            int ia = (int)(ca * 255.0f + 0.5f);
                            char hex_buf[16];
                            if (ia < 255)
                            {
                                snprintf(hex_buf, sizeof(hex_buf), "#%02X%02X%02X%02X", ir, ig, ib, ia);
                            }
                            else
                            {
                                snprintf(hex_buf, sizeof(hex_buf), "#%02X%02X%02X", ir, ig, ib);
                            }
                            ImGui::SetClipboardText(hex_buf);
                        }
                        else if (i == 1)
                        {
                            const char* clip = ImGui::GetClipboardText();
                            if (clip)
                            {
                                while (*clip == ' ' || *clip == '\t' || *clip == '\r' || *clip == '\n') clip++;
                                if (*clip == '#') clip++;
                                else if (clip[0] == '0' && (clip[1] == 'x' || clip[1] == 'X')) clip += 2;
                                int hlen = 0;
                                while (HexVal(clip[hlen]) >= 0) hlen++;
                                if (hlen == 6)
                                {
                                    int r = (HexVal(clip[0]) << 4) | HexVal(clip[1]);
                                    int g = (HexVal(clip[2]) << 4) | HexVal(clip[3]);
                                    int b = (HexVal(clip[4]) << 4) | HexVal(clip[5]);
                                    col->x = (float)r / 255.0f;
                                    col->y = (float)g / 255.0f;
                                    col->z = (float)b / 255.0f;
                                    col->w = 1.0f;
                                }
                                else if (hlen == 8)
                                {
                                    int r = (HexVal(clip[0]) << 4) | HexVal(clip[1]);
                                    int g = (HexVal(clip[2]) << 4) | HexVal(clip[3]);
                                    int b = (HexVal(clip[4]) << 4) | HexVal(clip[5]);
                                    int a = (HexVal(clip[6]) << 4) | HexVal(clip[7]);
                                    col->x = (float)r / 255.0f;
                                    col->y = (float)g / 255.0f;
                                    col->z = (float)b / 255.0f;
                                    col->w = (float)a / 255.0f;
                                }
                                else if (hlen == 3)
                                {
                                    int r = HexVal(clip[0]) * 17;
                                    int g = HexVal(clip[1]) * 17;
                                    int b = HexVal(clip[2]) * 17;
                                    col->x = (float)r / 255.0f;
                                    col->y = (float)g / 255.0f;
                                    col->z = (float)b / 255.0f;
                                    col->w = 1.0f;
                                }
                            }
                        }
                        ImGui::CloseCurrentPopup();
                    }
                    else if (i == 2 && outline_opt)
                    {
                        *outline_opt = !*outline_opt;
                        if (outline_col == nullptr && !*outline_opt)
                        {
                            ImGui::CloseCurrentPopup();
                        }
                    }
                }
                if (i < 2)
                {
                    ImU32 it_text_col = it_hov ? TextU32() : TextDimU32();
                    ImVec2 it_sz = f->CalcTextSizeA(fs, FLT_MAX, 0.0f, ctx_items[i]);
                    float it_tx = floorf(w_min.x + (ctx_w - it_sz.x) * 0.5f);
                    float it_ty = floorf(it_y0 + (ctx_item_h - it_sz.y) * 0.5f);
                    DrawOutlinedText(pdl, f, fs, ImVec2(it_tx, it_ty), it_text_col, border_dark, ctx_items[i]);
                }
                else if (i == 2 && outline_opt)
                {
                    float cb_sz = 10.0f;
                    float cb_x0 = it_x0 + 6.0f;
                    float cb_y0 = floorf(it_y0 + (ctx_item_h - cb_sz) * 0.5f);
                    float cb_x1 = cb_x0 + cb_sz;
                    float cb_y1 = cb_y0 + cb_sz;
                    pdl->AddRectFilled(ImVec2(cb_x0, cb_y0), ImVec2(cb_x1, cb_y1), border_dark);
                    if (*outline_opt)
                    {
                        pdl->AddRectFilled(ImVec2(cb_x0 + 1.0f, cb_y0 + 1.0f), ImVec2(cb_x1 - 1.0f, cb_y1 - 1.0f), AccentDimU32());
                        pdl->AddRectFilled(ImVec2(cb_x0 + 2.0f, cb_y0 + 2.0f), ImVec2(cb_x1 - 2.0f, cb_y1 - 2.0f), border_light);
                    }
                    else
                    {
                        pdl->AddRectFilled(ImVec2(cb_x0 + 1.0f, cb_y0 + 1.0f), ImVec2(cb_x1 - 1.0f, cb_y1 - 1.0f), border_light);
                        pdl->AddRectFilled(ImVec2(cb_x0 + 2.0f, cb_y0 + 2.0f), ImVec2(cb_x1 - 2.0f, cb_y1 - 2.0f), CtrlBgU32());
                    }
                    ImVec2 t_sz = f->CalcTextSizeA(fs, FLT_MAX, 0.0f, "Outline");
                    float tx = cb_x1 + 6.0f;
                    float ty = floorf(it_y0 + (ctx_item_h - t_sz.y) * 0.5f);
                    ImU32 it_text_col = *outline_opt ? TextU32() : TextDimU32();
                    DrawOutlinedText(pdl, f, fs, ImVec2(tx, ty), it_text_col, border_dark, "Outline");
                }
            }
            ImGui::EndPopup();
        }
        ImGui::PopStyleVar(3);
        ImGui::PopStyleColor(2);
        return is_hov || own_open_cp || out_res;
    }
    inline const char* GetKeyDisplayName(int key)
    {
        if (key == ImGuiKey_MouseLeft) return "M1";
        if (key == ImGuiKey_MouseRight) return "M2";
        if (key == ImGuiKey_MouseMiddle) return "M3";
        if (key == ImGuiKey_MouseX1) return "X1";
        if (key == ImGuiKey_MouseX2) return "X2";
        if (key == ImGuiKey_LeftShift) return "LShift";
        if (key == ImGuiKey_RightShift) return "RShift";
        if (key == ImGuiKey_LeftCtrl) return "LCtrl";
        if (key == ImGuiKey_RightCtrl) return "RCtrl";
        if (key == ImGuiKey_LeftAlt) return "LAlt";
        if (key == ImGuiKey_RightAlt) return "RAlt";
        const char* name = ImGui::GetKeyName((ImGuiKey)key);
        return name ? name : "None";
    }
    inline bool DrawKeybind(const char* id, ImDrawList* dl, ImVec2 right_edge, int* key, int* mode, ImFont* font = nullptr, float font_size = 13.0f)
    {
        if (!g_menuOpen)
        {
            g_activeBindId = nullptr;
        }
        bool is_binding = (g_activeBindId != nullptr && (g_activeBindId == id || strcmp(g_activeBindId, id) == 0));
        ImGuiIO& io = ImGui::GetIO();
        ImVec2 m = io.MousePos;
        if (is_binding && ImGui::GetFrameCount() > g_bindStartFrame)
        {
            bool kb_any_popup = !g_inQuestionPopup && ImGui::IsPopupOpen(nullptr, ImGuiPopupFlags_AnyPopup);
            if (ImGui::IsKeyPressed(ImGuiKey_Escape) || ImGui::IsKeyPressed(ImGuiKey_Delete))
            {
                *key = 0;
                g_activeBindId = nullptr;
                is_binding = false;
            }
            else if (!kb_any_popup && ImGui::IsMouseClicked(0))
            {
                *key = ImGuiKey_MouseLeft;
                g_activeBindId = nullptr;
                is_binding = false;
            }
            else if (!kb_any_popup && ImGui::IsMouseClicked(1))
            {
                *key = ImGuiKey_MouseRight;
                g_activeBindId = nullptr;
                is_binding = false;
            }
            else if (!kb_any_popup && ImGui::IsMouseClicked(2))
            {
                *key = ImGuiKey_MouseMiddle;
                g_activeBindId = nullptr;
                is_binding = false;
            }
            else if (!kb_any_popup && ImGui::IsMouseClicked(3))
            {
                *key = ImGuiKey_MouseX1;
                g_activeBindId = nullptr;
                is_binding = false;
            }
            else if (!kb_any_popup && ImGui::IsMouseClicked(4))
            {
                *key = ImGuiKey_MouseX2;
                g_activeBindId = nullptr;
                is_binding = false;
            }
            else
            {
                for (int k = ImGuiKey_NamedKey_BEGIN; k < ImGuiKey_NamedKey_END; k++)
                {
                    if (k == ImGuiKey_ReservedForModCtrl || k == ImGuiKey_ReservedForModShift ||
                        k == ImGuiKey_ReservedForModAlt || k == ImGuiKey_ReservedForModSuper ||
                        k == ImGuiKey_MouseWheelX || k == ImGuiKey_MouseWheelY)
                    {
                        continue;
                    }
                    if (ImGui::IsKeyPressed((ImGuiKey)k))
                    {
                        *key = k;
                        g_activeBindId = nullptr;
                        is_binding = false;
                        break;
                    }
                }
            }
        }
        char display_buf[64];
        if (is_binding)
        {
            snprintf(display_buf, sizeof(display_buf), "[ ]");
        }
        else if (*key == 0)
        {
            snprintf(display_buf, sizeof(display_buf), "[ . . . ]");
        }
        else
        {
            snprintf(display_buf, sizeof(display_buf), "[ %s ]", GetKeyDisplayName(*key));
        }
        ImFont* f = font ? font : ImGui::GetFont();
        float fs = (font_size > 0.0f) ? font_size : 13.0f;
        ImVec2 text_sz = f->CalcTextSizeA(fs, FLT_MAX, 0.0f, display_buf);
        float right_x = floorf(right_edge.x);
        float text_x = floorf(right_x - text_sz.x);
        float y0 = floorf(right_edge.y);
        float text_y = floorf(y0 + (14.0f - text_sz.y) * 0.5f);
        float hit_x0 = text_x - 3.0f;
        float hit_x1 = right_x + 3.0f;
        float hit_y0 = y0 - 2.0f;
        float hit_y1 = y0 + 16.0f;
        bool is_hov = (m.x >= hit_x0 && m.x <= hit_x1 && m.y >= hit_y0 && m.y <= hit_y1);
        char popup_id[64];
        snprintf(popup_id, sizeof(popup_id), "##kb_pop_%s", id);
        bool kb_own_popup = ImGui::IsPopupOpen(popup_id);
        if (ImGui::IsPopupOpen(nullptr, ImGuiPopupFlags_AnyPopup) && !kb_own_popup && !g_inQuestionPopup)
            is_hov = false;
        if (is_hov && !is_binding)
        {
            ImGui::SetMouseCursor(ImGuiMouseCursor_Hand);
            if (ImGui::IsMouseClicked(0))
            {
                g_activeBindId = id;
                g_bindStartFrame = ImGui::GetFrameCount();
                is_binding = true;
                UiClick();
                snprintf(display_buf, sizeof(display_buf), "[ ]");
                text_sz = f->CalcTextSizeA(fs, FLT_MAX, 0.0f, display_buf);
                text_x = floorf(right_x - text_sz.x);
            }
            else if (ImGui::IsMouseClicked(1))
            {
                ImGui::OpenPopup(popup_id);
            }
        }
        const ImU32 border_dark = IM_COL32(0, 0, 0, 255);
        const ImU32 border_light = BorderU32();
        ImU32 text_col;
        if (is_binding)
        {
            text_col = AccentU32();
        }
        else if (*key != 0)
        {
            text_col = TextU32();
        }
        else
        {
            text_col = TextDimU32();
        }
        DrawOutlinedText(dl, f, fs, ImVec2(text_x, text_y), text_col, border_dark, display_buf);
        if (ImGui::IsPopupOpen(popup_id))
        {
            const float popup_w = 146.0f;
            const float popup_h = 102.0f;
            ImVec2 popup_pos(right_x - popup_w, y0 + 19.0f);
            ImVec2 display = io.DisplaySize;
            popup_pos.x = std::clamp(popup_pos.x, 4.0f, ImMax(4.0f, display.x - popup_w - 4.0f));
            popup_pos.y = std::clamp(popup_pos.y, 4.0f, ImMax(4.0f, display.y - popup_h - 4.0f));
            ImGui::SetNextWindowPos(popup_pos, ImGuiCond_Appearing);
            ImGui::SetNextWindowSize(ImVec2(popup_w, popup_h), ImGuiCond_Always);
            ImGui::PushStyleColor(ImGuiCol_PopupBg, g_colCtrl);
            ImGui::PushStyleColor(ImGuiCol_Text, g_colText);
            ImGui::PushStyleColor(ImGuiCol_HeaderHovered, g_colCtrlHov);
            ImGui::PushStyleVar(ImGuiStyleVar_WindowBorderSize, 1.0f);
            ImGui::PushStyleVar(ImGuiStyleVar_WindowRounding, 7.0f);
            ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(7.0f, 7.0f));
            ImGui::PushStyleVar(ImGuiStyleVar_ItemSpacing, ImVec2(0.0f, 3.0f));
            if (ImGui::BeginPopup(popup_id, ImGuiWindowFlags_NoMove))
            {
                const char* modes[] = { "Always", "Toggle", "Hold" };
                for (int i = 0; i < 3; ++i)
                {
                    if (ImGui::Selectable(modes[i], *mode == i, 0, ImVec2(popup_w - 14.0f, 25.0f)))
                    {
                        *mode = i;
                        UiClick();
                        ImGui::CloseCurrentPopup();
                    }
                }
                ImGui::EndPopup();
            }
            ImGui::PopStyleVar(4);
            ImGui::PopStyleColor(3);
        }
        bool popup_open = ImGui::IsPopupOpen(popup_id);
        return is_hov || popup_open || is_binding;
    }
    inline bool DrawSlider(const char* id, ImDrawList* dl, ImVec2 pos, float width, int* val, int min_val, int max_val, const char* label = nullptr, const char* format = "%d", ImFont* font = nullptr, float font_size = 13.0f, const ImVec4* fillCol = nullptr)
    {
        static const char* s_active_slider_id = nullptr;
        static float s_repeat_timer = 0.0f;
        if (!g_menuOpen && !g_settingsOpen && !g_themeOpen)
        {
            s_active_slider_id = nullptr;
        }
        const int old_slider_val = val ? *val : 0;
        ImGuiIO& io = ImGui::GetIO();
        ImVec2 m = io.MousePos;
        ImFont* f = font ? font : ImGui::GetFont();
        float fs = (font_size > 0.0f) ? font_size : 13.0f;
        float x0 = floorf(pos.x);
        float x1 = floorf(pos.x + width);
        bool has_label = (label && label[0] != '\0');
        float bar_y0 = has_label ? floorf(pos.y + kLabelBandH) : floorf(pos.y);
        float bar_y1 = bar_y0 + 14.0f;
        float btn_minus_x0 = x0;
        float btn_minus_x1 = x0 + 14.0f;
        float btn_plus_x0 = x1 - 14.0f;
        float btn_plus_x1 = x1;
        float bar_x0 = btn_minus_x1 + 4.0f;
        float bar_x1 = btn_plus_x0 - 4.0f;
        bool is_minus_hov = (m.x >= btn_minus_x0 && m.x <= btn_minus_x1 && m.y >= bar_y0 && m.y <= bar_y1);
        bool is_plus_hov = (m.x >= btn_plus_x0 && m.x <= btn_plus_x1 && m.y >= bar_y0 && m.y <= bar_y1);
        bool is_bar_hov = (m.x >= bar_x0 && m.x <= bar_x1 && m.y >= bar_y0 && m.y <= bar_y1);
        // Value-only hit target: click the printed number to type an exact value.
        char previewValue[64];
        snprintf(previewValue, sizeof(previewValue), format ? format : "%d", *val);
        const float valueTextWidth = f->CalcTextSizeA(fs, FLT_MAX, 0.0f, previewValue).x;
        const float hitWidth = (std::min)(bar_x1 - bar_x0 - 2.0f, (std::max)(30.0f, valueTextWidth + 12.0f));
        const float hitLeft = bar_x0 + (bar_x1 - bar_x0 - hitWidth) * 0.5f;
        const bool valueHover = m.x >= hitLeft && m.x <= hitLeft + hitWidth &&
            m.y >= bar_y0 && m.y <= bar_y1;
        const bool valueClick = valueHover && !IsModalActive() && ImGui::IsMouseClicked(0);
        if (valueHover && !IsModalActive()) ImGui::SetMouseCursor(ImGuiMouseCursor_TextInput);
        if (valueHover) is_bar_hov = false;
        bool slider_modal = IsModalActive();
        if (slider_modal)
        {

            is_minus_hov = false;
            is_plus_hov = false;
            is_bar_hov = false;
        }
        if (is_minus_hov || is_plus_hov || is_bar_hov)
        {
            ImGui::SetMouseCursor(ImGuiMouseCursor_Hand);
        }
        if (is_minus_hov && ImGui::IsMouseDown(0))
        {
            if (ImGui::IsMouseClicked(0))
            {
                if (*val > min_val)
                {
                    *val -= 1;
                }
                s_repeat_timer = 0.0f;
            }
            else if (io.MouseDownDuration[0] > 0.35f)
            {
                s_repeat_timer += io.DeltaTime;
                if (s_repeat_timer >= 0.05f)
                {
                    if (*val > min_val)
                    {
                        *val -= 1;
                    }
                    s_repeat_timer = 0.0f;
                }
            }
        }
        else if (is_plus_hov && ImGui::IsMouseDown(0))
        {
            if (ImGui::IsMouseClicked(0))
            {
                if (*val < max_val)
                {
                    *val += 1;
                }
                s_repeat_timer = 0.0f;
            }
            else if (io.MouseDownDuration[0] > 0.35f)
            {
                s_repeat_timer += io.DeltaTime;
                if (s_repeat_timer >= 0.05f)
                {
                    if (*val < max_val)
                    {
                        *val += 1;
                    }
                    s_repeat_timer = 0.0f;
                }
            }
        }
        else if (!ImGui::IsMouseDown(0))
        {
            s_repeat_timer = 0.0f;
        }
        if (is_bar_hov && ImGui::IsMouseClicked(0))
        {
            s_active_slider_id = id;
        }
        bool bar_active = (s_active_slider_id != nullptr && (s_active_slider_id == id || strcmp(s_active_slider_id, id) == 0));
        const float trackSpan = (std::max)(1.f, (float)(max_val - min_val));
        const float trackMin = (*val < min_val) ? min_val - std::ceil((min_val - (float)*val) / trackSpan) * trackSpan : (float)min_val;
        const float trackMax = (*val > max_val) ? max_val + std::ceil(((float)*val - max_val) / trackSpan) * trackSpan : (float)max_val;
        float inner_w = (bar_x1 - 2.0f) - (bar_x0 + 2.0f);
        if (bar_active)
        {
            if (ImGui::IsMouseDown(0))
            {
                if (!slider_modal)
                {
                    float frac = (m.x - (bar_x0 + 2.0f)) / inner_w;
                    frac = Clamp(frac, 0.0f, 1.0f);
                    *val = (int)std::clamp((double)std::round(trackMin + frac * (trackMax - trackMin)),
                        (double)(std::numeric_limits<int>::min)(), (double)(std::numeric_limits<int>::max)());
                }
            }
            else
            {
                s_active_slider_id = nullptr;
                bar_active = false;
            }
        }
        const ImU32 border_dark = IM_COL32(0, 0, 0, 255);
        const ImU32 border_light = BorderU32();
        char val_buf[32];
        snprintf(val_buf, sizeof(val_buf), format ? format : "%d", *val);
        ImVec2 val_sz = f->CalcTextSizeA(fs, FLT_MAX, 0.0f, val_buf);
        if (has_label)
        {
            float text_y = floorf(pos.y - kLabelTextRise);
            ImU32 col_lbl = TextU32();
            DrawOutlinedText(dl, f, fs, ImVec2(x0, text_y), col_lbl, border_dark, label);
        }
        dl->AddRectFilled(ImVec2(btn_minus_x0, bar_y0), ImVec2(btn_minus_x1, bar_y1), CtrlBgU32(), 3.0f);
        dl->AddRect(ImVec2(btn_minus_x0, bar_y0), ImVec2(btn_minus_x1, bar_y1), border_light, 3.0f);
        ImVec2 minus_sz = f->CalcTextSizeA(fs, FLT_MAX, 0.0f, "-");
        float mx = floorf(btn_minus_x0 + (14.0f - minus_sz.x) * 0.5f);
        float my = floorf(bar_y0 + (14.0f - minus_sz.y) * 0.5f);
        DrawOutlinedText(dl, f, fs, ImVec2(mx, my), TextDimU32(), border_dark, "-");
        dl->AddRectFilled(ImVec2(btn_plus_x0, bar_y0), ImVec2(btn_plus_x1, bar_y1), CtrlBgU32(), 3.0f);
        dl->AddRect(ImVec2(btn_plus_x0, bar_y0), ImVec2(btn_plus_x1, bar_y1), border_light, 3.0f);
        ImVec2 plus_sz = f->CalcTextSizeA(fs, FLT_MAX, 0.0f, "+");
        float px = floorf(btn_plus_x0 + (14.0f - plus_sz.x) * 0.5f);
        float py = floorf(bar_y0 + (14.0f - plus_sz.y) * 0.5f);
        DrawOutlinedText(dl, f, fs, ImVec2(px, py), TextDimU32(), border_dark, "+");
        dl->AddRectFilled(ImVec2(bar_x0, bar_y0), ImVec2(bar_x1, bar_y1), CtrlBgU32(), 3.0f);
        dl->AddRect(ImVec2(bar_x0, bar_y0), ImVec2(bar_x1, bar_y1), border_light, 3.0f);
        float frac = (trackMax > trackMin) ? (((float)*val - trackMin) / (trackMax - trackMin)) : 0.0f;
        frac = Clamp(frac, 0.0f, 1.0f);
        static ImGuiStorage s_slider_storage;
        ImGuiID sid = ImGui::GetID(id);
        float current_anim = s_slider_storage.GetFloat(sid, -1.0f);
        if (current_anim < 0.0f)
        {
            current_anim = frac;
        }
        else
        {
            float dt = io.DeltaTime;
            if (dt > 0.05f) dt = 0.05f;
            float speed = 14.0f;
            current_anim += (frac - current_anim) * (1.0f - expf(-speed * dt));
            if (fabsf(frac - current_anim) < 0.0005f)
            {
                current_anim = frac;
            }
        }
        current_anim = Clamp(current_anim, 0.0f, 1.0f);
        s_slider_storage.SetFloat(sid, current_anim);
        float fill_w = floorf(inner_w * current_anim);
        if (fill_w > 0.0f)
        {
            float fill_x1 = bar_x0 + 2.0f + fill_w;
            if (fill_x1 > bar_x1 - 1.0f)
            {
                fill_x1 = bar_x1 - 1.0f;
            }
            ImU32 fillCol32 = fillCol ? ImGui::ColorConvertFloat4ToU32(*fillCol) : AccentU32();
            const float fillWidth = fill_x1 - (bar_x0 + 1.0f);
            if (fillWidth >= 0.75f)
                dl->AddRectFilled(ImVec2(bar_x0 + 1.0f, bar_y0 + 1.0f),
                    ImVec2(fill_x1, bar_y1 - 1.0f), fillCol32,
                    0.5f * ImMin(fillWidth, bar_y1 - bar_y0 - 2.0f));
        }
        float vx = floorf(bar_x0 + (bar_x1 - bar_x0 - val_sz.x) * 0.5f);
        float vy = floorf(bar_y0 + (14.0f - val_sz.y) * 0.5f);
        if (!ui::IsEditingSlider(id)) DrawOutlinedText(dl, f, fs, ImVec2(vx, vy), TextU32(), border_dark, val_buf);
        float total_h = has_label ? kLabeledCtrlH : 14.0f;
        bool is_total_hov = (m.x >= x0 && m.x <= x1 && m.y >= pos.y - kLabelTextRise && m.y <= pos.y + total_h);
        const bool editorChanged = ui::SliderValueEditor(id, ImVec2(hitLeft, bar_y0),
            valueClick, val, min_val, max_val, hitWidth);
        if (slider_modal) return editorChanged;
        if (val && *val != old_slider_val)
            UiSliderTick();
        return is_total_hov || bar_active || is_minus_hov || is_plus_hov;
    }
    inline bool DrawSliderFloat(const char* id, ImDrawList* dl, ImVec2 pos, float width, float* val, float min_val, float max_val, const char* label = nullptr, const char* format = "%.1f", ImFont* font = nullptr, float font_size = 13.0f, const ImVec4* fillCol = nullptr, float step = 1.0f)
    {
        static const char* s_active_sliderf_id = nullptr;
        static float s_repeat_timer_f = 0.0f;
        if (!g_menuOpen && !g_settingsOpen && !g_themeOpen)
        {
            s_active_sliderf_id = nullptr;
        }
        const float old_slider_val = val ? *val : 0.0f;
        // Preserve manually entered values outside the drag-track range.
        ImGuiIO& io = ImGui::GetIO();
        ImVec2 m = io.MousePos;
        ImFont* f = font ? font : ImGui::GetFont();
        float fs = (font_size > 0.0f) ? font_size : 13.0f;
        float x0 = floorf(pos.x);
        float x1 = floorf(pos.x + width);
        bool has_label = (label && label[0] != '\0');
        float bar_y0 = has_label ? floorf(pos.y + kLabelBandH) : floorf(pos.y);
        float bar_y1 = bar_y0 + 14.0f;
        float btn_minus_x0 = x0;
        float btn_minus_x1 = x0 + 14.0f;
        float btn_plus_x0 = x1 - 14.0f;
        float btn_plus_x1 = x1;
        float bar_x0 = btn_minus_x1 + 4.0f;
        float bar_x1 = btn_plus_x0 - 4.0f;
        bool is_minus_hov = (m.x >= btn_minus_x0 && m.x <= btn_minus_x1 && m.y >= bar_y0 && m.y <= bar_y1);
        bool is_plus_hov = (m.x >= btn_plus_x0 && m.x <= btn_plus_x1 && m.y >= bar_y0 && m.y <= bar_y1);
        bool is_bar_hov = (m.x >= bar_x0 && m.x <= bar_x1 && m.y >= bar_y0 && m.y <= bar_y1);
        // Value-only hit target: click the printed number to type an exact value.
        char previewValue[64];
        snprintf(previewValue, sizeof(previewValue), format ? format : "%.1f", (double)*val);
        const float valueTextWidth = f->CalcTextSizeA(fs, FLT_MAX, 0.0f, previewValue).x;
        const float hitWidth = (std::min)(bar_x1 - bar_x0 - 2.0f, (std::max)(30.0f, valueTextWidth + 12.0f));
        const float hitLeft = bar_x0 + (bar_x1 - bar_x0 - hitWidth) * 0.5f;
        const bool valueHover = m.x >= hitLeft && m.x <= hitLeft + hitWidth &&
            m.y >= bar_y0 && m.y <= bar_y1;
        const bool valueClick = valueHover && !IsModalActive() && ImGui::IsMouseClicked(0);
        if (valueHover && !IsModalActive()) ImGui::SetMouseCursor(ImGuiMouseCursor_TextInput);
        if (valueHover) is_bar_hov = false;
        bool slider_modal = IsModalActive();
        if (slider_modal)
        {

            is_minus_hov = false;
            is_plus_hov = false;
            is_bar_hov = false;
        }
        if (is_minus_hov || is_plus_hov || is_bar_hov)
        {
            ImGui::SetMouseCursor(ImGuiMouseCursor_Hand);
        }
        if (is_minus_hov && ImGui::IsMouseDown(0))
        {
            if (ImGui::IsMouseClicked(0))
            {
                *val = (*val > max_val || *val < min_val) ? *val - step : Clamp(*val - step, min_val, max_val);
                s_repeat_timer_f = 0.0f;
            }
            else if (io.MouseDownDuration[0] > 0.35f)
            {
                s_repeat_timer_f += io.DeltaTime;
                if (s_repeat_timer_f >= 0.05f)
                {
                    *val = (*val > max_val || *val < min_val) ? *val - step : Clamp(*val - step, min_val, max_val);
                    s_repeat_timer_f = 0.0f;
                }
            }
        }
        else if (is_plus_hov && ImGui::IsMouseDown(0))
        {
            if (ImGui::IsMouseClicked(0))
            {
                *val = (*val > max_val || *val < min_val) ? *val + step : Clamp(*val + step, min_val, max_val);
                s_repeat_timer_f = 0.0f;
            }
            else if (io.MouseDownDuration[0] > 0.35f)
            {
                s_repeat_timer_f += io.DeltaTime;
                if (s_repeat_timer_f >= 0.05f)
                {
                    *val = (*val > max_val || *val < min_val) ? *val + step : Clamp(*val + step, min_val, max_val);
                    s_repeat_timer_f = 0.0f;
                }
            }
        }
        else if (!ImGui::IsMouseDown(0))
        {
            s_repeat_timer_f = 0.0f;
        }
        if (is_bar_hov && ImGui::IsMouseClicked(0))
        {
            s_active_sliderf_id = id;
        }
        bool bar_active = (s_active_sliderf_id != nullptr && (s_active_sliderf_id == id || strcmp(s_active_sliderf_id, id) == 0));
        const float trackSpan = (std::max)(0.001f, max_val - min_val);
        const float trackMin = (*val < min_val) ? min_val - std::ceil((min_val - *val) / trackSpan) * trackSpan : min_val;
        const float trackMax = (*val > max_val) ? max_val + std::ceil((*val - max_val) / trackSpan) * trackSpan : max_val;
        float inner_w = (bar_x1 - 2.0f) - (bar_x0 + 2.0f);
        if (bar_active)
        {
            if (ImGui::IsMouseDown(0))
            {
                if (!slider_modal)
                {
                    float frac = (inner_w > 0.0f) ? (m.x - (bar_x0 + 2.0f)) / inner_w : 0.0f;
                    frac = Clamp(frac, 0.0f, 1.0f);
                    *val = trackMin + frac * (trackMax - trackMin);
                }
            }
            else
            {
                s_active_sliderf_id = nullptr;
                bar_active = false;
            }
        }
        const ImU32 border_dark = IM_COL32(0, 0, 0, 255);
        const ImU32 border_light = BorderU32();
        char val_buf[32];
        snprintf(val_buf, sizeof(val_buf), format ? format : "%.1f", (double)*val);
        ImVec2 val_sz = f->CalcTextSizeA(fs, FLT_MAX, 0.0f, val_buf);
        if (has_label)
        {
            float text_y = floorf(pos.y - kLabelTextRise);
            ImU32 col_lbl = TextU32();
            DrawOutlinedText(dl, f, fs, ImVec2(x0, text_y), col_lbl, border_dark, label);
        }
        dl->AddRectFilled(ImVec2(btn_minus_x0, bar_y0), ImVec2(btn_minus_x1, bar_y1), CtrlBgU32(), 3.0f);
        dl->AddRect(ImVec2(btn_minus_x0, bar_y0), ImVec2(btn_minus_x1, bar_y1), border_light, 3.0f);
        ImVec2 minus_sz = f->CalcTextSizeA(fs, FLT_MAX, 0.0f, "-");
        float mx = floorf(btn_minus_x0 + (14.0f - minus_sz.x) * 0.5f);
        float my = floorf(bar_y0 + (14.0f - minus_sz.y) * 0.5f);
        DrawOutlinedText(dl, f, fs, ImVec2(mx, my), TextDimU32(), border_dark, "-");
        dl->AddRectFilled(ImVec2(btn_plus_x0, bar_y0), ImVec2(btn_plus_x1, bar_y1), CtrlBgU32(), 3.0f);
        dl->AddRect(ImVec2(btn_plus_x0, bar_y0), ImVec2(btn_plus_x1, bar_y1), border_light, 3.0f);
        ImVec2 plus_sz = f->CalcTextSizeA(fs, FLT_MAX, 0.0f, "+");
        float px = floorf(btn_plus_x0 + (14.0f - plus_sz.x) * 0.5f);
        float py = floorf(bar_y0 + (14.0f - plus_sz.y) * 0.5f);
        DrawOutlinedText(dl, f, fs, ImVec2(px, py), TextDimU32(), border_dark, "+");
        dl->AddRectFilled(ImVec2(bar_x0, bar_y0), ImVec2(bar_x1, bar_y1), CtrlBgU32(), 3.0f);
        dl->AddRect(ImVec2(bar_x0, bar_y0), ImVec2(bar_x1, bar_y1), border_light, 3.0f);
        float frac = (trackMax > trackMin) ? ((*val - trackMin) / (trackMax - trackMin)) : 0.0f;
        frac = Clamp(frac, 0.0f, 1.0f);
        static ImGuiStorage s_sliderf_storage;
        ImGuiID sid = ImGui::GetID(id);
        float current_anim = s_sliderf_storage.GetFloat(sid, -1.0f);
        if (current_anim < 0.0f)
        {
            current_anim = frac;
        }
        else
        {
            float dt = io.DeltaTime;
            if (dt > 0.05f) dt = 0.05f;
            float speed = 14.0f;
            current_anim += (frac - current_anim) * (1.0f - expf(-speed * dt));
            if (fabsf(frac - current_anim) < 0.0005f)
            {
                current_anim = frac;
            }
        }
        current_anim = Clamp(current_anim, 0.0f, 1.0f);
        s_sliderf_storage.SetFloat(sid, current_anim);
        float fill_w = floorf(inner_w * current_anim);
        if (fill_w > 0.0f)
        {
            float fill_x1 = bar_x0 + 2.0f + fill_w;
            if (fill_x1 > bar_x1 - 1.0f)
            {
                fill_x1 = bar_x1 - 1.0f;
            }
            ImU32 fillCol32 = fillCol ? ImGui::ColorConvertFloat4ToU32(*fillCol) : AccentU32();
            const float fillWidth = fill_x1 - (bar_x0 + 1.0f);
            if (fillWidth >= 0.75f)
                dl->AddRectFilled(ImVec2(bar_x0 + 1.0f, bar_y0 + 1.0f),
                    ImVec2(fill_x1, bar_y1 - 1.0f), fillCol32,
                    0.5f * ImMin(fillWidth, bar_y1 - bar_y0 - 2.0f));
        }
        float vx = floorf(bar_x0 + (bar_x1 - bar_x0 - val_sz.x) * 0.5f);
        float vy = floorf(bar_y0 + (14.0f - val_sz.y) * 0.5f);
        if (!ui::IsEditingSlider(id)) DrawOutlinedText(dl, f, fs, ImVec2(vx, vy), TextU32(), border_dark, val_buf);
        float total_h = has_label ? kLabeledCtrlH : 14.0f;
        bool is_total_hov = (m.x >= x0 && m.x <= x1 && m.y >= pos.y - kLabelTextRise && m.y <= pos.y + total_h);
        const bool editorChanged = ui::SliderValueEditor(id, ImVec2(hitLeft, bar_y0),
            valueClick, val, min_val, max_val, format, hitWidth);
        if (slider_modal) return editorChanged;
        if (val && *val != old_slider_val)
            UiSliderTick();
        return is_total_hov || bar_active || is_minus_hov || is_plus_hov;
    }
    inline bool DrawRangeSlider(const char* id, ImDrawList* dl, ImVec2 pos, float width, int* val_min, int* val_max, int min_val, int max_val, const char* label = nullptr, const char* format = "%d - %d", ImFont* font = nullptr, float font_size = 13.0f, const ImVec4* fillCol = nullptr)
    {
        static const char* s_active_rslider_id = nullptr;
        static int s_active_rslider_handle = 0;
        static float s_repeat_timer = 0.0f;
        if (!g_menuOpen && !g_settingsOpen && !g_themeOpen)
        {
            s_active_rslider_id = nullptr;
            s_active_rslider_handle = 0;
        }
        const int old_rslider_min = val_min ? *val_min : 0;
        const int old_rslider_max = val_max ? *val_max : 0;
        // Typed ranges can extend past the slider track; keep their ordering.
        if (*val_max < *val_min) *val_max = *val_min;
        ImGuiIO& io = ImGui::GetIO();
        ImVec2 m = io.MousePos;
        ImFont* f = font ? font : ImGui::GetFont();
        float fs = (font_size > 0.0f) ? font_size : 13.0f;
        float x0 = floorf(pos.x);
        float x1 = floorf(pos.x + width);
        bool has_label = (label && label[0] != '\0');
        float bar_y0 = has_label ? floorf(pos.y + kLabelBandH) : floorf(pos.y);
        float bar_y1 = bar_y0 + 14.0f;
        float btn_minus_x0 = x0;
        float btn_minus_x1 = x0 + 14.0f;
        float btn_plus_x0 = x1 - 14.0f;
        float btn_plus_x1 = x1;
        float bar_x0 = btn_minus_x1 + 4.0f;
        float bar_x1 = btn_plus_x0 - 4.0f;
        bool is_minus_hov = (m.x >= btn_minus_x0 && m.x <= btn_minus_x1 && m.y >= bar_y0 && m.y <= bar_y1);
        bool is_plus_hov = (m.x >= btn_plus_x0 && m.x <= btn_plus_x1 && m.y >= bar_y0 && m.y <= bar_y1);
        bool is_bar_hov = (m.x >= bar_x0 && m.x <= bar_x1 && m.y >= bar_y0 && m.y <= bar_y1);
        // Value-only hit target: click the printed number to type an exact value.
        char previewValue[64];
        snprintf(previewValue, sizeof(previewValue), format ? format : "%d - %d", *val_min, *val_max);
        const float valueTextWidth = f->CalcTextSizeA(fs, FLT_MAX, 0.0f, previewValue).x;
        const float hitWidth = (std::min)(bar_x1 - bar_x0 - 2.0f, (std::max)(30.0f, valueTextWidth + 12.0f));
        const float hitLeft = bar_x0 + (bar_x1 - bar_x0 - hitWidth) * 0.5f;
        const bool valueHover = m.x >= hitLeft && m.x <= hitLeft + hitWidth &&
            m.y >= bar_y0 && m.y <= bar_y1;
        const bool valueClick = valueHover && !IsModalActive() && ImGui::IsMouseClicked(0);
        if (valueHover && !IsModalActive()) ImGui::SetMouseCursor(ImGuiMouseCursor_TextInput);
        if (valueHover) is_bar_hov = false;
        bool slider_modal = IsModalActive();
        if (slider_modal)
        {

            is_minus_hov = false;
            is_plus_hov = false;
            is_bar_hov = false;
        }
        if (is_minus_hov || is_plus_hov || is_bar_hov)
        {
            ImGui::SetMouseCursor(ImGuiMouseCursor_Hand);
        }
        if (is_minus_hov && ImGui::IsMouseDown(0))
        {
            if (ImGui::IsMouseClicked(0))
            {
                if (*val_min > min_val) *val_min -= 1;
                s_repeat_timer = 0.0f;
            }
            else if (io.MouseDownDuration[0] > 0.35f)
            {
                s_repeat_timer += io.DeltaTime;
                if (s_repeat_timer >= 0.05f)
                {
                    if (*val_min > min_val) *val_min -= 1;
                    s_repeat_timer = 0.0f;
                }
            }
        }
        else if (is_minus_hov && ImGui::IsMouseClicked(1))
        {
            if (*val_min < *val_max) *val_min += 1;
        }
        else if (is_plus_hov && ImGui::IsMouseDown(0))
        {
            if (ImGui::IsMouseClicked(0))
            {
                if (*val_max < max_val) *val_max += 1;
                s_repeat_timer = 0.0f;
            }
            else if (io.MouseDownDuration[0] > 0.35f)
            {
                s_repeat_timer += io.DeltaTime;
                if (s_repeat_timer >= 0.05f)
                {
                    if (*val_max < max_val) *val_max += 1;
                    s_repeat_timer = 0.0f;
                }
            }
        }
        else if (is_plus_hov && ImGui::IsMouseClicked(1))
        {
            if (*val_max > *val_min) *val_max -= 1;
        }
        else if (!ImGui::IsMouseDown(0))
        {
            s_repeat_timer = 0.0f;
        }
        float inner_w = (bar_x1 - 2.0f) - (bar_x0 + 2.0f);
        const float range_lo = (std::min)((float)min_val, (float)*val_min);
        const float range_hi = (std::max)((float)max_val, (float)*val_max);
        const float range_span = (std::max)(1.0f, range_hi - range_lo);
        float frac_min = Clamp(((float)*val_min - range_lo) / range_span, 0.0f, 1.0f);
        float frac_max = Clamp(((float)*val_max - range_lo) / range_span, 0.0f, 1.0f);
        if (is_bar_hov && ImGui::IsMouseClicked(0))
        {
            s_active_rslider_id = id;
            float click_frac = Clamp((m.x - (bar_x0 + 2.0f)) / inner_w, 0.0f, 1.0f);
            float d_min = fabsf(click_frac - frac_min);
            float d_max = fabsf(click_frac - frac_max);
            if (d_min < d_max)
            {
                s_active_rslider_handle = 1;
                *val_min = (int)std::round(range_lo + click_frac * range_span);
                if (*val_min > *val_max) *val_min = *val_max;
                if (*val_min < (int)range_lo) *val_min = (int)range_lo;
            }
            else if (d_max < d_min)
            {
                s_active_rslider_handle = 2;
                *val_max = (int)std::round(range_lo + click_frac * range_span);
                if (*val_max < *val_min) *val_max = *val_min;
                if (*val_max > (int)range_hi) *val_max = (int)range_hi;
            }
            else
            {
                if (click_frac >= frac_max)
                {
                    s_active_rslider_handle = 2;
                    *val_max = (int)std::round(range_lo + click_frac * range_span);
                }
                else
                {
                    s_active_rslider_handle = 1;
                    *val_min = (int)std::round(range_lo + click_frac * range_span);
                }
            }
        }
        bool bar_active = (s_active_rslider_id != nullptr && (s_active_rslider_id == id || strcmp(s_active_rslider_id, id) == 0));
        if (bar_active)
        {
            if (ImGui::IsMouseDown(0))
            {
                if (!slider_modal)
                {
                    float drag_frac = Clamp((m.x - (bar_x0 + 2.0f)) / inner_w, 0.0f, 1.0f);
                    int new_val = (int)std::round(range_lo + drag_frac * range_span);
                    if (s_active_rslider_handle == 1)
                    {
                        if (new_val > *val_max) new_val = *val_max;
                        if (new_val < (int)range_lo) new_val = (int)range_lo;
                        *val_min = new_val;
                    }
                    else if (s_active_rslider_handle == 2)
                    {
                        if (new_val < *val_min) new_val = *val_min;
                        if (new_val > (int)range_hi) new_val = (int)range_hi;
                        *val_max = new_val;
                    }
                }
            }
            else
            {
                s_active_rslider_id = nullptr;
                s_active_rslider_handle = 0;
                bar_active = false;
            }
        }
        if (is_bar_hov && io.MouseWheel != 0.0f)
        {
            float mid_x = bar_x0 + 2.0f + inner_w * (frac_min + frac_max) * 0.5f;
            int wheel_delta = (io.MouseWheel > 0.0f) ? 1 : -1;
            if (m.x < mid_x)
            {
                *val_min = (int)Clamp((float)(*val_min + wheel_delta), range_lo, (float)*val_max);
            }
            else
            {
                *val_max = (int)Clamp((float)(*val_max + wheel_delta), (float)*val_min, range_hi);
            }
        }
        frac_min = Clamp((float)(*val_min - min_val) / range_span, 0.0f, 1.0f);
        frac_max = Clamp((float)(*val_max - min_val) / range_span, 0.0f, 1.0f);
        const ImU32 border_dark = IM_COL32(0, 0, 0, 255);
        const ImU32 border_light = BorderU32();
        char val_buf[32];
        snprintf(val_buf, sizeof(val_buf), format ? format : "%d - %d", *val_min, *val_max);
        ImVec2 val_sz = f->CalcTextSizeA(fs, FLT_MAX, 0.0f, val_buf);
        if (has_label)
        {
            float text_y = floorf(pos.y - kLabelTextRise);
            ImU32 col_lbl = TextU32();
            DrawOutlinedText(dl, f, fs, ImVec2(x0, text_y), col_lbl, border_dark, label);
        }
        dl->AddRectFilled(ImVec2(btn_minus_x0, bar_y0), ImVec2(btn_minus_x1, bar_y1), border_dark);
        dl->AddRectFilled(ImVec2(btn_minus_x0 + 1.0f, bar_y0 + 1.0f), ImVec2(btn_minus_x1 - 1.0f, bar_y1 - 1.0f), border_light);
        dl->AddRectFilled(ImVec2(btn_minus_x0 + 2.0f, bar_y0 + 2.0f), ImVec2(btn_minus_x1 - 2.0f, bar_y1 - 2.0f), CtrlBgU32());
        ImVec2 minus_sz = f->CalcTextSizeA(fs, FLT_MAX, 0.0f, "-");
        float mx = floorf(btn_minus_x0 + (14.0f - minus_sz.x) * 0.5f);
        float my = floorf(bar_y0 + (14.0f - minus_sz.y) * 0.5f);
        DrawOutlinedText(dl, f, fs, ImVec2(mx, my), TextDimU32(), border_dark, "-");
        dl->AddRectFilled(ImVec2(btn_plus_x0, bar_y0), ImVec2(btn_plus_x1, bar_y1), border_dark);
        dl->AddRectFilled(ImVec2(btn_plus_x0 + 1.0f, bar_y0 + 1.0f), ImVec2(btn_plus_x1 - 1.0f, bar_y1 - 1.0f), border_light);
        dl->AddRectFilled(ImVec2(btn_plus_x0 + 2.0f, bar_y0 + 2.0f), ImVec2(btn_plus_x1 - 2.0f, bar_y1 - 2.0f), CtrlBgU32());
        ImVec2 plus_sz = f->CalcTextSizeA(fs, FLT_MAX, 0.0f, "+");
        float px = floorf(btn_plus_x0 + (14.0f - plus_sz.x) * 0.5f);
        float py = floorf(bar_y0 + (14.0f - plus_sz.y) * 0.5f);
        DrawOutlinedText(dl, f, fs, ImVec2(px, py), TextDimU32(), border_dark, "+");
        dl->AddRectFilled(ImVec2(bar_x0, bar_y0), ImVec2(bar_x1, bar_y1), border_dark);
        dl->AddRectFilled(ImVec2(bar_x0 + 1.0f, bar_y0 + 1.0f), ImVec2(bar_x1 - 1.0f, bar_y1 - 1.0f), border_light);
        dl->AddRectFilled(ImVec2(bar_x0 + 2.0f, bar_y0 + 2.0f), ImVec2(bar_x1 - 2.0f, bar_y1 - 2.0f), CtrlBgU32());
        static ImGuiStorage s_rslider_storage;
        ImGuiID sid_min = ImGui::GetID(id);
        ImGuiID sid_max = sid_min + 1;
        float cur_anim_min = s_rslider_storage.GetFloat(sid_min, -1.0f);
        float cur_anim_max = s_rslider_storage.GetFloat(sid_max, -1.0f);
        if (cur_anim_min < 0.0f) cur_anim_min = frac_min;
        if (cur_anim_max < 0.0f) cur_anim_max = frac_max;
        float dt = io.DeltaTime;
        if (dt > 0.05f) dt = 0.05f;
        float speed = 14.0f;
        cur_anim_min += (frac_min - cur_anim_min) * (1.0f - expf(-speed * dt));
        cur_anim_max += (frac_max - cur_anim_max) * (1.0f - expf(-speed * dt));
        if (fabsf(frac_min - cur_anim_min) < 0.0005f) cur_anim_min = frac_min;
        if (fabsf(frac_max - cur_anim_max) < 0.0005f) cur_anim_max = frac_max;
        cur_anim_min = Clamp(cur_anim_min, 0.0f, 1.0f);
        cur_anim_max = Clamp(cur_anim_max, 0.0f, 1.0f);
        if (cur_anim_min > cur_anim_max) cur_anim_min = cur_anim_max;
        s_rslider_storage.SetFloat(sid_min, cur_anim_min);
        s_rslider_storage.SetFloat(sid_max, cur_anim_max);
        float fill_x0 = floorf(bar_x0 + 2.0f + inner_w * cur_anim_min);
        float fill_x1 = floorf(bar_x0 + 2.0f + inner_w * cur_anim_max);
        if (fill_x0 < bar_x0 + 2.0f) fill_x0 = bar_x0 + 2.0f;
        if (fill_x1 > bar_x1 - 1.0f) fill_x1 = bar_x1 - 1.0f;
        if (fill_x0 > fill_x1) fill_x0 = fill_x1;
        ImU32 fillLow = fillCol ? BrightenU32(*fillCol, 0.7f) : AccentDimU32();
        ImU32 fillDark = fillCol ? BrightenU32(*fillCol, 0.55f) : BrightenU32(g_accent1, 0.55f);
        if (fill_x1 > fill_x0)
        {
            dl->AddRectFilled(ImVec2(fill_x0, bar_y0 + 1.0f), ImVec2(fill_x1, bar_y1 - 1.0f), fillLow);
            dl->AddRectFilled(ImVec2(fill_x0, bar_y0 + 2.0f), ImVec2(fill_x1, bar_y1 - 2.0f), fillDark);
        }
        if (fill_x0 > bar_x0 + 2.0f)
        {
            dl->AddRectFilled(ImVec2(fill_x0 - 1.0f, bar_y0 + 1.0f), ImVec2(fill_x0, bar_y1 - 1.0f), border_dark);
        }
        if (fill_x1 < bar_x1 - 2.0f)
        {
            dl->AddRectFilled(ImVec2(fill_x1, bar_y0 + 1.0f), ImVec2(fill_x1 + 1.0f, bar_y1 - 1.0f), border_dark);
        }
        float vx = floorf(bar_x0 + (bar_x1 - bar_x0 - val_sz.x) * 0.5f);
        float vy = floorf(bar_y0 + (14.0f - val_sz.y) * 0.5f);
        if (!ui::IsEditingSlider(id)) DrawOutlinedText(dl, f, fs, ImVec2(vx, vy), TextU32(), border_dark, val_buf);
        float total_h = has_label ? kLabeledCtrlH : 14.0f;
        bool is_total_hov = (m.x >= x0 && m.x <= x1 && m.y >= pos.y - kLabelTextRise && m.y <= pos.y + total_h);
        const bool editorChanged = ui::SliderRangeValueEditor(id, ImVec2(hitLeft, bar_y0),
            valueClick, val_min, val_max, min_val, max_val, hitWidth);
        if (slider_modal) return editorChanged;
        if ((val_min && *val_min != old_rslider_min) || (val_max && *val_max != old_rslider_max))
            UiSliderTick();
        return is_total_hov || bar_active || is_minus_hov || is_plus_hov;
    }
    inline bool DrawMinMaxSlider(const char* id, ImDrawList* dl, ImVec2 pos, float width, int* val_min, int* val_max, int min_val, int max_val, const char* label = nullptr, const char* format = "%d - %d", ImFont* font = nullptr, float font_size = 13.0f, const ImVec4* fillCol = nullptr)
    {
        return DrawRangeSlider(id, dl, pos, width, val_min, val_max, min_val, max_val, label, format, font, font_size, fillCol);
    }
    inline bool DrawButton(ImDrawList* dl, ImVec2 pos, float width, float height, const char* text, ImFont* font = nullptr, float font_size = 13.0f, bool* out_hovered = nullptr)
    {
        ImGuiIO& io = ImGui::GetIO();
        ImVec2 m = io.MousePos;
        ImFont* f = font ? font : ImGui::GetFont();
        float fs = (font_size > 0.0f) ? font_size : 13.0f;
        float x0 = floorf(pos.x);
        float y0 = floorf(pos.y);
        float x1 = floorf(x0 + width);
        float y1 = floorf(y0 + height);
        bool is_hov = (m.x >= x0 && m.x <= x1 && m.y >= y0 && m.y <= y1);
        bool is_down = is_hov && ImGui::IsMouseDown(0);
        bool is_clicked = is_hov && ImGui::IsMouseClicked(0);
        if (IsModalActive())
        {
            is_hov = false;
            is_down = false;
            is_clicked = false;
        }
        if (is_hov)
        {
            ImGui::SetMouseCursor(ImGuiMouseCursor_Hand);
        }
        const ImU32 border_dark = IM_COL32(0, 0, 0, 255);
        const ImU32 border_light = BorderU32();
        ImU32 bg_col = CtrlBgU32();
        ImU32 light_col = border_light;
        DrawPixelBox(dl, ImVec2(x0, y0), ImVec2(x1, y1), bg_col, light_col, border_dark);
        ImVec2 text_sz = f->CalcTextSizeA(fs, FLT_MAX, 0.0f, text);
        float tx = floorf(x0 + (width - text_sz.x) * 0.5f);
        float ty = floorf(y0 + (height - text_sz.y) * 0.5f + (is_down ? 1.0f : 0.0f));
        DrawOutlinedText(dl, f, fs, ImVec2(tx, ty), TextDimU32(), border_dark, text);
        if (out_hovered) *out_hovered = is_hov;
        if (is_clicked) UiClick();
        return is_clicked;
    }
    inline bool DrawTextInput(const char* id, ImDrawList* dl, ImVec2 pos, float width, char* buf, int buf_size, const char* label = nullptr, const char* hint = nullptr, ImFont* font = nullptr, float font_size = 13.0f)
    {
        static const char* s_active_input_id = nullptr;
        static int s_cursor_pos = 0;
        static int s_sel_start = -1;
        static int s_sel_end = -1;
        if (!g_menuOpen)
        {
            s_active_input_id = nullptr;
            s_sel_start = -1;
            s_sel_end = -1;
        }
        ImGuiIO& io = ImGui::GetIO();
        ImVec2 m = io.MousePos;
        ImFont* f = font ? font : ImGui::GetFont();
        float fs = (font_size > 0.0f) ? font_size : 13.0f;
        float x0 = floorf(pos.x);
        float x1 = floorf(pos.x + width);
        bool has_label = (label && label[0] != '\0');
        float box_y0 = has_label ? floorf(pos.y + kLabelBandH) : floorf(pos.y);
        float box_h = 20.0f;
        float box_y1 = box_y0 + box_h;
        bool is_active = (s_active_input_id != nullptr && (s_active_input_id == id || strcmp(s_active_input_id, id) == 0));
        bool raw_box_hov = (m.x >= x0 && m.x <= x1 && m.y >= box_y0 && m.y <= box_y1);
        bool text_modal = IsModalActive();
        bool is_box_hov = raw_box_hov && !text_modal;
        if (is_box_hov && !is_active)
        {
            ImGui::SetMouseCursor(ImGuiMouseCursor_TextInput);
        }
        if (is_box_hov && is_active)
        {
            ImGui::SetMouseCursor(ImGuiMouseCursor_TextInput);
        }
        if (ImGui::IsMouseClicked(0))
        {
            if (raw_box_hov && !text_modal)
            {
                s_active_input_id = id;
                s_cursor_pos = (int)strlen(buf);
                s_sel_start = -1;
                s_sel_end = -1;
            }
            else if (is_active && !raw_box_hov)
            {
                s_active_input_id = nullptr;
                is_active = false;
                s_sel_start = -1;
                s_sel_end = -1;
            }
        }
        bool has_sel = (is_active && s_sel_start >= 0 && s_sel_end >= 0 && s_sel_start != s_sel_end);
        int sel_min = 0;
        int sel_max = 0;
        if (has_sel)
        {
            sel_min = s_sel_start < s_sel_end ? s_sel_start : s_sel_end;
            sel_max = s_sel_start > s_sel_end ? s_sel_start : s_sel_end;
        }
        if (is_active && text_modal)
        {
            io.InputQueueCharacters.resize(0);
        }
        if (is_active && !text_modal)
        {
            if (ImGui::IsKeyPressed(ImGuiKey_Escape))
            {
                s_active_input_id = nullptr;
                is_active = false;
                s_sel_start = -1;
                s_sel_end = -1;
            }
            else if (ImGui::IsKeyPressed(ImGuiKey_Enter))
            {
                s_active_input_id = nullptr;
                is_active = false;
                s_sel_start = -1;
                s_sel_end = -1;
            }
            else
            {
                int len = (int)strlen(buf);
                bool ctrl = io.KeyCtrl;
                bool shift = io.KeyShift;
                if (ctrl && ImGui::IsKeyPressed(ImGuiKey_A))
                {
                    s_sel_start = 0;
                    s_sel_end = len;
                    s_cursor_pos = len;
                }
                else if (ctrl && ImGui::IsKeyPressed(ImGuiKey_C))
                {
                    if (has_sel)
                    {
                        char clip[256];
                        int clip_len = sel_max - sel_min;
                        if (clip_len > (int)sizeof(clip) - 1)
                        {
                            clip_len = (int)sizeof(clip) - 1;
                        }
                        memcpy(clip, buf + sel_min, (size_t)clip_len);
                        clip[clip_len] = '\0';
                        ImGui::SetClipboardText(clip);
                    }
                }
                else if (ctrl && ImGui::IsKeyPressed(ImGuiKey_X))
                {
                    if (has_sel)
                    {
                        char clip[256];
                        int clip_len = sel_max - sel_min;
                        if (clip_len > (int)sizeof(clip) - 1)
                        {
                            clip_len = (int)sizeof(clip) - 1;
                        }
                        memcpy(clip, buf + sel_min, (size_t)clip_len);
                        clip[clip_len] = '\0';
                        ImGui::SetClipboardText(clip);
                        for (int j = sel_min; j <= len - (sel_max - sel_min); j++)
                        {
                            buf[j] = buf[j + (sel_max - sel_min)];
                        }
                        s_cursor_pos = sel_min;
                        s_sel_start = -1;
                        s_sel_end = -1;
                        has_sel = false;
                        len = (int)strlen(buf);
                    }
                }
                else if (ctrl && ImGui::IsKeyPressed(ImGuiKey_V))
                {
                    const char* clip = ImGui::GetClipboardText();
                    if (clip && clip[0] != '\0')
                    {
                        if (has_sel)
                        {
                            for (int j = sel_min; j <= len - (sel_max - sel_min); j++)
                            {
                                buf[j] = buf[j + (sel_max - sel_min)];
                            }
                            s_cursor_pos = sel_min;
                            s_sel_start = -1;
                            s_sel_end = -1;
                            has_sel = false;
                            len = (int)strlen(buf);
                        }
                        int clip_len = (int)strlen(clip);
                        int avail = buf_size - 1 - len;
                        if (clip_len > avail)
                        {
                            clip_len = avail;
                        }
                        if (clip_len > 0)
                        {
                            for (int j = len; j >= s_cursor_pos; j--)
                            {
                                buf[j + clip_len] = buf[j];
                            }
                            for (int j = 0; j < clip_len; j++)
                            {
                                unsigned char ch = (unsigned char)clip[j];
                                if (ch < 32 || ch >= 127)
                                {
                                    ch = '?';
                                }
                                buf[s_cursor_pos + j] = (char)ch;
                            }
                            s_cursor_pos += clip_len;
                            len = (int)strlen(buf);
                        }
                    }
                }
                else if (ImGui::IsKeyPressed(ImGuiKey_Backspace))
                {
                    if (has_sel)
                    {
                        for (int j = sel_min; j <= len - (sel_max - sel_min); j++)
                        {
                            buf[j] = buf[j + (sel_max - sel_min)];
                        }
                        s_cursor_pos = sel_min;
                        s_sel_start = -1;
                        s_sel_end = -1;
                        has_sel = false;
                    }
                    else if (s_cursor_pos > 0 && len > 0)
                    {
                        for (int j = s_cursor_pos - 1; j < len; j++)
                        {
                            buf[j] = buf[j + 1];
                        }
                        s_cursor_pos--;
                    }
                }
                else if (ImGui::IsKeyPressed(ImGuiKey_Delete))
                {
                    if (has_sel)
                    {
                        for (int j = sel_min; j <= len - (sel_max - sel_min); j++)
                        {
                            buf[j] = buf[j + (sel_max - sel_min)];
                        }
                        s_cursor_pos = sel_min;
                        s_sel_start = -1;
                        s_sel_end = -1;
                        has_sel = false;
                    }
                    else if (s_cursor_pos < len)
                    {
                        for (int j = s_cursor_pos; j < len; j++)
                        {
                            buf[j] = buf[j + 1];
                        }
                    }
                }
                else if (ImGui::IsKeyPressed(ImGuiKey_LeftArrow))
                {
                    if (has_sel && !shift)
                    {
                        s_cursor_pos = sel_min;
                        s_sel_start = -1;
                        s_sel_end = -1;
                    }
                    else
                    {
                        if (shift && s_sel_start < 0)
                        {
                            s_sel_start = s_cursor_pos;
                            s_sel_end = s_cursor_pos;
                        }
                        if (s_cursor_pos > 0)
                        {
                            s_cursor_pos--;
                        }
                        if (shift)
                        {
                            s_sel_end = s_cursor_pos;
                        }
                        else
                        {
                            s_sel_start = -1;
                            s_sel_end = -1;
                        }
                    }
                }
                else if (ImGui::IsKeyPressed(ImGuiKey_RightArrow))
                {
                    if (has_sel && !shift)
                    {
                        s_cursor_pos = sel_max;
                        s_sel_start = -1;
                        s_sel_end = -1;
                    }
                    else
                    {
                        if (shift && s_sel_start < 0)
                        {
                            s_sel_start = s_cursor_pos;
                            s_sel_end = s_cursor_pos;
                        }
                        if (s_cursor_pos < len)
                        {
                            s_cursor_pos++;
                        }
                        if (shift)
                        {
                            s_sel_end = s_cursor_pos;
                        }
                        else
                        {
                            s_sel_start = -1;
                            s_sel_end = -1;
                        }
                    }
                }
                else if (ImGui::IsKeyPressed(ImGuiKey_Home))
                {
                    if (shift && s_sel_start < 0)
                    {
                        s_sel_start = s_cursor_pos;
                        s_sel_end = s_cursor_pos;
                    }
                    s_cursor_pos = 0;
                    if (shift)
                    {
                        s_sel_end = s_cursor_pos;
                    }
                    else
                    {
                        s_sel_start = -1;
                        s_sel_end = -1;
                    }
                }
                else if (ImGui::IsKeyPressed(ImGuiKey_End))
                {
                    if (shift && s_sel_start < 0)
                    {
                        s_sel_start = s_cursor_pos;
                        s_sel_end = s_cursor_pos;
                    }
                    s_cursor_pos = len;
                    if (shift)
                    {
                        s_sel_end = s_cursor_pos;
                    }
                    else
                    {
                        s_sel_start = -1;
                        s_sel_end = -1;
                    }
                }
                if (io.InputQueueCharacters.Size > 0 && !ctrl)
                {
                    if (has_sel)
                    {
                        for (int j = sel_min; j <= len - (sel_max - sel_min); j++)
                        {
                            buf[j] = buf[j + (sel_max - sel_min)];
                        }
                        s_cursor_pos = sel_min;
                        s_sel_start = -1;
                        s_sel_end = -1;
                        has_sel = false;
                        len = (int)strlen(buf);
                    }
                    for (int n = 0; n < io.InputQueueCharacters.Size; n++)
                    {
                        unsigned int c = (unsigned int)io.InputQueueCharacters[n];
                        if (c >= 32 && c < 127 && len < buf_size - 1)
                        {
                            for (int j = len; j >= s_cursor_pos; j--)
                            {
                                buf[j + 1] = buf[j];
                            }
                            buf[s_cursor_pos] = (char)c;
                            s_cursor_pos++;
                            len++;
                        }
                    }
                    io.InputQueueCharacters.resize(0);
                }
                else if (ctrl)
                {
                    io.InputQueueCharacters.resize(0);
                }
                len = (int)strlen(buf);
                if (s_cursor_pos > len)
                {
                    s_cursor_pos = len;
                }
            }
        }
        has_sel = (is_active && s_sel_start >= 0 && s_sel_end >= 0 && s_sel_start != s_sel_end);
        if (has_sel)
        {
            sel_min = s_sel_start < s_sel_end ? s_sel_start : s_sel_end;
            sel_max = s_sel_start > s_sel_end ? s_sel_start : s_sel_end;
        }
        const ImU32 border_dark = IM_COL32(0, 0, 0, 255);
        const ImU32 border_light = BorderU32();
        if (has_label)
        {
            float text_y = floorf(pos.y - kLabelTextRise);
            ImU32 col_lbl = (is_active || is_box_hov) ? TextU32() : TextU32();
            DrawOutlinedText(dl, f, fs, ImVec2(x0, text_y), col_lbl, border_dark, label);
        }
        dl->AddRectFilled(ImVec2(x0, box_y0), ImVec2(x1, box_y1), border_dark);
        dl->AddRectFilled(ImVec2(x0 + 1.0f, box_y0 + 1.0f), ImVec2(x1 - 1.0f, box_y1 - 1.0f), is_active ? BorderHovU32() : border_light);
        dl->AddRectFilled(ImVec2(x0 + 2.0f, box_y0 + 2.0f), ImVec2(x1 - 2.0f, box_y1 - 2.0f), CtrlBgU32());
        float text_pad = 6.0f;
        float text_area_x0 = x0 + text_pad;
        float text_area_x1 = x1 - text_pad;
        float max_text_w = text_area_x1 - text_area_x0;
        int len = (int)strlen(buf);
        bool is_empty = (len == 0);
        if (is_empty && !is_active && hint && hint[0] != '\0')
        {
            ImVec2 hint_sz = f->CalcTextSizeA(fs, FLT_MAX, 0.0f, hint);
            float hy = floorf(box_y0 + (box_h - hint_sz.y) * 0.5f);
            DrawOutlinedText(dl, f, fs, ImVec2(text_area_x0, hy), TextDimU32(), border_dark, hint);
        }
        else
        {
            ImVec2 full_sz = f->CalcTextSizeA(fs, FLT_MAX, 0.0f, buf);
            float scroll_off = 0.0f;
            if (is_active)
            {
                char tmp[128];
                int cp = s_cursor_pos < (int)sizeof(tmp) - 1 ? s_cursor_pos : (int)sizeof(tmp) - 1;
                memcpy(tmp, buf, (size_t)cp);
                tmp[cp] = '\0';
                ImVec2 cursor_sz = f->CalcTextSizeA(fs, FLT_MAX, 0.0f, tmp);
                if (cursor_sz.x > max_text_w)
                {
                    scroll_off = cursor_sz.x - max_text_w + 2.0f;
                }
            }
            ImVec4 clip_rect(text_area_x0, box_y0 + 2.0f, text_area_x1, box_y1 - 2.0f);
            dl->PushClipRect(ImVec2(clip_rect.x, clip_rect.y), ImVec2(clip_rect.z, clip_rect.w), true);
            float draw_x = text_area_x0 - scroll_off;
            float draw_y = floorf(box_y0 + (box_h - full_sz.y) * 0.5f);
            if (has_sel)
            {
                char tmp_min[128];
                int cm = sel_min < (int)sizeof(tmp_min) - 1 ? sel_min : (int)sizeof(tmp_min) - 1;
                memcpy(tmp_min, buf, (size_t)cm);
                tmp_min[cm] = '\0';
                ImVec2 sm_sz = f->CalcTextSizeA(fs, FLT_MAX, 0.0f, tmp_min);
                char tmp_max[128];
                int cx = sel_max < (int)sizeof(tmp_max) - 1 ? sel_max : (int)sizeof(tmp_max) - 1;
                memcpy(tmp_max, buf, (size_t)cx);
                tmp_max[cx] = '\0';
                ImVec2 sx_sz = f->CalcTextSizeA(fs, FLT_MAX, 0.0f, tmp_max);
                float s_x0 = floorf(draw_x + sm_sz.x);
                float s_x1 = floorf(draw_x + sx_sz.x);
                dl->AddRectFilled(ImVec2(s_x0, box_y0 + 3.0f), ImVec2(s_x1, box_y1 - 3.0f), AccentAlphaU32(180));
            }
            ImU32 text_col = is_active ? TextU32() : TextU32();
            DrawOutlinedText(dl, f, fs, ImVec2(draw_x, draw_y), text_col, border_dark, buf);
            if (is_active)
            {
                char tmp[128];
                int cp = s_cursor_pos < (int)sizeof(tmp) - 1 ? s_cursor_pos : (int)sizeof(tmp) - 1;
                memcpy(tmp, buf, (size_t)cp);
                tmp[cp] = '\0';
                ImVec2 cursor_sz = f->CalcTextSizeA(fs, FLT_MAX, 0.0f, tmp);
                float cursor_x = floorf(draw_x + cursor_sz.x);
                bool blink = (fmodf((float)ImGui::GetTime() * 2.0f, 2.0f) < 1.2f);
                if (blink)
                {
                    dl->AddRectFilled(ImVec2(cursor_x, box_y0 + 4.0f), ImVec2(cursor_x + 1.0f, box_y1 - 4.0f), TextU32());
                }
            }
            dl->PopClipRect();
        }
        float total_h = has_label ? kLabeledBoxH : 20.0f;
        bool is_total_hov = (m.x >= x0 && m.x <= x1 && m.y >= pos.y - kLabelTextRise && m.y <= pos.y + total_h);
        if (text_modal) return false;
        return is_total_hov || is_active;
    }
    inline bool DrawDropdown(const char* id, ImDrawList* dl, ImVec2 pos, float width, int* selected_mask, const char* const items[], int items_count, const char* label = nullptr, ImFont* font = nullptr, float font_size = 13.0f)
    {
        ImGuiIO& io = ImGui::GetIO();
        ImVec2 m = io.MousePos;
        ImFont* f = font ? font : ImGui::GetFont();
        float fs = (font_size > 0.0f) ? font_size : 13.0f;
        float x0 = floorf(pos.x);
        float x1 = floorf(pos.x + width);
        bool has_label = (label && label[0] != '\0');
        float box_y0 = has_label ? floorf(pos.y + kLabelBandH) : floorf(pos.y);
        float box_h = 20.0f;
        float box_y1 = box_y0 + box_h;
        bool raw_dd_hov = (m.x >= x0 && m.x <= x1 && m.y >= box_y0 && m.y <= box_y1);
        char popup_id[64];
        snprintf(popup_id, sizeof(popup_id), "##pop_%s", id);
        bool popup_open = ImGui::IsPopupOpen(popup_id);
        bool dd_modal = ImGui::IsPopupOpen(nullptr, ImGuiPopupFlags_AnyPopup) && !popup_open && !g_inQuestionPopup;
        bool is_box_hov = raw_dd_hov && !dd_modal;
        if (is_box_hov)
        {
            ImGui::SetMouseCursor(ImGuiMouseCursor_Hand);
        }
        if (is_box_hov && ImGui::IsMouseClicked(0) && !popup_open)
        {
            ImGui::OpenPopup(popup_id);
            UiClick();
        }
        const ImU32 border_dark = IM_COL32(0, 0, 0, 255);
        if (has_label)
        {
            float text_y = floorf(pos.y - kLabelTextRise);
            ImU32 col_lbl = popup_open ? TextU32() : TextDimU32();
            DrawOutlinedText(dl, f, fs, ImVec2(x0, text_y), col_lbl, border_dark, label);
        }
        DrawPixelBox(dl, ImVec2(x0, box_y0), ImVec2(x1, box_y1),
            popup_open ? CtrlHovU32() : CtrlBgU32(), BorderU32(), border_dark);
        char display_buf[128] = "";
        int count = 0;
        int first_idx = -1;
        int second_idx = -1;
        int third_idx = -1;
        for (int i = 0; i < items_count; i++)
        {
            if (*selected_mask & (1 << i))
            {
                count++;
                if (count == 1)
                {
                    first_idx = i;
                }
                else if (count == 2)
                {
                    second_idx = i;
                }
                else if (count == 3)
                {
                    third_idx = i;
                }
            }
        }
        if (count == 0)
        {
            snprintf(display_buf, sizeof(display_buf), "-");
        }
        else if (count == 1)
        {
            snprintf(display_buf, sizeof(display_buf), "%s", items[first_idx]);
        }
        else if (count == 2)
        {
            snprintf(display_buf, sizeof(display_buf), "%s, %s", items[first_idx], items[second_idx]);
        }
        else if (count == 3)
        {
            snprintf(display_buf, sizeof(display_buf), "%s, %s, %s", items[first_idx], items[second_idx], items[third_idx]);
        }
        else
        {
            snprintf(display_buf, sizeof(display_buf), "%s, %s, %s, ...", items[first_idx], items[second_idx], items[third_idx]);
        }
        ImVec2 text_sz = f->CalcTextSizeA(fs, FLT_MAX, 0.0f, display_buf);
        float tx = x0 + 8.0f;
        float ty = floorf(box_y0 + (box_h - text_sz.y) * 0.5f);
        dl->PushClipRect(ImVec2(tx, box_y0 + 2.0f), ImVec2(x1 - 18.0f, box_y1 - 2.0f), true);
        DrawOutlinedText(dl, f, fs, ImVec2(tx, ty), popup_open ? TextU32() : TextDimU32(), border_dark, display_buf);
        dl->PopClipRect();
        float ax = floorf(x1 - 10.0f);
        float ay = floorf(box_y0 + (box_h - 3.0f) * 0.5f);
        ImU32 arrow_col = popup_open ? TextU32() : TextDimU32();
        dl->AddTriangleFilled(ImVec2(ax - 5.0f, ay - 2.0f), ImVec2(ax + 5.0f, ay - 2.0f), ImVec2(ax, ay + 4.0f), arrow_col);
        float item_h = 18.0f;
        float pad_y = 2.0f;
        float popup_h = pad_y * 2.0f + (float)items_count * item_h;
        float popup_w = width;
        ImVec2 popup_pos(x0, floorf(box_y1 + 2.0f));
        ImGui::SetNextWindowPos(popup_pos, ImGuiCond_Appearing);
        ImGui::SetNextWindowSize(ImVec2(popup_w, popup_h), ImGuiCond_Always);
        ImGui::PushStyleColor(ImGuiCol_PopupBg, g_colCtrl);
        ImGui::PushStyleColor(ImGuiCol_Border, ImVec4(0.0f, 0.0f, 0.0f, 0.0f));
        ImGui::PushStyleVar(ImGuiStyleVar_WindowBorderSize, 0.0f);
        ImGui::PushStyleVar(ImGuiStyleVar_WindowRounding, 0.0f);
        ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(0.0f, 0.0f));
        if (ImGui::BeginPopup(popup_id, ImGuiWindowFlags_NoMove))
        {
            ImDrawList* pdl = ImGui::GetWindowDrawList();
            ImVec2 w_min = ImGui::GetWindowPos();
            w_min.x = floorf(w_min.x);
            w_min.y = floorf(w_min.y);
            ImVec2 w_max = ImVec2(w_min.x + popup_w, w_min.y + popup_h);
            DrawPixelBox(pdl, w_min, w_max, CtrlBgU32(), BorderU32(), border_dark);
            ImGui::Dummy(ImVec2(popup_w, popup_h));
            for (int i = 0; i < items_count; i++)
            {
                float it_y0 = floorf(w_min.y + pad_y + (float)i * item_h);
                float it_y1 = it_y0 + item_h;
                float it_x0 = w_min.x + 2.0f;
                float it_x1 = w_max.x - 2.0f;
                bool is_selected = ((*selected_mask & (1 << i)) != 0);
                bool it_hov = (m.x >= it_x0 && m.x <= it_x1 && m.y >= it_y0 && m.y <= it_y1);
                if (it_hov)
                {
                    ImGui::SetMouseCursor(ImGuiMouseCursor_Hand);
                    pdl->AddRectFilled(ImVec2(it_x0, it_y0), ImVec2(it_x1, it_y1), is_selected ? CtrlHovU32() : CtrlBgU32());
                    if (ImGui::IsMouseClicked(0))
                    {
                        *selected_mask ^= (1 << i);
                        UiClick();
                    }
                }
                else if (is_selected)
                {
                    pdl->AddRectFilled(ImVec2(it_x0, it_y0), ImVec2(it_x1, it_y1), CtrlHovU32());
                }
                ImU32 it_text_col = (is_selected || it_hov) ? TextU32() : TextDimU32();
                ImVec2 it_sz = f->CalcTextSizeA(fs, FLT_MAX, 0.0f, items[i]);
                float it_tx = it_x0 + 8.0f;
                float it_ty = floorf(it_y0 + (item_h - it_sz.y) * 0.5f);
                DrawOutlinedText(pdl, f, fs, ImVec2(it_tx, it_ty), it_text_col, border_dark, items[i]);
            }
            ImGui::EndPopup();
        }
        ImGui::PopStyleVar(3);
        ImGui::PopStyleColor(2);
        popup_open = ImGui::IsPopupOpen(popup_id);
        float total_h = has_label ? kLabeledBoxH : 20.0f;
        bool is_total_hov = (m.x >= x0 && m.x <= x1 && m.y >= pos.y - kLabelTextRise && m.y <= pos.y + total_h);
        return popup_open || (!dd_modal && is_total_hov);
    }
    inline bool DrawDropdownSingle(const char* id, ImDrawList* dl, ImVec2 pos, float width, int* selected_idx, const char* const items[], int items_count, const char* label = nullptr, ImFont* font = nullptr, float font_size = 13.0f)
    {
        int mask = (*selected_idx >= 0 && *selected_idx < items_count) ? (1 << *selected_idx) : 0;
        int before = mask;
        bool hov = DrawDropdown(id, dl, pos, width, &mask, items, items_count, label, font, font_size);
        if (mask != before)
        {
            int added = mask & ~before;
            int sel = -1;
            if (added != 0) { for (int i = 0; i < items_count; i++) if (added & (1 << i)) { sel = i; break; } }
            else { for (int i = 0; i < items_count; i++) if (mask & (1 << i)) { sel = i; break; } }
            if (sel < 0) sel = 0;
            *selected_idx = sel;
        }
        if (*selected_idx < 0 || *selected_idx >= items_count) *selected_idx = 0;
        return hov;
    }
    enum QuestionItemType
    {
        QITEM_CHECKBOX = 0,
        QITEM_SLIDER,
        QITEM_SLIDERF,
        QITEM_DROPDOWN,
        QITEM_DROPDOWNSINGLE,
        QITEM_COLORPICKER,
        QITEM_COLORPICKER_PAIR,
        QITEM_KEYBIND,
        QITEM_TEXTINPUT,
        QITEM_LABEL,
        QITEM_SUBMENU
    };
    struct QuestionItem
    {
        QuestionItemType type;
        const char* id;
        const char* label;
        bool* cond;
        bool* bool_val;
        int* int_val;
        int min_val;
        int max_val;
        const char* format;
        float* float_val;
        float float_min;
        float float_max;
        int* dd_mask;
        const char* const* dd_items;
        int dd_count;
        int* dd_sel;
        ImVec4* col_val;
        bool* outline_opt;
        ImVec4* outline_col;
        const char* id2;
        ImVec4* col_val2;
        bool* cond2;
        int* key_val;
        int* mode_val;
        char* text_buf;
        int text_size;
        const char* hint;
        const QuestionItem* sub_items;
        int sub_count;
        bool* open_val;
    };
    inline QuestionItem MakeQCheckbox(const char* label, bool* val, bool* cond = nullptr)
    {
        QuestionItem it{};
        it.type = QITEM_CHECKBOX;
        it.label = label;
        it.bool_val = val;
        it.cond = cond;
        return it;
    }
    inline QuestionItem MakeQCheckboxColor(const char* id, const char* label, bool* val, ImVec4* col, bool* outline_opt = nullptr, ImVec4* outline_col = nullptr, bool* cond = nullptr)
    {
        QuestionItem it{};
        it.type = QITEM_CHECKBOX;
        it.id = id;
        it.label = label;
        it.bool_val = val;
        it.col_val = col;
        it.outline_opt = outline_opt;
        it.outline_col = outline_col;
        it.cond = cond;
        return it;
    }
    inline QuestionItem MakeQCheckboxColor(const char* label, bool* val, ImVec4* col, bool* outline_opt = nullptr, ImVec4* outline_col = nullptr, bool* cond = nullptr)
    {
        return MakeQCheckboxColor(nullptr, label, val, col, outline_opt, outline_col, cond);
    }
    inline QuestionItem MakeQCheckboxColorPair(const char* id, const char* label, bool* val, ImVec4* col, const char* id2, ImVec4* col2, bool* cond = nullptr)
    {
        QuestionItem it{};
        it.type = QITEM_CHECKBOX;
        it.id = id;
        it.label = label;
        it.bool_val = val;
        it.col_val = col;
        it.id2 = id2;
        it.col_val2 = col2;
        it.cond = cond;
        return it;
    }
    inline QuestionItem MakeQCheckboxColorPair(const char* label, bool* val, ImVec4* col, ImVec4* col2, bool* cond = nullptr)
    {
        return MakeQCheckboxColorPair(nullptr, label, val, col, nullptr, col2, cond);
    }
    inline QuestionItem MakeQCheckboxKeybind(const char* id, const char* label, bool* val, int* key, int* mode, bool* cond = nullptr)
    {
        QuestionItem it{};
        it.type = QITEM_CHECKBOX;
        it.id = id;
        it.label = label;
        it.bool_val = val;
        it.key_val = key;
        it.mode_val = mode;
        it.cond = cond;
        return it;
    }
    inline QuestionItem MakeQSubmenu(const char* id, const char* label, const QuestionItem* sub_items, int sub_count, bool* open_val, bool* cond = nullptr)
    {
        QuestionItem it{};
        it.type = QITEM_SUBMENU;
        it.id = id;
        it.label = label;
        it.sub_items = sub_items;
        it.sub_count = sub_count;
        it.open_val = open_val;
        it.cond = cond;
        return it;
    }
    inline float QSubmenuContentHeight(const QuestionItem* items, int count)
    {
        float h = 0.0f;
        if (!items || count <= 0)
            return h;
        for (int i = 0; i < count; ++i)
        {
            if (items[i].cond && !*items[i].cond)
                continue;
            if (items[i].type == QITEM_CHECKBOX || items[i].type == QITEM_COLORPICKER ||
                items[i].type == QITEM_COLORPICKER_PAIR || items[i].type == QITEM_KEYBIND ||
                items[i].type == QITEM_LABEL)
                h += 20.0f;
            else if (items[i].type == QITEM_TEXTINPUT)
                h += (items[i].label && items[i].label[0] != '\0') ? 37.0f : 24.0f;
            else if (items[i].type == QITEM_SLIDER || items[i].type == QITEM_SLIDERF)
                h += (items[i].label && items[i].label[0] != '\0') ? (kLabeledCtrlH + 4.0f) : 17.0f;
            else if (items[i].type == QITEM_DROPDOWN || items[i].type == QITEM_DROPDOWNSINGLE)
                h += (items[i].label && items[i].label[0] != '\0') ? (kLabeledBoxH + 4.0f) : 24.0f;
            else
                h += 20.0f;
        }
        return h;
    }
    inline QuestionItem MakeQSlider(const char* id, const char* label, int* val, int min_v, int max_v, const char* fmt = "%d", bool* cond = nullptr)
    {
        QuestionItem it{};
        it.type = QITEM_SLIDER;
        it.id = id;
        it.label = label;
        it.int_val = val;
        it.min_val = min_v;
        it.max_val = max_v;
        it.format = fmt;
        it.cond = cond;
        return it;
    }
    inline QuestionItem MakeQSliderFloat(const char* id, const char* label, float* val, float min_v, float max_v, const char* fmt = "%.1f", bool* cond = nullptr)
    {
        QuestionItem it{};
        it.type = QITEM_SLIDERF;
        it.id = id;
        it.label = label;
        it.float_val = val;
        it.float_min = min_v;
        it.float_max = max_v;
        it.format = fmt;
        it.cond = cond;
        return it;
    }
    inline QuestionItem MakeQDropdown(const char* id, const char* label, int* mask, const char* const items[], int count, bool* cond = nullptr)
    {
        QuestionItem it{};
        it.type = QITEM_DROPDOWN;
        it.id = id;
        it.label = label;
        it.dd_mask = mask;
        it.dd_items = items;
        it.dd_count = count;
        it.cond = cond;
        return it;
    }
    inline QuestionItem MakeQDropdownSingle(const char* id, const char* label, int* sel, const char* const items[], int count, bool* cond = nullptr)
    {
        QuestionItem it{};
        it.type = QITEM_DROPDOWNSINGLE;
        it.id = id;
        it.label = label;
        it.dd_sel = sel;
        it.dd_items = items;
        it.dd_count = count;
        it.cond = cond;
        return it;
    }
    inline QuestionItem MakeQColorPicker(const char* id, const char* label, ImVec4* col, bool* outline_opt, ImVec4* outline_col, bool* cond = nullptr)
    {
        QuestionItem it{};
        it.type = QITEM_COLORPICKER;
        it.id = id;
        it.label = label;
        it.col_val = col;
        it.outline_opt = outline_opt;
        it.outline_col = outline_col;
        it.cond = cond;
        return it;
    }
    inline QuestionItem MakeQColorPicker(const char* id, const char* label, ImVec4* col, bool* cond = nullptr)
    {
        QuestionItem it{};
        it.type = QITEM_COLORPICKER;
        it.id = id;
        it.label = label;
        it.col_val = col;
        it.outline_opt = nullptr;
        it.outline_col = nullptr;
        it.cond = cond;
        return it;
    }
    inline QuestionItem MakeQColorPickerPair(const char* id, const char* label, ImVec4* col, bool* cond, const char* id2, ImVec4* col2, bool* cond2 = nullptr)
    {
        QuestionItem it{};
        it.type = QITEM_COLORPICKER_PAIR;
        it.id = id;
        it.label = label;
        it.col_val = col;
        it.cond = cond;
        it.id2 = id2;
        it.col_val2 = col2;
        it.cond2 = cond2;
        return it;
    }
    inline QuestionItem MakeQColorPickerPair(const char* label, ImVec4* col, const char* label2, ImVec4* col2, bool* cond = nullptr)
    {
        QuestionItem it{};
        it.type = QITEM_COLORPICKER_PAIR;
        it.id = nullptr;
        it.label = label;
        it.col_val = col;
        it.cond = cond;
        it.id2 = nullptr;
        it.col_val2 = col2;
        it.cond2 = cond;
        return it;
    }
    inline QuestionItem MakeQKeybind(const char* id, const char* label, int* key, int* mode, bool* cond = nullptr)
    {
        QuestionItem it{};
        it.type = QITEM_KEYBIND;
        it.id = id;
        it.label = label;
        it.key_val = key;
        it.mode_val = mode;
        it.cond = cond;
        return it;
    }
    inline QuestionItem MakeQTextInput(const char* id, const char* label, char* buf, int buf_size, const char* hint = nullptr, bool* cond = nullptr)
    {
        QuestionItem it{};
        it.type = QITEM_TEXTINPUT;
        it.id = id;
        it.label = label;
        it.text_buf = buf;
        it.text_size = buf_size;
        it.hint = hint;
        it.cond = cond;
        return it;
    }
    inline QuestionItem MakeQLabel(const char* text)
    {
        QuestionItem it{};
        it.type = QITEM_LABEL;
        it.label = text;
        return it;
    }
    struct QuestionOption
    {
        bool* val = nullptr;
        const char* label = nullptr;
        ImVec4* col = nullptr;
        bool* outline_opt = nullptr;
        ImVec4* outline_col = nullptr;
        const char* id = nullptr;
        ImVec4* col2 = nullptr;
        const char* id2 = nullptr;
        bool* cond = nullptr;
        QuestionOption() = default;
        QuestionOption(bool* v, const char* lbl, ImVec4* c = nullptr, bool* out_opt = nullptr, ImVec4* out_col = nullptr, const char* i = nullptr, bool* cn = nullptr)
            : val(v), label(lbl), col(c), outline_opt(out_opt), outline_col(out_col), id(i), col2(nullptr), id2(nullptr), cond(cn) {
        }
        QuestionOption(bool* v, const char* lbl, ImVec4* c1, ImVec4* c2, const char* i1 = nullptr, const char* i2 = nullptr, bool* cn = nullptr)
            : val(v), label(lbl), col(c1), outline_opt(nullptr), outline_col(nullptr), id(i1), col2(c2), id2(i2), cond(cn) {
        }
    };
    inline const char* kBannableWarnText = "This feature might be bannable for your current game or kick you.";
    inline bool DrawWarnIndicator(const char* id, ImDrawList* dl, ImVec2 right_edge, const char* warn_text, ImFont* font = nullptr, float font_size = 13.0f)
    {
        (void)id;
        ImGuiIO& io = ImGui::GetIO();
        ImVec2 m = io.MousePos;
        ImFont* f = font ? font : ImGui::GetFont();
        float fs = (font_size > 0.0f) ? font_size : 13.0f;
        const char* btn_text = "[ ! ]";
        ImVec2 text_sz = f->CalcTextSizeA(fs, FLT_MAX, 0.0f, btn_text);
        float right_x = floorf(right_edge.x);
        float text_x = floorf(right_x - text_sz.x);
        float y0 = floorf(right_edge.y);
        float text_y = floorf(y0 + (14.0f - text_sz.y) * 0.5f);
        float hit_x0 = text_x - 3.0f;
        float hit_x1 = right_x + 3.0f;
        float hit_y0 = y0 - 2.0f;
        float hit_y1 = y0 + 16.0f;
        bool is_hov = (m.x >= hit_x0 && m.x <= hit_x1 && m.y >= hit_y0 && m.y <= hit_y1);
        const ImU32 border_dark = IM_COL32(0, 0, 0, 255);
        ImU32 text_col = is_hov ? IM_COL32(255, 200, 60, 255) : IM_COL32(190, 140, 30, 255);
        DrawOutlinedText(dl, f, fs, ImVec2(text_x, text_y), text_col, border_dark, btn_text);
        if (is_hov)
        {
            ImGui::SetMouseCursor(ImGuiMouseCursor_Hand);
            ImGui::PushStyleColor(ImGuiCol_PopupBg, g_colCtrl);
            ImGui::PushStyleColor(ImGuiCol_Border, ImVec4(0.0f, 0.0f, 0.0f, 0.0f));
            ImGui::PushStyleVar(ImGuiStyleVar_WindowBorderSize, 0.0f);
            ImGui::PushStyleVar(ImGuiStyleVar_WindowRounding, 0.0f);
            ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(0.0f, 0.0f));
            if (ImGui::BeginTooltip())
            {
                ImDrawList* tdl = ImGui::GetWindowDrawList();
                ImVec2 tp = ImGui::GetCursorScreenPos();
                const ImU32 tdark = IM_COL32(0, 0, 0, 255);
                const ImU32 tlight = BorderU32();
                const char* title = "Warning";
                const char* msg = warn_text ? warn_text : kBannableWarnText;
                ImVec2 tsz = f->CalcTextSizeA(fs, FLT_MAX, 0.0f, title);
                ImVec2 msz = f->CalcTextSizeA(fs, FLT_MAX, 0.0f, msg);
                float box_w = (std::max)(tsz.x, msz.x) + 24.0f;
                float box_h = tsz.y + 2.0f + msz.y + 12.0f;
                ImVec2 b0 = ImVec2(floorf(tp.x), floorf(tp.y));
                ImVec2 b1 = ImVec2(floorf(tp.x + box_w), floorf(tp.y + box_h));
                DrawPixelBox(tdl, b0, b1, GroupU32(), tlight, tdark);
                DrawOutlinedText(tdl, f, fs, ImVec2(b0.x + 12.0f, b0.y + 6.0f), IM_COL32(255, 200, 60, 255), tdark, title);
                DrawOutlinedText(tdl, f, fs, ImVec2(b0.x + 12.0f, b0.y + 6.0f + tsz.y + 2.0f), TextU32(), tdark, msg);
                ImGui::Dummy(ImVec2(box_w, box_h));
                ImGui::EndTooltip();
            }
            ImGui::PopStyleVar(3);
            ImGui::PopStyleColor(2);
        }
        return is_hov;
    }
    inline bool DrawQuestionButton(const char* id, ImDrawList* dl, ImVec2 right_edge, const QuestionItem* items, int item_count, ImFont* font = nullptr, float font_size = 13.0f, int depth = 0)
    {
        ImGuiIO& io = ImGui::GetIO();
        ImVec2 m = io.MousePos;
        ImFont* f = font ? font : ImGui::GetFont();
        float fs = (font_size > 0.0f) ? font_size : 13.0f;
        char popup_id[64];
        snprintf(popup_id, sizeof(popup_id), "##qb_pop_%s", id);
        const char* btn_text = "[ ? ]";
        ImVec2 text_sz = f->CalcTextSizeA(fs, FLT_MAX, 0.0f, btn_text);
        float right_x = floorf(right_edge.x);
        float text_x = floorf(right_x - text_sz.x);
        float y0 = floorf(right_edge.y);
        float text_y = floorf(y0 + (14.0f - text_sz.y) * 0.5f);
        float hit_x0 = text_x - 3.0f;
        float hit_x1 = right_x + 3.0f;
        float hit_y0 = y0 - 2.0f;
        float hit_y1 = y0 + 16.0f;
        bool is_hov = (m.x >= hit_x0 && m.x <= hit_x1 && m.y >= hit_y0 && m.y <= hit_y1);
        bool own_popup = ImGui::IsPopupOpen(popup_id);
        bool sub_any = false;
        if ((ImGui::IsPopupOpen(nullptr, ImGuiPopupFlags_AnyPopup) && !own_popup && depth == 0) || g_activeBindId != nullptr)
            is_hov = false;
        if (is_hov)
        {
            ImGui::SetMouseCursor(ImGuiMouseCursor_Hand);
            if (ImGui::IsMouseClicked(0))
            {
                if (!own_popup)
                {
                    ImGui::OpenPopup(popup_id);
                    UiClick();
                }
            }
        }
        const ImU32 border_dark = IM_COL32(0, 0, 0, 255);
        const ImU32 border_light = BorderU32();
        ImU32 text_col = own_popup ? AccentU32() : (is_hov ? TextU32() : TextDimU32());
        DrawOutlinedText(dl, f, fs, ImVec2(text_x, text_y), text_col, border_dark, btn_text);
        float pad_x = 12.0f;
        float pad_y = 6.0f;
        bool has_slider_or_dd = false;
        bool has_picker_or_kb = false;
        bool has_picker_pair = false;
        float max_label_w = 0.0f;
        float pop_h = pad_y * 2.0f;
        for (int i = 0; i < item_count; i++)
        {
            if (items[i].type == QITEM_SLIDER || items[i].type == QITEM_SLIDERF || items[i].type == QITEM_DROPDOWN || items[i].type == QITEM_DROPDOWNSINGLE || items[i].type == QITEM_TEXTINPUT)
            {
                has_slider_or_dd = true;
            }
            else if (items[i].type == QITEM_COLORPICKER || items[i].type == QITEM_COLORPICKER_PAIR || items[i].type == QITEM_KEYBIND)
            {
                has_picker_or_kb = true;
                if (items[i].type == QITEM_COLORPICKER_PAIR || (items[i].outline_opt && items[i].outline_col))
                    has_picker_pair = true;
            }
            else if (items[i].type == QITEM_CHECKBOX && (items[i].col_val || items[i].key_val))
            {
                has_picker_or_kb = true;
                if (items[i].col_val2 || (items[i].outline_opt && items[i].outline_col))
                    has_picker_pair = true;
            }
            else if (items[i].type == QITEM_SUBMENU)
            {
                has_picker_or_kb = true;
                if (items[i].col_val)
                    has_picker_pair = true;
            }
            ImVec2 opt_ts = f->CalcTextSizeA(fs, FLT_MAX, 0.0f, items[i].label ? items[i].label : "");
            if (opt_ts.x > max_label_w) max_label_w = opt_ts.x;
            if (items[i].type == QITEM_SUBMENU && items[i].sub_items && items[i].sub_count > 0)
            {
                for (int k = 0; k < items[i].sub_count; ++k)
                {
                    const char* sl = items[i].sub_items[k].label;
                    if (!sl || !sl[0])
                        continue;
                    ImVec2 sts = f->CalcTextSizeA(fs, FLT_MAX, 0.0f, sl);
                    float need = sts.x + 10.0f;
                    if (need > max_label_w) max_label_w = need;
                }
            }
            bool pair_visible = items[i].type != QITEM_COLORPICKER_PAIR ||
                ((!items[i].cond || *items[i].cond) || (!items[i].cond2 || *items[i].cond2));
            if ((items[i].cond && !*items[i].cond && items[i].type != QITEM_COLORPICKER_PAIR) || !pair_visible)
            {
                continue;
            }
            if (items[i].type == QITEM_CHECKBOX)
            {
                pop_h += 20.0f;
            }
            else if (items[i].type == QITEM_SUBMENU)
            {
                pop_h += 20.0f;
                if ((!items[i].cond || *items[i].cond) && items[i].open_val && *items[i].open_val)
                    pop_h += QSubmenuContentHeight(items[i].sub_items, items[i].sub_count);
            }
            else if (items[i].type == QITEM_SLIDER || items[i].type == QITEM_SLIDERF)
            {
                pop_h += (items[i].label && items[i].label[0] != '\0') ? (kLabeledCtrlH + 4.0f) : 17.0f;
            }
            else if (items[i].type == QITEM_DROPDOWN || items[i].type == QITEM_DROPDOWNSINGLE)
            {
                pop_h += (items[i].label && items[i].label[0] != '\0') ? (kLabeledBoxH + 4.0f) : 24.0f;
            }
            else if (items[i].type == QITEM_COLORPICKER || items[i].type == QITEM_COLORPICKER_PAIR)
            {
                pop_h += 20.0f;
            }
            else if (items[i].type == QITEM_KEYBIND || items[i].type == QITEM_LABEL)
            {
                pop_h += 20.0f;
            }
            else if (items[i].type == QITEM_TEXTINPUT)
            {
                pop_h += (items[i].label && items[i].label[0] != '\0') ? 37.0f : 24.0f;
            }
        }
        float pop_w = 100.0f;
        if (has_slider_or_dd)
        {
            pop_w = (std::max)(230.0f, pad_x * 2.0f + max_label_w + 30.0f);
        }
        else if (has_picker_or_kb)
        {
            float right_reserve = has_picker_pair ? 48.0f : 28.0f;
            float needed_w = pad_x * 2.0f + 14.0f + kCheckboxLabelGap + max_label_w + right_reserve;
            pop_w = (std::max)(170.0f, needed_w);
        }
        else
        {
            pop_w = floorf(pad_x + 14.0f + kCheckboxLabelGap + max_label_w + 14.0f);
            if (pop_w < 100.0f) pop_w = 100.0f;
        }
        ImVec2 pop_pos(floorf(right_x - pop_w), floorf(y0 + 18.0f));
        ImGui::SetNextWindowPos(pop_pos, ImGuiCond_Always);
        ImGui::SetNextWindowSize(ImVec2(pop_w, pop_h), ImGuiCond_Always);
        ImGui::PushStyleColor(ImGuiCol_PopupBg, g_colCtrl);
        ImGui::PushStyleColor(ImGuiCol_Border, ImVec4(0.0f, 0.0f, 0.0f, 0.0f));
        ImGui::PushStyleVar(ImGuiStyleVar_WindowBorderSize, 0.0f);
        ImGui::PushStyleVar(ImGuiStyleVar_WindowRounding, 0.0f);
        ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(0.0f, 0.0f));
        if (ImGui::BeginPopup(popup_id, ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoScrollbar))
        {
            ImDrawList* pdl = ImGui::GetWindowDrawList();
            ImVec2 w_min = ImGui::GetWindowPos();
            w_min.x = floorf(w_min.x);
            w_min.y = floorf(w_min.y);
            ImVec2 w_max = ImVec2(w_min.x + pop_w, w_min.y + pop_h);
            DrawPixelBox(pdl, w_min, w_max, GroupU32(), border_light, border_dark);
            ImGui::Dummy(ImVec2(pop_w, pop_h));
            float cur_y = w_min.y + pad_y;
            float item_w = pop_w - pad_x * 2.0f;
            g_inQuestionPopup = true;
            bool is_child_popup_active = false;
            for (int i = 0; i < item_count; i++)
            {
                char auto_cpid[64];
                snprintf(auto_cpid, sizeof(auto_cpid), "##q_cp_%s_%d", id ? id : "qb", i);
                char auto_cpid2[64];
                snprintf(auto_cpid2, sizeof(auto_cpid2), "##q_cp2_%s_%d", id ? id : "qb", i);
                const char* cp1_id = items[i].id ? items[i].id : auto_cpid;
                const char* cp2_id = items[i].id2 ? items[i].id2 : auto_cpid2;
                char ctx_id1[64];
                snprintf(ctx_id1, sizeof(ctx_id1), "%s##cp_ctx", cp1_id);
                char ctx_id2[64];
                snprintf(ctx_id2, sizeof(ctx_id2), "%s##cp_ctx", cp2_id);
                char out_id1[64];
                snprintf(out_id1, sizeof(out_id1), "%s_out", cp1_id);
                if (ImGui::IsPopupOpen(cp1_id) || ImGui::IsPopupOpen(ctx_id1) || ImGui::IsPopupOpen(out_id1) ||
                    ImGui::IsPopupOpen(cp2_id) || ImGui::IsPopupOpen(ctx_id2))
                {
                    is_child_popup_active = true;
                    break;
                }
                if (items[i].type == QITEM_SUBMENU && items[i].id)
                {
                    char subpid[64];
                    snprintf(subpid, sizeof(subpid), "##qb_pop_%s", items[i].id);
                    if (ImGui::IsPopupOpen(subpid))
                    {
                        is_child_popup_active = true;
                        break;
                    }
                }
            }
            for (int i = 0; i < item_count; i++)
            {
                bool pair_show = items[i].type != QITEM_COLORPICKER_PAIR ||
                    ((!items[i].cond || *items[i].cond) || (!items[i].cond2 || *items[i].cond2));
                if ((items[i].cond && !*items[i].cond && items[i].type != QITEM_COLORPICKER_PAIR) || !pair_show)
                {
                    continue;
                }
                if (items[i].type == QITEM_CHECKBOX)
                {
                    float cb_x = w_min.x + pad_x;
                    float cb_y = floorf(cur_y + (20.0f - 14.0f) * 0.5f);
                    DrawCheckbox(pdl, ImVec2(cb_x, cb_y), items[i].bool_val, items[i].label, f, fs, !is_child_popup_active);
                    char auto_cpid[64];
                    snprintf(auto_cpid, sizeof(auto_cpid), "##q_cp_%s_%d", id ? id : "qb", i);
                    char auto_cpid2[64];
                    snprintf(auto_cpid2, sizeof(auto_cpid2), "##q_cp2_%s_%d", id ? id : "qb", i);
                    const char* cp1_id = items[i].id ? items[i].id : auto_cpid;
                    const char* cp2_id = items[i].id2 ? items[i].id2 : auto_cpid2;
                    if (items[i].col_val && items[i].col_val2)
                    {
                        float sx = w_max.x - pad_x - 14.0f;
                        DrawColorPicker(cp1_id, pdl, ImVec2(sx - 20.0f, cb_y), ImVec2(14.0f, 14.0f), items[i].col_val, nullptr, nullptr);
                        DrawColorPicker(cp2_id, pdl, ImVec2(sx, cb_y), ImVec2(14.0f, 14.0f), items[i].col_val2, nullptr, nullptr);
                    }
                    else if (items[i].col_val)
                    {
                        ImVec2 cp_pos(w_max.x - pad_x - 14.0f, cb_y);
                        DrawColorPicker(cp1_id, pdl, cp_pos, ImVec2(14.0f, 14.0f), items[i].col_val, items[i].outline_opt, items[i].outline_col);
                    }
                    if (items[i].key_val)
                    {
                        char auto_kbid[64];
                        snprintf(auto_kbid, sizeof(auto_kbid), "##q_kb_%s_%d", id ? id : "qb", i);
                        DrawKeybind(items[i].id ? items[i].id : auto_kbid, pdl, ImVec2(w_max.x - pad_x, cb_y), items[i].key_val, items[i].mode_val, f, fs);
                    }
                    cur_y += 20.0f;
                }
                else if (items[i].type == QITEM_SUBMENU)
                {
                    float row_y = floorf(cur_y + (20.0f - 14.0f) * 0.5f);
                    if (items[i].bool_val)
                    {
                        DrawCheckbox(pdl, ImVec2(w_min.x + pad_x, row_y), items[i].bool_val, items[i].label, f, fs, !is_child_popup_active);
                    }
                    else if (items[i].label && items[i].label[0] != '\0')
                    {
                        DrawOutlinedText(pdl, f, fs, ImVec2(w_min.x + pad_x, row_y), TextU32(), border_dark, items[i].label);
                    }
                    bool is_open = items[i].open_val && *items[i].open_val;
                    const char* tg_text = is_open ? "[ - ]" : "[ + ]";
                    ImVec2 tg_sz = f->CalcTextSizeA(fs, FLT_MAX, 0.0f, tg_text);
                    float sw_right = floorf(w_max.x - pad_x);
                    float tg_right = sw_right;
                    if (items[i].col_val)
                        tg_right = floorf(sw_right - 14.0f - 6.0f);
                    float tg_x = floorf(tg_right - tg_sz.x);
                    float tg_y = floorf(row_y + (14.0f - tg_sz.y) * 0.5f);
                    bool tg_hov = (m.x >= tg_x - 3.0f && m.x <= tg_right + 3.0f && tg_y - 2.0f <= m.y && m.y <= tg_y + 16.0f);
                    if (is_child_popup_active || g_activeBindId != nullptr)
                        tg_hov = false;
                    if (tg_hov)
                    {
                        ImGui::SetMouseCursor(ImGuiMouseCursor_Hand);
                        if (ImGui::IsMouseClicked(0) && items[i].open_val)
                        {
                            *items[i].open_val = !*items[i].open_val;
                            UiClick();
                        }
                    }
                    DrawOutlinedText(pdl, f, fs, ImVec2(tg_x, tg_y), tg_hov ? TextU32() : TextDimU32(), border_dark, tg_text);
                    if (items[i].col_val)
                    {
                        char auto_subcp[64];
                        snprintf(auto_subcp, sizeof(auto_subcp), "##q_subcp_%s", items[i].id ? items[i].id : "qb");
                        DrawColorPicker(auto_subcp, pdl, ImVec2(sw_right - 14.0f, row_y), ImVec2(14.0f, 14.0f), items[i].col_val, items[i].outline_opt, items[i].outline_col);
                    }
                    cur_y += 20.0f;
                    if (is_open && items[i].sub_items && items[i].sub_count > 0)
                    {
                        int tl_rows = 0;
                        for (int c = 0; c < items[i].sub_count; ++c)
                        {
                            const QuestionItem& s = items[i].sub_items[c];
                            if (s.cond && !*s.cond)
                                continue;
                            if (s.type == QITEM_CHECKBOX || s.type == QITEM_COLORPICKER)
                                ++tl_rows;
                        }
                        if (tl_rows > 0)
                        {
                            float tl_x = floorf(w_min.x + pad_x + 10.0f - 6.0f);
                            float tl_top = floorf(cur_y + 3.0f);
                            float tl_bot = floorf(cur_y + (float)(tl_rows - 1) * 20.0f + 17.0f);
                            pdl->AddLine(ImVec2(tl_x - 2.0f, tl_top), ImVec2(tl_x - 2.0f, tl_bot), border_dark, 1.0f);
                            pdl->AddLine(ImVec2(tl_x, tl_top), ImVec2(tl_x, tl_bot), AccentU32(), 2.0f);
                            pdl->AddLine(ImVec2(tl_x + 2.0f, tl_top), ImVec2(tl_x + 2.0f, tl_bot), border_dark, 1.0f);
                        }
                        for (int k = 0; k < items[i].sub_count; ++k)
                        {
                            const QuestionItem& sub = items[i].sub_items[k];
                            if (sub.cond && !*sub.cond)
                                continue;
                            if (sub.type == QITEM_CHECKBOX)
                            {
                                float scb_y = floorf(cur_y + (20.0f - 14.0f) * 0.5f);
                                DrawCheckbox(pdl, ImVec2(w_min.x + pad_x + 10.0f, scb_y), sub.bool_val, sub.label, f, fs, !is_child_popup_active);
                                if (sub.col_val)
                                {
                                    char auto_scp[64];
                                    snprintf(auto_scp, sizeof(auto_scp), "##q_scp_%s_%d", items[i].id ? items[i].id : "qb", k);
                                    const char* scp_id = sub.id ? sub.id : auto_scp;
                                    DrawColorPicker(scp_id, pdl, ImVec2(w_max.x - pad_x - 14.0f, scb_y), ImVec2(14.0f, 14.0f), sub.col_val, sub.outline_opt, sub.outline_col);
                                }
                                cur_y += 20.0f;
                            }
                            else if (sub.type == QITEM_COLORPICKER)
                            {
                                float scp_y = floorf(cur_y + (20.0f - 14.0f) * 0.5f);
                                if (sub.label && sub.label[0] != '\0')
                                {
                                    DrawOutlinedText(pdl, f, fs, ImVec2(w_min.x + pad_x + 10.0f, scp_y), TextU32(), border_dark, sub.label);
                                }
                                char auto_scp[64];
                                snprintf(auto_scp, sizeof(auto_scp), "##q_scpp_%s_%d", items[i].id ? items[i].id : "qb", k);
                                const char* scp_id = sub.id ? sub.id : auto_scp;
                                DrawColorPicker(scp_id, pdl, ImVec2(w_max.x - pad_x - 14.0f, scp_y), ImVec2(14.0f, 14.0f), sub.col_val, sub.outline_opt, sub.outline_col);
                                cur_y += 20.0f;
                            }
                        }
                    }
                }
                else if (items[i].type == QITEM_SLIDER)
                {
                    float sl_x = w_min.x + pad_x;
                    float sl_h = (items[i].label && items[i].label[0] != '\0') ? (kLabeledCtrlH + 4.0f) : 17.0f;
                    DrawSlider(items[i].id ? items[i].id : "##q_sl", pdl, ImVec2(sl_x, cur_y), item_w, items[i].int_val, items[i].min_val, items[i].max_val, items[i].label, items[i].format ? items[i].format : "%d", f, fs);
                    cur_y += sl_h;
                }
                else if (items[i].type == QITEM_SLIDERF)
                {
                    float sl_x = w_min.x + pad_x;
                    float sl_h = (items[i].label && items[i].label[0] != '\0') ? (kLabeledCtrlH + 4.0f) : 17.0f;
                    DrawSliderFloat(items[i].id ? items[i].id : "##q_slf", pdl, ImVec2(sl_x, cur_y), item_w, items[i].float_val, items[i].float_min, items[i].float_max, items[i].label, items[i].format ? items[i].format : "%.1f", f, fs);
                    cur_y += sl_h;
                }
                else if (items[i].type == QITEM_DROPDOWN)
                {
                    float dd_x = w_min.x + pad_x;
                    float dd_h = (items[i].label && items[i].label[0] != '\0') ? (kLabeledBoxH + 4.0f) : 24.0f;
                    DrawDropdown(items[i].id ? items[i].id : "##q_dd", pdl, ImVec2(dd_x, cur_y), item_w, items[i].dd_mask, items[i].dd_items, items[i].dd_count, items[i].label, f, fs);
                    cur_y += dd_h;
                }
                else if (items[i].type == QITEM_DROPDOWNSINGLE)
                {
                    float dd_x = w_min.x + pad_x;
                    float dd_h = (items[i].label && items[i].label[0] != '\0') ? (kLabeledBoxH + 4.0f) : 24.0f;
                    DrawDropdownSingle(items[i].id ? items[i].id : "##q_dds", pdl, ImVec2(dd_x, cur_y), item_w, items[i].dd_sel, items[i].dd_items, items[i].dd_count, items[i].label, f, fs);
                    cur_y += dd_h;
                }
                else if (items[i].type == QITEM_COLORPICKER)
                {
                    float row_y = floorf(cur_y + (20.0f - 14.0f) * 0.5f);
                    if (items[i].label && items[i].label[0] != '\0')
                    {
                        DrawOutlinedText(pdl, f, fs, ImVec2(w_min.x + pad_x, row_y), TextU32(), border_dark, items[i].label);
                    }
                    char auto_cpid[64];
                    snprintf(auto_cpid, sizeof(auto_cpid), "##q_cp_%s_%d", id ? id : "qb", i);
                    const char* cp_id = items[i].id ? items[i].id : auto_cpid;
                    ImVec2 cp_pos(w_max.x - pad_x - 14.0f, row_y);
                    DrawColorPicker(cp_id, pdl, cp_pos, ImVec2(14.0f, 14.0f), items[i].col_val, items[i].outline_opt, items[i].outline_col);
                    cur_y += 20.0f;
                }
                else if (items[i].type == QITEM_COLORPICKER_PAIR)
                {
                    bool show1 = !items[i].cond || *items[i].cond;
                    bool show2 = !items[i].cond2 || *items[i].cond2;
                    float row_y = floorf(cur_y + (20.0f - 14.0f) * 0.5f);
                    if (items[i].label && items[i].label[0] != '\0')
                    {
                        DrawOutlinedText(pdl, f, fs, ImVec2(w_min.x + pad_x, row_y), TextU32(), border_dark, items[i].label);
                    }
                    char auto_cpid1[64];
                    snprintf(auto_cpid1, sizeof(auto_cpid1), "##q_cp1_%s_%d", id ? id : "qb", i);
                    char auto_cpid2[64];
                    snprintf(auto_cpid2, sizeof(auto_cpid2), "##q_cp2_%s_%d", id ? id : "qb", i);
                    const char* cp1_id = items[i].id ? items[i].id : auto_cpid1;
                    const char* cp2_id = items[i].id2 ? items[i].id2 : auto_cpid2;
                    float sx = w_max.x - pad_x - 14.0f;
                    if (show1 && show2)
                    {
                        DrawColorPicker(cp1_id, pdl, ImVec2(sx - 20.0f, row_y), ImVec2(14.0f, 14.0f), items[i].col_val, nullptr, nullptr);
                        DrawColorPicker(cp2_id, pdl, ImVec2(sx, row_y), ImVec2(14.0f, 14.0f), items[i].col_val2, nullptr, nullptr);
                    }
                    else if (show1)
                    {
                        DrawColorPicker(cp1_id, pdl, ImVec2(sx, row_y), ImVec2(14.0f, 14.0f), items[i].col_val, nullptr, nullptr);
                    }
                    else if (show2)
                    {
                        DrawColorPicker(cp2_id, pdl, ImVec2(sx, row_y), ImVec2(14.0f, 14.0f), items[i].col_val2, nullptr, nullptr);
                    }
                    cur_y += 20.0f;
                }
                else if (items[i].type == QITEM_KEYBIND)
                {
                    float row_y = floorf(cur_y + (20.0f - 14.0f) * 0.5f);
                    if (items[i].label && items[i].label[0] != '\0')
                    {
                        DrawOutlinedText(pdl, f, fs, ImVec2(w_min.x + pad_x, row_y), TextU32(), border_dark, items[i].label);
                    }
                    char auto_kbid[64];
                    snprintf(auto_kbid, sizeof(auto_kbid), "##q_kb_%s_%d", id ? id : "qb", i);
                    const char* kb_id = items[i].id ? items[i].id : auto_kbid;
                    DrawKeybind(kb_id, pdl, ImVec2(w_max.x - pad_x, row_y), items[i].key_val, items[i].mode_val, f, fs);
                    cur_y += 20.0f;
                }
                else if (items[i].type == QITEM_LABEL)
                {
                    if (items[i].label && items[i].label[0] != '\0')
                    {
                        float lb_y = floorf(cur_y + (20.0f - fs) * 0.5f);
                        DrawOutlinedText(pdl, f, fs, ImVec2(w_min.x + pad_x, lb_y), TextDimU32(), border_dark, items[i].label);
                    }
                    cur_y += 20.0f;
                }
                else if (items[i].type == QITEM_TEXTINPUT && items[i].text_buf && items[i].text_size > 0)
                {
                    char auto_tid[64];
                    snprintf(auto_tid, sizeof(auto_tid), "##q_ti_%s_%d", id ? id : "qb", i);
                    const char* ti_id = items[i].id ? items[i].id : auto_tid;
                    DrawTextInput(ti_id, pdl, ImVec2(w_min.x + pad_x, cur_y), item_w, items[i].text_buf, items[i].text_size, items[i].label, items[i].hint, f, fs);
                    cur_y += (items[i].label && items[i].label[0] != '\0') ? 37.0f : 24.0f;
                }
            }
            g_inQuestionPopup = false;
            ImGui::EndPopup();
        }
        ImGui::PopStyleVar(3);
        ImGui::PopStyleColor(2);
        return is_hov || own_popup || sub_any;
    }
    inline bool DrawQuestionButton(const char* id, ImDrawList* dl, ImVec2 right_edge, QuestionOption* options, int option_count, ImFont* font = nullptr, float font_size = 13.0f)
    {
        QuestionItem stack_items[16];
        int n = (option_count < 16) ? option_count : 16;
        for (int i = 0; i < n; i++)
        {
            char auto_cpid[64];
            snprintf(auto_cpid, sizeof(auto_cpid), "%s_qopt_%d", id ? id : "qb", i);
            if (options[i].col && options[i].col2)
            {
                char auto_cpid2[64];
                snprintf(auto_cpid2, sizeof(auto_cpid2), "%s_qopt2_%d", id ? id : "qb", i);
                stack_items[i] = MakeQCheckboxColorPair(options[i].id ? options[i].id : auto_cpid, options[i].label, options[i].val, options[i].col, options[i].id2 ? options[i].id2 : auto_cpid2, options[i].col2, options[i].cond);
            }
            else if (options[i].col)
            {
                stack_items[i] = MakeQCheckboxColor(options[i].id ? options[i].id : auto_cpid, options[i].label, options[i].val, options[i].col, options[i].outline_opt, options[i].outline_col, options[i].cond);
            }
            else
            {
                stack_items[i] = MakeQCheckbox(options[i].label, options[i].val, options[i].cond);
            }
        }
        return DrawQuestionButton(id, dl, right_edge, stack_items, n, font, font_size);
    }
    inline bool DrawQuestionButton(const char* id, ImDrawList* dl, ImVec2 right_edge, bool* sub_val, const char* sub_label = "Sub-option", ImVec4* col = nullptr, ImFont* font = nullptr, float font_size = 13.0f)
    {
        QuestionOption opt(sub_val, sub_label, col);
        return DrawQuestionButton(id, dl, right_edge, &opt, 1, font, font_size);
    }
    inline float KeybindTextWidth(const char* bind_id, int key, ImFont* font = nullptr, float font_size = 13.0f)
    {
        char buf[64];
        if (g_activeBindId != nullptr && bind_id && strcmp(g_activeBindId, bind_id) == 0)
            snprintf(buf, sizeof(buf), "[ ]");
        else if (key == 0)
            snprintf(buf, sizeof(buf), "[ . . . ]");
        else
            snprintf(buf, sizeof(buf), "[ %s ]", GetKeyDisplayName(key));
        ImFont* f = font ? font : ImGui::GetFont();
        return f->CalcTextSizeA(font_size, FLT_MAX, 0.0f, buf).x;
    }
    inline void UpdateThemeFromMask()
    {
        static int s_prevTheme = -1;
        if (s_prevTheme < 0) s_prevTheme = 0;
        if (g_themeMask != s_prevTheme)
        {
            int added = g_themeMask & ~s_prevTheme;
            int sel = -1;
            if (added != 0) { for (int i = 0; i < 7; i++) if (added & (1 << i)) { sel = i; break; } }
            else { for (int i = 0; i < 7; i++) if (g_themeMask & (1 << i)) { sel = i; break; } }
            if (sel < 0) sel = 0;
            g_themeMask = (1 << sel);
            s_prevTheme = g_themeMask;
            if (g_preserveLoadedGradient)
                g_preserveLoadedGradient = false;
            else
                ApplyThemePalette(sel);
        }
        if (g_themeMask == 0) { g_themeMask = (1 << 0); s_prevTheme = g_themeMask; }


        col::accent = AccentU32();
        col::accent_dim = BrightenU32(g_accent1, 0.65f);
        col::tint = IM_COL32((int)(g_accent1.x * 255.0f), (int)(g_accent1.y * 255.0f), (int)(g_accent1.z * 255.0f), 18);
        col::panel = ImGui::ColorConvertFloat4ToU32(ImVec4(g_colGroup.x, g_colGroup.y,
            g_colGroup.z, g_menuTransparency ? 0.80f : g_colGroup.w));
        col::control = CtrlBgU32();
        col::hovered = CtrlHovU32();
        col::border = BorderU32();
        col::outline = ControlBorderU32();
        col::frame = ControlBorderU32();
        col::button = CtrlBgU32();
        col::text = TextU32();
        col::dim = TextDimU32();
        col::bright = BrightenU32(g_colText, 1.08f);
        col::faint = IM_COL32(111, 103, 122, 255);
        col::checked = AccentU32();
        col::fill = AccentDimU32();
        col::popup = CtrlBgU32();
    }


    inline void ApplySharedImGuiStyle()
    {
        ImGuiStyle& style = ImGui::GetStyle();
        style.WindowRounding = 8.0f;
        style.ChildRounding = 7.0f;
        style.FrameRounding = 5.0f;
        style.PopupRounding = 7.0f;
        style.GrabRounding = 5.0f;
        style.ScrollbarRounding = 4.0f;
        style.WindowBorderSize = 1.0f;
        style.FrameBorderSize = 1.0f;
        style.PopupBorderSize = 1.0f;
        style.ScrollbarSize = 6.0f;
        style.ItemSpacing = ImVec2(8.0f, 9.0f);
        ImVec4* c = style.Colors;
        c[ImGuiCol_Text] = g_colText;
        c[ImGuiCol_TextDisabled] = g_colTextDim;
        c[ImGuiCol_WindowBg] = g_colFrame;
        c[ImGuiCol_ChildBg] = ImVec4(g_colGroup.x, g_colGroup.y, g_colGroup.z,
            g_menuTransparency ? 0.80f : g_colGroup.w);
        c[ImGuiCol_PopupBg] = g_colCtrl;
        c[ImGuiCol_Border] = g_colControlBorder;
        c[ImGuiCol_FrameBg] = g_colCtrl;
        c[ImGuiCol_FrameBgHovered] = g_colCtrlHov;
        c[ImGuiCol_FrameBgActive] = g_colCtrlHov;
        c[ImGuiCol_Button] = g_colCtrl;
        c[ImGuiCol_ButtonHovered] = g_colCtrlHov;
        c[ImGuiCol_ButtonActive] = g_colCtrlHov;
        c[ImGuiCol_Header] = g_colGroup;
        c[ImGuiCol_HeaderHovered] = g_colCtrlHov;
        c[ImGuiCol_HeaderActive] = g_colCtrlHov;
        c[ImGuiCol_CheckMark] = g_accent1;
        c[ImGuiCol_SliderGrab] = g_accent1;
        c[ImGuiCol_SliderGrabActive] = g_accent1;
        c[ImGuiCol_ResizeGrip] = g_colBorder;
        c[ImGuiCol_ResizeGripHovered] = g_accent1;
        c[ImGuiCol_ResizeGripActive] = g_accent1;
        c[ImGuiCol_Separator] = g_colBorder;
        c[ImGuiCol_ScrollbarBg] = ImVec4(0, 0, 0, 0);
        c[ImGuiCol_ScrollbarGrab] = g_colCtrlHov;
        c[ImGuiCol_ScrollbarGrabHovered] = g_colBorder;
        c[ImGuiCol_ScrollbarGrabActive] = g_accent1;
        c[ImGuiCol_TextSelectedBg] = ImVec4(g_accent1.x, g_accent1.y, g_accent1.z, 0.26f);
    }


    inline void ClampPanelOnScreen(ImVec2& pos, ImVec2 size, ImVec2 display)
    {
        pos.x = std::clamp(pos.x, 6.0f, ImMax(6.0f, display.x - size.x - 6.0f));
        pos.y = std::clamp(pos.y, 6.0f, ImMax(6.0f, display.y - size.y - 6.0f));
    }
    inline void ResizeFloatingPanel(const char* id, ImVec2& desired, ImVec2 minimum)
    {
        ImGuiWindow* w = ImGui::GetCurrentWindow();
        if (!w) return;
        static std::unordered_map<ImGuiID, bool> active;
        ImGuiID key = w->GetID(id);
        ImVec2 pos = w->Pos, size = w->Size;
        ImVec2 mouse = ImGui::GetIO().MousePos;
        ImRect grip(ImVec2(pos.x + size.x - 19.0f, pos.y + size.y - 19.0f), pos + size);
        bool hov = grip.Contains(mouse);
        if (hov) ImGui::SetMouseCursor(ImGuiMouseCursor_ResizeNWSE);

        if (hov && ImGui::IsMouseClicked(ImGuiMouseButton_Left) && !IsModalActive()) active[key] = true;
        if (active[key])
        {
            if (ImGui::IsMouseDown(ImGuiMouseButton_Left))
            {
                ImVec2 bounds = ImGui::GetIO().DisplaySize;
                desired.x = std::clamp(mouse.x - pos.x, minimum.x, ImMax(minimum.x, bounds.x - pos.x - 4.0f));
                desired.y = std::clamp(mouse.y - pos.y, minimum.y, ImMax(minimum.y, bounds.y - pos.y - 4.0f));
            }
            else active[key] = false;
        }
    }

    inline float NavTile() { return 30.0f * MenuScale(); }
    inline float NavPad() { return 6.0f * MenuScale(); }
    inline float NavGap() { return 6.0f * MenuScale(); }
    inline constexpr float kNavTop = 9.0f;
    inline void CalcNavBarRect(int width, int height, ImVec2& outMin, ImVec2& outMax)
    {
        (void)height;
        const float bw = NavPad() * 2.0f + 6.0f * NavTile() + 5.0f * NavGap();
        const float bh = NavPad() * 2.0f + NavTile() + 7.0f * MenuScale();
        float bx0 = floorf(((float)width - bw) * 0.5f);
        outMin = ImVec2(bx0, kNavTop);
        outMax = ImVec2(bx0 + bw, kNavTop + bh);
    }
    inline void DrawDockGlyph(ImDrawList* dl, int type, ImVec2 c, ImU32 tint)
    {

        const float scale = 0.70f * MenuScale();
        const float lineWidth = 1.55f * MenuScale();
        const auto p = [&](float x, float y) { return ImVec2(c.x + x * scale, c.y + y * scale); };
        const auto line = [&](float x0, float y0, float x1, float y1)
            { dl->AddLine(p(x0, y0), p(x1, y1), tint, lineWidth); };
        const auto rect = [&](float x0, float y0, float x1, float y1, float rounding)
            { dl->AddRect(p(x0, y0), p(x1, y1), tint, rounding * scale, 0, lineWidth); };
        if (type == 0)
        {
            line(-10, -1, 0, -10);line(0, -10, 10, -1);line(-8, -2, -8, 10);
            line(8, -2, 8, 10);line(-8, 10, 8, 10);rect(-2, 2, 3, 10, 0);
        }
        else if (type == 1)
        {
            dl->AddCircle(p(-3, -5), 4 * scale, tint, 16, lineWidth);
            dl->AddRect(p(-11, 2), p(5, 10), tint, 5 * scale, ImDrawFlags_RoundCornersTop, lineWidth);
            dl->AddCircle(p(7, -3), 3 * scale, tint, 16, lineWidth);
            line(7, 2, 11, 5);line(11, 5, 11, 9);
        }
        else if (type == 2)
        {
            line(-11, -6, -3, -6);line(-3, -6, 0, -3);line(0, -3, 11, -3);
            line(-11, -6, -11, 9);line(-11, 9, 11, 9);line(11, 9, 11, -3);line(-11, 0, 11, 0);
        }
        else if (type == 4)
        {
            dl->AddCircle(c, 10 * scale, tint, 28, lineWidth);
            dl->AddCircleFilled(p(-4, -4), 1.6f * scale, tint);
            dl->AddCircleFilled(p(3, -5), 1.6f * scale, tint);
            dl->AddCircleFilled(p(-5, 3), 1.6f * scale, tint);
            dl->AddCircle(p(4, 4), 3.5f * scale, tint, 16, lineWidth);
        }
        else if (type == 5)
        {
            line(-11, 0, -5, -6);line(-5, -6, 5, -6);line(5, -6, 11, 0);
            line(11, 0, 5, 6);line(5, 6, -5, 6);line(-5, 6, -11, 0);
            dl->AddCircle(c, 3.5f * scale, tint, 20, lineWidth);
        }
        else if (type == 6)
        {
            line(-4, -8, -11, 0);line(-11, 0, -4, 8);
            line(4, -8, 11, 0);line(11, 0, 4, 8);line(2, -10, -2, 10);
        }
    }

    inline void DrawMainTabGlyph(ImDrawList* dl, int index, ImVec2 c, ImU32 ink)
    {
        if (!dl) return;
        const float s = std::clamp(g_menuFrameScale, 0.75f, 1.50f);
        const float w = ImMax(1.1f, 1.45f * s);
        const auto P = [&](float x, float y) { return ImVec2(c.x + x * s, c.y + y * s); };
        const auto L = [&](float x, float y, float xx, float yy) { dl->AddLine(P(x, y), P(xx, yy), ink, w); };
        switch (index)
        {
        case 0:
            dl->AddCircle(P(0, 0), 5.7f * s, ink, 48, w);
            dl->AddCircle(P(0, 0), 2.7f * s, ink, 32, w);
            dl->AddCircleFilled(P(0, 0), 0.95f * s, ink, 16);
            L(-10.2f, 0.0f, -7.4f, 0.0f);
            L(7.4f, 0.0f, 10.2f, 0.0f);
            L(0.0f, -10.2f, 0.0f, -7.4f);
            L(0.0f, 7.4f, 0.0f, 10.2f);
            break;
        case 1:
            dl->PathLineTo(P(-9, 0));
            dl->PathBezierCubicCurveTo(P(-4, -6), P(4, -6), P(9, 0), 12);
            dl->PathBezierCubicCurveTo(P(4, 6), P(-4, 6), P(-9, 0), 12);
            dl->PathStroke(ink, ImDrawFlags_Closed, w);
            dl->AddCircle(P(0, 0), 2.5f * s, ink, 24, w);
            dl->AddCircleFilled(P(0, 0), 0.9f * s, ink, 16);
            break;
        case 2:
            dl->AddCircle(P(0, 0), 7.2f * s, ink, 64, w);
            {
                ImVec2 longitude[49];
                for (int k = 0; k <= 48; ++k)
                {
                    const float a = (float)k * 6.28318530718f / 48.0f;
                    longitude[k] = P(3.2f * cosf(a), 7.2f * sinf(a));
                }
                dl->AddPolyline(longitude, 49, ink, ImDrawFlags_None, w);
            }
            L(-7.2f, 0, 7.2f, 0);
            L(-6.3f, -3.0f, 6.3f, -3.0f);
            L(-6.3f, 3.0f, 6.3f, 3.0f);
            break;
        case 3:
            L(-7, -5, 7, -5); L(-7, 0, 7, 0); L(-7, 5, 7, 5);
            dl->AddCircleFilled(P(-2, -5), 1.85f * s, ink, 16);
            dl->AddCircleFilled(P(4, 0), 1.85f * s, ink, 16);
            dl->AddCircleFilled(P(-4, 5), 1.85f * s, ink, 16);
            break;
        case 4:
        {
            ImVec2 gear[32];
            for (int k = 0; k < 32; ++k)
            {
                const float a = -1.57079632679f + (float)k * (6.28318530718f / 32.0f);
                const float r = (k % 4 == 1 || k % 4 == 2) ? 8.1f : 6.35f;
                gear[k] = P(cosf(a) * r, sinf(a) * r);
            }
            dl->AddPolyline(gear, 32, ink, ImDrawFlags_Closed, w);
            dl->AddCircle(P(0, 0), 2.35f * s, ink, 32, w);
        }
        break;
        default:
            dl->AddRect(P(-6.5f, -7.5f), P(3.5f, 5.0f), ink, 2.0f * s, 0, w);
            L(-3.6f, -3, 0.9f, -3);L(-3.6f, 0, 0.9f, 0);L(-3.6f, 3, 0.9f, 3);
            L(-2, 8, 7, 8);L(7, 8, 7, -4);
            break;
        }
    }

    inline bool NavHitTest(int x, int y, int width, int height)
    {
        ImVec2 mn, mx;
        CalcNavBarRect(width, height, mn, mx);
        return (x >= (int)mn.x && x <= (int)mx.x && y >= (int)mn.y && y <= (int)mx.y);
    }
    inline bool PanelHitTest(int x, int y)
    {
        if (g_settingsOpen && g_setPos.x >= 0.0f && x >= (int)g_setPos.x && x <= (int)(g_setPos.x + g_setSize.x) && y >= (int)(g_setPos.y - 16.0f) && y <= (int)(g_setPos.y + g_setSize.y + 16.0f))
        {
            return true;
        }
        if (g_themeOpen && g_themePos.x >= 0.0f && x >= (int)g_themePos.x && x <= (int)(g_themePos.x + g_themeSize.x) && y >= (int)(g_themePos.y - 16.0f) && y <= (int)(g_themePos.y + g_themeSize.y + 16.0f))
        {
            return true;
        }
        if (g_keybinds && g_menuOpen && g_bindsPos.x >= 0.0f && x >= (int)g_bindsPos.x && x <= (int)(g_bindsPos.x + g_bindsSize.x) && y >= (int)g_bindsPos.y && y <= (int)(g_bindsPos.y + g_bindsSize.y))
        {
            return true;
        }
        if (g_movement && g_menuOpen && g_movementPos.x >= 0.0f && x >= (int)g_movementPos.x && x <= (int)(g_movementPos.x + g_movementSize.x) && y >= (int)g_movementPos.y && y <= (int)(g_movementPos.y + g_movementSize.y))
        {
            return true;
        }
        if (g_internalDebug && g_menuOpen && g_debugPos.x >= 0.0f && x >= (int)g_debugPos.x && x <= (int)(g_debugPos.x + g_debugSize.x) && y >= (int)g_debugPos.y && y <= (int)(g_debugPos.y + g_debugSize.y))
        {
            return true;
        }
        if (g_explorerOpen && g_explorerPos.x >= 0.0f && x >= (int)g_explorerPos.x && x <= (int)(g_explorerPos.x + g_explorerSize.x) && y >= (int)g_explorerPos.y && y <= (int)(g_explorerPos.y + g_explorerSize.y))
        {
            return true;
        }
        if (g_playerPreviewOpen && g_playerPreviewPos.x >= 0.0f && x >= (int)g_playerPreviewPos.x && x <= (int)(g_playerPreviewPos.x + g_playerPreviewSize.x) && y >= (int)g_playerPreviewPos.y && y <= (int)(g_playerPreviewPos.y + g_playerPreviewSize.y))
        {
            return true;
        }
        if (g_playersOpen && g_playersPos.x >= 0.0f && x >= (int)g_playersPos.x && x <= (int)(g_playersPos.x + g_playersSize.x) && y >= (int)g_playersPos.y && y <= (int)(g_playersPos.y + g_playersSize.y))
        {
            return true;
        }
        if (g_luaOpen && g_luaPos.x >= 0.0f && x >= (int)g_luaPos.x && x <= (int)(g_luaPos.x + g_luaSize.x) && y >= (int)g_luaPos.y && y <= (int)(g_luaPos.y + g_luaSize.y))
        {
            return true;
        }
        return false;
    }
    ID3D11ShaderResourceView* LoadIconTexture(const unsigned char* png, int len);
    inline void RenderCustomCrosshair(ImDrawList* dl)
    {
        if (!dl || !g_customCrosshair) return;
        dl = ImGui::GetForegroundDrawList();
        static int lastDrawFrame = -1;
        if (lastDrawFrame == ImGui::GetFrameCount()) return;
        lastDrawFrame = ImGui::GetFrameCount();
        const ImGuiIO& io = ImGui::GetIO();
        ImVec2 center(floorf(io.DisplaySize.x * 0.5f + 0.5f),
            floorf(io.DisplaySize.y * 0.5f + 0.5f));
        if (g_crosshairFollowMouse && io.MousePos.x >= 0.0f && io.MousePos.y >= 0.0f)
            center = ImVec2(floorf(io.MousePos.x + 0.5f), floorf(io.MousePos.y + 0.5f));
        const float angle = g_crosshairSpin ? (float)ImGui::GetTime() *
            g_crosshairSpinSpeed * 0.01745329252f : 0.0f;
        const float cs = cosf(angle), sn = sinf(angle);
        const float gap = floorf(std::clamp(g_crosshairGap, 0.0f, 25.0f) + 0.5f);
        const float arm = floorf(std::clamp(g_crosshairLength, 2.0f, 30.0f) + 0.5f);
        const float thick = floorf(std::clamp(g_crosshairThickness, 1.0f, 6.0f) + 0.5f);
        const auto rot = [&](float x, float y) {
            return ImVec2(center.x + x * cs - y * sn, center.y + x * sn + y * cs);
            };
        const auto colorAt = [&](float t) {
            const ImVec4& a = g_crosshairColor;
            const ImVec4& b = g_crosshairGradient ? g_crosshairSecondColor : g_crosshairColor;
            return ImGui::ColorConvertFloat4ToU32(ImVec4(
                a.x + (b.x - a.x) * t, a.y + (b.y - a.y) * t,
                a.z + (b.z - a.z) * t, a.w + (b.w - a.w) * t));
            };


        const auto armLine = [&](float x0, float y0, float x1, float y1, bool reverseColors = false) {
            const ImVec2 a = rot(x0, y0), b = rot(x1, y1);
            const bool straight = fabsf(sn) < 0.00001f && fabsf(cs - 1.0f) < 0.00001f;
            const bool horizontal = fabsf(y0 - y1) < 0.001f;
            const bool vertical = fabsf(x0 - x1) < 0.001f;
            if (straight && (horizontal || vertical))
            {

                ImVec2 lo, hi;
                if (horizontal)
                {
                    lo = ImVec2(floorf(ImMin(a.x, b.x) + 0.5f), floorf(a.y - thick * 0.5f + 0.5f));
                    hi = ImVec2(floorf(ImMax(a.x, b.x) + 0.5f), lo.y + thick);
                }
                else
                {
                    lo = ImVec2(floorf(a.x - thick * 0.5f + 0.5f), floorf(ImMin(a.y, b.y) + 0.5f));
                    hi = ImVec2(lo.x + thick, floorf(ImMax(a.y, b.y) + 0.5f));
                }
                if (g_crosshairGlow)
                {
                    for (int k = 3; k >= 1; --k)
                    {
                        const float spread = (float)k * 1.4f;
                        const float opacity = (0.036f / (float)k) * g_crosshairGlowIntensity;
                        dl->AddRectFilled(lo - ImVec2(spread, spread), hi + ImVec2(spread, spread),
                            ImGui::ColorConvertFloat4ToU32(ImVec4(g_crosshairColor.x,
                                g_crosshairColor.y, g_crosshairColor.z, opacity)), spread);
                    }
                }
                if (g_crosshairOutline)
                    dl->AddRectFilled(lo - ImVec2(1.0f, 1.0f), hi + ImVec2(1.0f, 1.0f), IM_COL32(0, 0, 0, 235));
                ImU32 c0 = colorAt(reverseColors ? 1.0f : 0.0f);
                ImU32 c1 = colorAt(reverseColors ? 0.0f : 1.0f);
                if (horizontal)
                    dl->AddRectFilledMultiColor(lo, hi, c0, c1, c1, c0);
                else
                    dl->AddRectFilledMultiColor(lo, hi, c0, c0, c1, c1);
                return;
            }
            if (g_crosshairGlow)
                for (int k = 3;k >= 1;--k)
                    dl->AddLine(a, b, ImGui::ColorConvertFloat4ToU32(ImVec4(
                        g_crosshairColor.x, g_crosshairColor.y, g_crosshairColor.z,
                        0.04f * g_crosshairGlowIntensity / (float)k)), thick + 2.0f * k);
            if (g_crosshairOutline) dl->AddLine(a, b, IM_COL32(0, 0, 0, 235), thick + 2.0f);

            const int steps = 16;
            for (int i = 0;i < steps;++i)
            {
                const float t0 = (float)i / steps, t1 = (float)(i + 1) / steps;
                const ImVec2 p0(a.x + (b.x - a.x) * t0, a.y + (b.y - a.y) * t0);
                const ImVec2 p1(a.x + (b.x - a.x) * t1, a.y + (b.y - a.y) * t1);
                dl->AddLine(p0, p1, colorAt(reverseColors ? 1.0f - (t0 + t1) * 0.5f : (t0 + t1) * 0.5f), thick);
            }
            };
        switch (std::clamp(g_crosshairShape, 0, 2))
        {
        case 0:
            armLine(-gap - arm, 0, -gap, 0);
            armLine(gap, 0, gap + arm, 0, true);
            armLine(0, -gap - arm, 0, -gap);
            armLine(0, gap, 0, gap + arm, true);
            break;
        case 1:
            armLine(-gap - arm, 0, -gap, 0);
            armLine(gap, 0, gap + arm, 0, true);
            armLine(0, -gap - arm, 0, -gap);
            break;
        default:
            for (int sx : {-1, 1}) for (int sy : {-1, 1})
                armLine(sx * gap * 0.70710678f, sy * gap * 0.70710678f,
                    sx * (gap + arm) * 0.70710678f, sy * (gap + arm) * 0.70710678f);
            break;
        }
        if (g_crosshairDot)
        {
            const float r = floorf(std::clamp(g_crosshairDotSize, 1.0f, 6.0f) + 0.5f);
            const int shape = std::clamp(g_crosshairDotShape, 0, 3);
            const ImU32 primary = colorAt(0.0f), outline = IM_COL32(0, 0, 0, 235);
            if (g_crosshairGlow)
                dl->AddCircleFilled(center, r + 4.0f, ImGui::ColorConvertFloat4ToU32(
                    ImVec4(g_crosshairColor.x, g_crosshairColor.y, g_crosshairColor.z,
                        0.11f * g_crosshairGlowIntensity)), 24);
            if (shape == 0)
            {
                if (g_crosshairOutline) dl->AddCircleFilled(center, r + 1.0f, outline, 24);
                dl->AddCircleFilled(center, r, primary, 24);
            }
            else if (shape == 2)
            {
                ImVec2 lo(center.x - r, center.y - r), hi(center.x + r, center.y + r);
                if (g_crosshairOutline) dl->AddRectFilled(lo - ImVec2(1, 1), hi + ImVec2(1, 1), outline);
                dl->AddRectFilled(lo, hi, primary);
            }
            else
            {
                ImVec2 outer[4], inner[4]; int n = shape == 1 ? 4 : 3;
                if (shape == 1)
                {
                    outer[0] = rot(0, -r - 1);outer[1] = rot(r + 1, 0);
                    outer[2] = rot(0, r + 1);outer[3] = rot(-r - 1, 0);
                    inner[0] = rot(0, -r);inner[1] = rot(r, 0);
                    inner[2] = rot(0, r);inner[3] = rot(-r, 0);
                }
                else
                {
                    outer[0] = rot(0, -r - 1);outer[1] = rot(r + 1, r + 1);outer[2] = rot(-r - 1, r + 1);
                    inner[0] = rot(0, -r);inner[1] = rot(r, r);inner[2] = rot(-r, r);
                }
                if (g_crosshairOutline) dl->AddConvexPolyFilled(outer, n, outline);
                dl->AddConvexPolyFilled(inner, n, primary);
            }
        }
        std::string label;
        if (g_crosshairShowTarget)
        {
            uintptr_t targetAddr = 0;
            if (thenwefuckin::aim::debug_target_player(targetAddr))
            {
                for (const auto& e : V::wcache::entries)
                {
                    if (e.playerAddr != targetAddr) continue;
                    char status[96];
                    snprintf(status, sizeof(status), "%.48s  %.0f / %.0f HP",
                        e.name.empty() ? "Target" : e.name.c_str(), e.hp, e.maxHp);
                    label = status;
                    break;
                }
            }
        }
        if (g_crosshairShowText && g_crosshairText[0])
        {
            if (!label.empty()) label += "  |  ";
            label += g_crosshairText;
        }
        if (!label.empty())
        {
            const auto& nt = V::esp_style.text_el[0];
            const bool inherit = g_crosshairLabelMatchName;
            ImFont* font = nullptr;
            float textPx = inherit ? V::esp_style.name_font_size : g_crosshairLabelFontSize;
            if (inherit) {
                font = ResolveEspFont(nt.font, g_espNameFont ? g_espNameFont : ImGui::GetFont());
            }
            else if (g_crosshairLabelFont >= 5) {
                const int fi = g_crosshairLabelFont - 5;
                font = fi >= 0 && fi < (int)g_documentFonts.size() ? g_documentFonts[fi].font : nullptr;
            }
            else font = MatchaMenuFonts::Get(std::clamp(g_crosshairLabelFont, 0, 4));
            if (!font) font = SelectedMenuFont();
            if (!font) font = ImGui::GetFont();
            const ImVec2 measured = font->CalcTextSizeA(textPx, FLT_MAX, 0.0f, label.c_str());
            const float x = std::clamp(center.x - measured.x * 0.5f, 4.0f, ImMax(4.0f, io.DisplaySize.x - measured.x - 4.0f));
            const float y = std::clamp(center.y + gap + arm + 13.0f, 4.0f, ImMax(4.0f, io.DisplaySize.y - textPx - 4.0f));
            const float* first = inherit ? S::name_color : &g_crosshairColor.x;
            const ImVec4 firstV(first[0], first[1], first[2], 1.0f);
            const ImU32 firstColor = ImGui::ColorConvertFloat4ToU32(firstV);
            const ImVec2 origin(x, y);
            const int vBefore = dl->VtxBuffer.Size;
            DrawOutlinedText(dl, font, textPx, origin, firstColor, IM_COL32(0, 0, 0, 230), label.c_str());
            const bool gradient = inherit ? nt.gradient : g_crosshairLabelGradient;
            const float* second = inherit ? nt.color_end : g_crosshairLabelGradientEnd;
            if (gradient) {
                const float phase = inherit && nt.animated ? (float)ImGui::GetTime() * nt.speed * .4f : 0.0f;
                for (int i = vBefore;i < dl->VtxBuffer.Size;++i) {
                    ImDrawVert& vert = dl->VtxBuffer[i];
                    if (vert.col != firstColor) continue; // preserve black outline
                    float t = std::clamp((vert.pos.x - x) / (std::max)(1.0f, measured.x), 0.0f, 1.0f);
                    if (phase != 0.f) { t = fmodf(t + phase, 2.f); if (t > 1.f) t = 2.f - t; }
                    vert.col = ImGui::ColorConvertFloat4ToU32(ImVec4(
                        firstV.x + (second[0] - firstV.x) * t,
                        firstV.y + (second[1] - firstV.y) * t,
                        firstV.z + (second[2] - firstV.z) * t, 1.f));
                }
            }
        }
    }
    inline void RenderWatermark(ImDrawList* dl, int width, float fps)
    {
        RenderCustomCrosshair(dl);
        if (!g_watermark || !dl) return;
        dl = ImGui::GetForegroundDrawList();
        static float smoothFps = -1.0f;
        if (smoothFps < 0.0f) smoothFps = fps;
        smoothFps += (fps - smoothFps) * ImMin(1.0f, ImGui::GetIO().DeltaTime * 6.0f);
        ImFont* f = SelectedMenuFont();
        if (!f) f = g_fontSmall ? g_fontSmall : ImGui::GetFont();
        const float fontPx = OverlayFontPx();
        const char* brand = "SpitWare";
        char stats[3][64] = {};
        int count = 0;
        if (g_watermarkFps)
            snprintf(stats[count++], sizeof(stats[0]), "%d FPS", (int)floorf(smoothFps + 0.5f));
        if (g_watermarkPlayers)
        {
            int n = 0;
            if (thenwefuckin::g_proc && thenwefuckin::g_proc->connected())
                n = (int)thenwefuckin::g_ctx.player_list().size();
            snprintf(stats[count++], sizeof(stats[0]), "%d players", std::clamp(n, 0, 9999));
        }
        if (g_watermarkDate)
        {
            time_t now = time(nullptr);
            struct tm dt = {}; localtime_s(&dt, &now);
            snprintf(stats[count++], sizeof(stats[0]), "%02d.%02d.%04d",
                dt.tm_mday, dt.tm_mon + 1, dt.tm_year + 1900);
        }
        const float gap = 9.0f, pad = 10.0f;
        const float height = ImMax(27.0f, fontPx + 15.0f);
        float bw = pad * 2.0f + 11.0f + 8.0f +
            f->CalcTextSizeA(fontPx, FLT_MAX, 0.0f, brand).x;
        for (int i = 0;i < count;++i)
            bw += 10.0f + f->CalcTextSizeA(fontPx, FLT_MAX, 0.0f, stats[i]).x + gap;
        bw = ceilf(bw);
        const ImVec2 mx((float)width - 12.0f, 13.0f + height);
        const ImVec2 mn(mx.x - bw, 13.0f);
        if (g_menuGlow) DrawSoftWindowGlow(dl, mn, mx, 11.0f);
        dl->AddRectFilled(mn, mx, SurfaceU32(), 11.0f);
        DrawSoftSurfaceGradient(dl, mn, mx, false, 11.0f);
        dl->AddRect(mn, mx, BorderU32(), 11.0f);
        dl->AddLine(ImVec2(mn.x + 12.0f, mn.y + 1.0f),
            ImVec2(mx.x - 12.0f, mn.y + 1.0f), AccentAlphaU32(82), 1.0f);
        float x = mn.x + pad;
        const float cy = mn.y + height * 0.5f;
        dl->AddRectFilled(ImVec2(x, cy - 5.0f), ImVec2(x + 10.0f, cy + 5.0f), AccentAlphaU32(53), 3.0f);
        dl->AddRect(ImVec2(x, cy - 5.0f), ImVec2(x + 10.0f, cy + 5.0f), AccentU32(), 3.0f);
        dl->AddCircleFilled(ImVec2(x + 5.0f, cy), 1.7f, AccentU32(), 12);
        x += 18.0f;
        DrawThemedText(dl, f, fontPx, ImVec2(x, floorf(cy - fontPx * 0.5f)), TextU32(), brand);
        x += f->CalcTextSizeA(fontPx, FLT_MAX, 0.0f, brand).x;
        for (int i = 0;i < count;++i)
        {
            x += gap;
            dl->AddLine(ImVec2(x, cy - 5.0f), ImVec2(x, cy + 5.0f), BorderU32(), 1.0f);
            x += 10.0f;
            DrawThemedText(dl, f, fontPx, ImVec2(x, floorf(cy - fontPx * 0.5f)),
                TextDimU32(), stats[i]);
            x += f->CalcTextSizeA(fontPx, FLT_MAX, 0.0f, stats[i]).x;
        }
    }
    inline int ImGuiKeyToVirtualKey(int key)
    {
        if (key >= ImGuiKey_0 && key <= ImGuiKey_9) return '0' + (key - ImGuiKey_0);
        if (key >= ImGuiKey_A && key <= ImGuiKey_Z) return 'A' + (key - ImGuiKey_A);
        if (key >= ImGuiKey_F1 && key <= ImGuiKey_F12) return VK_F1 + (key - ImGuiKey_F1);
        if (key >= ImGuiKey_Keypad0 && key <= ImGuiKey_Keypad9) return VK_NUMPAD0 + (key - ImGuiKey_Keypad0);
        if (key == ImGuiKey_MouseLeft) return VK_LBUTTON;
        if (key == ImGuiKey_MouseRight) return VK_RBUTTON;
        if (key == ImGuiKey_MouseMiddle) return VK_MBUTTON;
        if (key == ImGuiKey_MouseX1) return VK_XBUTTON1;
        if (key == ImGuiKey_MouseX2) return VK_XBUTTON2;
        if (key == ImGuiKey_Tab) return VK_TAB;
        if (key == ImGuiKey_LeftArrow) return VK_LEFT;
        if (key == ImGuiKey_RightArrow) return VK_RIGHT;
        if (key == ImGuiKey_UpArrow) return VK_UP;
        if (key == ImGuiKey_DownArrow) return VK_DOWN;
        if (key == ImGuiKey_PageUp) return VK_PRIOR;
        if (key == ImGuiKey_PageDown) return VK_NEXT;
        if (key == ImGuiKey_Home) return VK_HOME;
        if (key == ImGuiKey_End) return VK_END;
        if (key == ImGuiKey_Insert) return VK_INSERT;
        if (key == ImGuiKey_Delete) return VK_DELETE;
        if (key == ImGuiKey_Backspace) return VK_BACK;
        if (key == ImGuiKey_Space) return VK_SPACE;
        if (key == ImGuiKey_Enter || key == ImGuiKey_KeypadEnter) return VK_RETURN;
        if (key == ImGuiKey_Escape) return VK_ESCAPE;
        if (key == ImGuiKey_LeftShift) return VK_LSHIFT;
        if (key == ImGuiKey_RightShift) return VK_RSHIFT;
        if (key == ImGuiKey_LeftCtrl) return VK_LCONTROL;
        if (key == ImGuiKey_RightCtrl) return VK_RCONTROL;
        if (key == ImGuiKey_LeftAlt) return VK_LMENU;
        if (key == ImGuiKey_RightAlt) return VK_RMENU;
        if (key == ImGuiKey_LeftSuper) return VK_LWIN;
        if (key == ImGuiKey_RightSuper) return VK_RWIN;
        if (key == ImGuiKey_CapsLock) return VK_CAPITAL;
        if (key == ImGuiKey_NumLock) return VK_NUMLOCK;
        if (key == ImGuiKey_ScrollLock) return VK_SCROLL;
        if (key == ImGuiKey_Pause) return VK_PAUSE;
        if (key == ImGuiKey_PrintScreen) return VK_SNAPSHOT;
        if (key == ImGuiKey_KeypadDecimal) return VK_DECIMAL;
        if (key == ImGuiKey_KeypadDivide) return VK_DIVIDE;
        if (key == ImGuiKey_KeypadMultiply) return VK_MULTIPLY;
        if (key == ImGuiKey_KeypadSubtract) return VK_SUBTRACT;
        if (key == ImGuiKey_KeypadAdd) return VK_ADD;
        if (key == ImGuiKey_KeypadEnter) return VK_RETURN;
        if (key == ImGuiKey_Apostrophe) return VK_OEM_7;
        if (key == ImGuiKey_Comma) return VK_OEM_COMMA;
        if (key == ImGuiKey_Minus) return VK_OEM_MINUS;
        if (key == ImGuiKey_Period) return VK_OEM_PERIOD;
        if (key == ImGuiKey_Slash) return VK_OEM_2;
        if (key == ImGuiKey_Semicolon) return VK_OEM_1;
        if (key == ImGuiKey_Equal) return VK_OEM_PLUS;
        if (key == ImGuiKey_LeftBracket) return VK_OEM_4;
        if (key == ImGuiKey_Backslash) return VK_OEM_5;
        if (key == ImGuiKey_RightBracket) return VK_OEM_6;
        if (key == ImGuiKey_GraveAccent) return VK_OEM_3;
        if (key == ImGuiKey_Menu) return VK_APPS;
        return 0;
    }
    inline bool IsKeybindDown(int key)
    {
        if (key <= 0) return false;
        int vk = ImGuiKeyToVirtualKey(key);
        if (vk != 0)
        {
            return (GetAsyncKeyState(vk) & 0x8000) != 0;
        }
        if (key >= ImGuiKey_NamedKey_BEGIN && key < ImGuiKey_NamedKey_END)
        {
            return ImGui::IsKeyDown((ImGuiKey)key);
        }
        return false;
    }
    // Call ONCE per frame from the existing overlay input/update loop (also
    // when the menu is closed), replacing its old menu-toggle key check.
    // Uses physical L/R modifiers rather than relying on ImGui focus.
    inline bool IsMenuTogglePressed()
    {
        static int watchedKey = 0;
        static bool wasDown = false;
        const int key = (S::menu_toggle_key > 0) ? S::menu_toggle_key : ImGuiKey_Insert;
        const bool down = IsKeybindDown(key);
        if (g_menuToggleRebindPending)
        {
            watchedKey = key;
            wasDown = down;
            // Prevent the key press used to bind the menu from closing it.
            if (!down && g_activeBindId == nullptr)
                g_menuToggleRebindPending = false;
            return false;
        }
        if (key != watchedKey)
        {
            watchedKey = key;
            wasDown = down; // A newly bound, already-held key must be released first.
            return false;
        }
        const bool pressed = down && !wasDown;
        wasDown = down;
        return pressed && g_activeBindId == nullptr;
    }
    struct MenuKeyToggle
    {
        bool toggled = false;
        bool prevDown = false;
    };
    inline std::unordered_map<std::string, MenuKeyToggle> s_menuKeyToggles;
    inline std::mutex s_menuKeyMtx;
    inline bool IsMenuKeyActive(const char* id, int key, int mode)
    {
        if (mode == 0) return true;
        if (key <= 0) return false;
        bool down = IsKeybindDown(key);
        if (mode == 2) return down;
        std::lock_guard<std::mutex> lk(s_menuKeyMtx);
        std::string k = id ? id : "";
        MenuKeyToggle& st = s_menuKeyToggles[k];
        if (down && !st.prevDown) st.toggled = !st.toggled;
        st.prevDown = down;
        return st.toggled;
    }
    inline void RenderKeybinds(ImDrawList* dl, int width, int height)
    {
        dl = ImGui::GetForegroundDrawList();
        (void)width;
        (void)height;
        if (!g_keybinds)
        {
            return;
        }
        struct ActiveBind
        {
            const char* name;
            const char* mode_tag;
        };
        ActiveBind list[32];
        int count = 0;
        auto push_bind = [&](const char* bind_id, const char* name, bool feat_on, int key, int mode)
            {
                if (!feat_on || key <= 0 || count >= 32) return;
                bool active = IsMenuKeyActive(bind_id, key, mode);
                if (!active) return;
                const char* tag = (mode == 0) ? "[always]" : ((mode == 1) ? "[toggle]" : "[hold]");
                list[count].name = name;
                list[count].mode_tag = tag;
                count++;
            };
        push_bind("##aim_key", "Aimbot", S::aim_enabled, S::aim_key, S::aim_key_mode);
        push_bind("##autoshoot_key", "Auto shoot", S::aim_autoshoot, S::aim_autoshoot_key, S::aim_autoshoot_key_mode);
        push_bind("##walkspeed_key", "Walkspeed", S::walkspeed_enabled, S::walkspeed_key, S::walkspeed_key_mode);
        push_bind("##jumppower_key", "Jump power", S::jumppower_enabled, S::jumppower_key, S::jumppower_key_mode);
        push_bind("##gravity_key", "Gravity", S::gravity_enabled, S::gravity_key, S::gravity_key_mode);
        push_bind("##nofall_key", "No fall damage", S::nofall_enabled, S::nofall_key, S::nofall_key_mode);
        push_bind("##fov_key", "Camera FOV", S::fov_enabled, S::fov_key, S::fov_key_mode);
        push_bind("##zoom_key", "Zoom", S::zoom_enabled, S::zoom_key, S::zoom_key_mode);
        push_bind("##noclip_key", "Noclip", S::noclip_enabled, S::noclip_key, S::noclip_key_mode);
        push_bind("##fly_key", "Fly", S::fly_enabled, S::fly_key, S::fly_key_mode);
        push_bind("##freecam_key", "Freecam", S::freecam_enabled, S::freecam_key, S::freecam_key_mode);
        push_bind("##hipheight_key", "Hip height", S::hipheight_enabled, S::hipheight_key, S::hipheight_key_mode);
        push_bind("##infjump_key", "Infinite jump", S::infjump_enabled, S::infjump_key, S::infjump_key_mode);
        push_bind("##time_key", "Shadow changer", S::time_enabled, S::time_key, S::time_key_mode);
        push_bind("##night_key", "Night mode", S::night_enabled, S::night_key, S::night_key_mode);
        push_bind("##fog_key", "Fog", S::world_fog_enabled, S::world_fog_key, S::world_fog_key_mode);
        push_bind("##exposure_key", "Exposure", S::world_exposure_enabled, S::world_exposure_key, S::world_exposure_key_mode);
        push_bind("##ambient_key", "Ambient", S::ambient_enabled, S::ambient_key, S::ambient_key_mode);
        push_bind("##fullbright_key", "Fullbright", S::fullbright_enabled, S::fullbright_key, S::fullbright_key_mode);
        push_bind("##noshadow_key", "No shadows", S::noshadow_enabled, S::noshadow_key, S::noshadow_key_mode);
        push_bind("##nograss_key", "No grass", S::nograss_enabled, S::nograss_key, S::nograss_key_mode);
        push_bind("##ore_key", "Ores", S::world_ore_enabled, S::world_ore_key, S::world_ore_key_mode);
        push_bind("##plant_key", "Plants", S::world_plant_enabled, S::world_plant_key, S::world_plant_key_mode);
        push_bind("##bots_key", "Bots", S::world_bots_enabled, S::world_bots_key, S::world_bots_key_mode);
        push_bind("##animals_key", "Animals", S::world_animals_enabled, S::world_animals_key, S::world_animals_key_mode);
        push_bind("##tools_key", "Tools", S::world_tools_enabled, S::world_tools_key, S::world_tools_key_mode);
        push_bind("##crates_key", "Crates", S::world_crates_enabled, S::world_crates_key, S::world_crates_key_mode);
        push_bind("##keycards_key", "Keycards", S::world_keycards_enabled, S::world_keycards_key, S::world_keycards_key_mode);
        push_bind("##geo_key", "World geo", S::world_geo_enabled, S::world_geo_key, S::world_geo_key_mode);
        if (!g_menuOpen && count == 0)
        {
            return;
        }
        ImFont* f = SelectedMenuFont();
        if (!f) f = g_fontSmall ? g_fontSmall : ImGui::GetFont();
        const float fontPx = OverlayFontPx();
        const float headerH = ImMax(23.0f, fontPx + 13.0f);
        const float rowH = ImMax(17.0f, fontPx + 7.0f);
        const float pad = 8.0f;
        const float gap = 12.0f;
        float longest = f->CalcTextSizeA(fontPx, FLT_MAX, 0.0f, "Keybinds").x;
        for (int i = 0; i < count; ++i)
        {
            const float nameW = f->CalcTextSizeA(fontPx, FLT_MAX, 0.0f, list[i].name).x;
            const float modeW = f->CalcTextSizeA(fontPx, FLT_MAX, 0.0f, list[i].mode_tag).x;
            longest = ImMax(longest, nameW + gap + modeW);
        }
        const float w = std::clamp(ceilf(longest + pad * 2.0f + 8.0f), 132.0f, 228.0f);
        const float totalH = headerH + (count > 0 ? (float)count * rowH + 7.0f : 0.0f);
        g_bindsSize = ImVec2(w, totalH);
        ImGuiIO& io = ImGui::GetIO();
        const ImVec2 mouse = io.MousePos;
        if (g_menuOpen)
        {
            const bool hovered = mouse.x >= g_bindsPos.x && mouse.x <= g_bindsPos.x + w &&
                mouse.y >= g_bindsPos.y && mouse.y <= g_bindsPos.y + totalH;
            const bool popup = ImGui::IsPopupOpen(nullptr, ImGuiPopupFlags_AnyPopup);
            if (!g_bindsDragging && ImGui::IsMouseClicked(0) && hovered && !popup &&
                !g_movementDragging && g_activeBindId == nullptr)
            {
                g_bindsDragging = true;
                g_bindsDragOff = mouse - g_bindsPos;
            }
            if (g_bindsDragging)
            {
                if (ImGui::IsMouseDown(0)) g_bindsPos = mouse - g_bindsDragOff;
                else g_bindsDragging = false;
            }
        }
        else g_bindsDragging = false;
        const ImVec2 mn = g_bindsPos;
        const ImVec2 mx = mn + ImVec2(w, totalH);
        if (g_menuGlow) DrawSoftWindowGlow(dl, mn, mx, 9.0f);
        dl->AddRectFilled(mn, mx, SurfaceU32(), 9.0f);
        DrawSoftSurfaceGradient(dl, mn, mx, false, 9.0f);
        dl->AddRect(mn, mx, BorderU32(), 9.0f);
        dl->AddRectFilled(mn + ImVec2(1.0f, 1.0f),
            ImVec2(mx.x - 1.0f, mn.y + headerH), ChromeU32(), 8.0f,
            ImDrawFlags_RoundCornersTop);
        dl->AddCircleFilled(mn + ImVec2(12.0f, headerH * 0.5f), 2.3f, AccentU32(), 12);
        DrawOutlinedText(dl, f, fontPx,
            ImVec2(mn.x + 19.0f, floorf(mn.y + (headerH - fontPx) * 0.5f)),
            TextU32(), IM_COL32(0, 0, 0, 150), "Keybinds");
        if (count > 0)
        {
            dl->AddLine(ImVec2(mn.x + 8.0f, mn.y + headerH),
                ImVec2(mx.x - 8.0f, mn.y + headerH), BorderU32());
            for (int i = 0; i < count; ++i)
            {
                const float y = mn.y + headerH + 3.0f + (float)i * rowH;
                const float textY = floorf(y + (rowH - fontPx) * 0.5f);
                const float tagW = f->CalcTextSizeA(fontPx, FLT_MAX, 0.0f,
                    list[i].mode_tag).x;
                const float tagX = mx.x - pad - tagW;
                dl->PushClipRect(ImVec2(mn.x + pad, y),
                    ImVec2(tagX - 5.0f, y + rowH), true);
                DrawOutlinedText(dl, f, fontPx, ImVec2(mn.x + pad, textY),
                    TextU32(), IM_COL32(0, 0, 0, 150), list[i].name);
                dl->PopClipRect();
                DrawOutlinedText(dl, f, fontPx, ImVec2(tagX, textY),
                    AccentU32(), IM_COL32(0, 0, 0, 150), list[i].mode_tag);
            }
        }
    }
    inline void RenderMovement(ImDrawList* dl, int width, int height)
    {
        dl = ImGui::GetForegroundDrawList();
        (void)width;
        (void)height;
        if (!g_movement)
        {
            return;
        }
        if (!g_movementVelocityOpt && !g_movementGraphOpt && !g_movementKeysOpt)
        {
            return;
        }
        ImGuiIO& io = ImGui::GetIO();
        bool typing = io.WantTextInput;
        bool w_down = !typing && ((GetAsyncKeyState('W') & 0x8000) != 0);
        bool a_down = !typing && ((GetAsyncKeyState('A') & 0x8000) != 0);
        bool s_down = !typing && ((GetAsyncKeyState('S') & 0x8000) != 0);
        bool d_down = !typing && ((GetAsyncKeyState('D') & 0x8000) != 0);
        bool space_down = !typing && ((GetAsyncKeyState(VK_SPACE) & 0x8000) != 0);
        float curTime = (float)ImGui::GetTime();
        static bool s_havePrev = false;
        static float s_prevSpeed = 0.0f;
        float disp_speed = 0.0f;
        if (g_localSpeed >= 0.0f && std::isfinite(g_localSpeed))
        {
            float sp = g_localSpeed;
            if (s_havePrev && sp > s_prevSpeed + 4000.0f)
                sp = s_prevSpeed;
            s_prevSpeed = sp;
            s_havePrev = true;
            disp_speed = sp;
        }
        else
        {
            s_havePrev = false;
            s_prevSpeed = 0.0f;
            disp_speed = 0.0f;
        }
        static float s_velHistory[120];
        static float s_graphInited = false;
        if (!s_graphInited)
        {
            for (int i = 0; i < 120; i++)
                s_velHistory[i] = 0.0f;
            s_graphInited = true;
        }
        static float s_lastScrollTime = 0.0f;
        if (curTime - s_lastScrollTime >= 0.025f)
        {
            s_lastScrollTime = curTime;
            for (int i = 0; i < 119; i++)
            {
                s_velHistory[i] = s_velHistory[i + 1];
            }
            s_velHistory[119] = disp_speed;
        }
        static float s_peak = 20.0f;
        {
            float inst_peak = 0.0f;
            for (int i = 0; i < 120; i++)
            {
                if (s_velHistory[i] > inst_peak) inst_peak = s_velHistory[i];
            }
            if (inst_peak > s_peak) s_peak = inst_peak;
            else s_peak += (inst_peak - s_peak) * 0.02f;
            if (s_peak < 20.0f) s_peak = 20.0f;
        }
        const float overlayPx = OverlayFontPx();
        float w = 190.0f;
        float hh = ImMax(22.0f, overlayPx + 12.0f);
        float pad_y = 6.0f;
        float body_h = pad_y;
        float vel_h = 16.0f;
        float graph_h = 56.0f;
        float keys_h = 22.0f + 4.0f + 22.0f + 4.0f + 16.0f;
        if (g_movementVelocityOpt)
        {
            body_h += vel_h;
            if (g_movementGraphOpt || g_movementKeysOpt)
            {
                body_h += 5.0f;
            }
        }
        if (g_movementGraphOpt)
        {
            body_h += graph_h;
            if (g_movementKeysOpt)
            {
                body_h += 6.0f;
            }
        }
        if (g_movementKeysOpt)
        {
            if (g_movementVelocityOpt || g_movementGraphOpt)
            {
                body_h += 7.0f;
            }
            body_h += keys_h;
        }
        body_h += pad_y;
        float total_h = hh + 2.0f + body_h;
        g_movementSize = ImVec2(w, total_h);
        ImVec2 m = io.MousePos;
        if (g_menuOpen)
        {
            bool mHov = (m.x >= g_movementPos.x && m.x <= g_movementPos.x + w && m.y >= g_movementPos.y && m.y <= g_movementPos.y + total_h);
            bool anyPop = ImGui::IsPopupOpen(nullptr, ImGuiPopupFlags_AnyPopup);
            bool overBinds = g_keybinds && (m.x >= g_bindsPos.x && m.x <= g_bindsPos.x + g_bindsSize.x && m.y >= g_bindsPos.y && m.y <= g_bindsPos.y + g_bindsSize.y);
            if (!g_movementDragging && ImGui::IsMouseClicked(0) && mHov && !anyPop && !overBinds && g_activeBindId == nullptr)
            {
                g_movementDragging = true;
                g_movementDragOff = ImVec2(m.x - g_movementPos.x, m.y - g_movementPos.y);
            }
            if (g_movementDragging)
            {
                if (ImGui::IsMouseDown(0))
                {
                    g_movementPos.x = m.x - g_movementDragOff.x;
                    g_movementPos.y = m.y - g_movementDragOff.y;
                }
                else
                {
                    g_movementDragging = false;
                }
            }
        }
        else
        {
            g_movementDragging = false;
        }
        if (g_menuGlow) DrawSoftWindowGlow(dl, g_movementPos,
            g_movementPos + ImVec2(w, total_h), 8.0f);
        ImVec2 h_min = g_movementPos;
        ImVec2 h_max = ImVec2(g_movementPos.x + w, g_movementPos.y + hh);
        DrawPixelBox(dl, h_min, h_max, CtrlBgU32(), BorderU32(), IM_COL32(0, 0, 0, 255));
        ImFont* f = SelectedMenuFont();
        if (!f) f = g_fontSmall ? g_fontSmall : ImGui::GetFont();
        ImVec2 title_sz = f->CalcTextSizeA(overlayPx, FLT_MAX, 0.0f, "movement");
        float tx = floorf(h_min.x + (w - title_sz.x) * 0.5f);
        float ty = floorf(h_min.y + (hh - title_sz.y) * 0.5f);
        DrawOutlinedText(dl, f, overlayPx, ImVec2(tx, ty), TextU32(), IM_COL32(0, 0, 0, 255), "movement");
        ImVec2 b_min = ImVec2(g_movementPos.x, g_movementPos.y + hh + 2.0f);
        ImVec2 b_max = ImVec2(g_movementPos.x + w, b_min.y + body_h);
        DrawPixelBox(dl, b_min, b_max, CtrlBgU32(), BorderU32(), IM_COL32(0, 0, 0, 255));
        float cur_y = b_min.y + pad_y;
        if (g_movementVelocityOpt)
        {
            float text_y = floorf(cur_y + 1.0f);
            DrawOutlinedText(dl, f, overlayPx, ImVec2(b_min.x + 10.0f, text_y), TextU32(), IM_COL32(0, 0, 0, 255), "Velocity");
            char sbuf[32];
            snprintf(sbuf, sizeof(sbuf), "%d", (int)(disp_speed + 0.5f));
            ImVec2 ssz = f->CalcTextSizeA(overlayPx, FLT_MAX, 0.0f, sbuf);
            ImU32 scol = (disp_speed >= 250.0f) ? AccentU32() : ((disp_speed > 10.0f) ? TextU32() : TextDimU32());
            DrawOutlinedText(dl, f, overlayPx, ImVec2(b_max.x - 10.0f - ssz.x, text_y), scol, IM_COL32(0, 0, 0, 255), sbuf);
            cur_y += vel_h;
            if (!g_movementGraphOpt && !g_movementKeysOpt)
            {
                float bar_x0 = b_min.x + 10.0f;
                float bar_x1 = b_max.x - 10.0f;
                float bar_y = cur_y + 1.0f;
                float bar_w = bar_x1 - bar_x0;
                dl->AddRectFilled(ImVec2(bar_x0, bar_y), ImVec2(bar_x1, bar_y + 2.0f), FrameU32());
                float ratio = disp_speed / s_peak;
                if (ratio < 0.0f) ratio = 0.0f;
                if (ratio > 1.0f) ratio = 1.0f;
                if (ratio > 0.0f)
                {
                    dl->AddRectFilled(ImVec2(bar_x0, bar_y), ImVec2(bar_x0 + bar_w * ratio, bar_y + 2.0f), AccentU32());
                }
                cur_y += 5.0f;
            }
            else if (g_movementGraphOpt)
            {
                cur_y += 5.0f;
            }
        }
        if (g_movementGraphOpt)
        {
            float gx0 = b_min.x + 10.0f;
            float gx1 = b_max.x - 10.0f;
            float gy0 = cur_y;
            float gy1 = cur_y + graph_h;
            float gw = gx1 - gx0;
            float gh = graph_h;
            dl->AddRectFilled(ImVec2(gx0, gy0), ImVec2(gx1, gy1), FrameU32());
            dl->AddRect(ImVec2(gx0, gy0), ImVec2(gx1, gy1), BorderU32(), 0.0f, 0, 1.0f);
            for (int i = 1; i <= 4; i++)
            {
                float tx_pos = floorf(gx0 + gw * ((float)i / 5.0f));
                dl->AddLine(ImVec2(tx_pos, gy1), ImVec2(tx_pos, gy1 - 3.0f), BorderU32());
                dl->AddLine(ImVec2(tx_pos, gy0), ImVec2(tx_pos, gy0 + 3.0f), BorderU32());
            }
            for (int i = 1; i <= 3; i++)
            {
                float ty_pos = floorf(gy0 + gh * ((float)i / 4.0f));
                dl->AddLine(ImVec2(gx0, ty_pos), ImVec2(gx0 + 3.0f, ty_pos), BorderU32());
                dl->AddLine(ImVec2(gx1, ty_pos), ImVec2(gx1 - 3.0f, ty_pos), BorderU32());
            }
            dl->AddLine(ImVec2(gx0 + 3.0f, gy0 + gh * 0.5f), ImVec2(gx1 - 3.0f, gy0 + gh * 0.5f), IM_COL32(70, 70, 70, 80));
            float max_v = s_peak;
            float min_v = 0.0f;
            float range = max_v - min_v;
            if (range < 1.0f) range = 1.0f;
            ImVec2 pts[120];
            for (int i = 0; i < 120; i++)
            {
                float px = gx0 + gw * ((float)i / 119.0f);
                float norm = (s_velHistory[i] - min_v) / range;
                if (norm < 0.0f) norm = 0.0f;
                if (norm > 1.0f) norm = 1.0f;
                float py = gy1 - 2.0f - norm * (gh - 4.0f);
                pts[i] = ImVec2(px, py);
            }
            ImU32 fill_col = IM_COL32(
                (int)(g_accent1.x * 255.0f),
                (int)(g_accent1.y * 255.0f),
                (int)(g_accent1.z * 255.0f),
                30
            );
            for (int i = 0; i < 119; i++)
            {
                ImVec2 p0 = pts[i];
                ImVec2 p1 = pts[i + 1];
                ImVec2 b0 = ImVec2(p0.x, gy1 - 1.0f);
                ImVec2 b1 = ImVec2(p1.x, gy1 - 1.0f);
                dl->AddQuadFilled(p0, p1, b1, b0, fill_col);
            }
            dl->AddPolyline(pts, 120, AccentU32(), 0, 1.5f);
            dl->AddCircleFilled(pts[119], 2.5f, IM_COL32(255, 255, 255, 255));
            dl->AddCircleFilled(pts[119], 1.5f, AccentU32());
            char max_lbl[16];
            snprintf(max_lbl, sizeof(max_lbl), "%d", (int)(max_v + 0.5f));
            DrawOutlinedText(dl, f, overlayPx, ImVec2(gx0 + 5.0f, gy0 + 3.0f), TextDimU32(), IM_COL32(0, 0, 0, 255), max_lbl);
            DrawOutlinedText(dl, f, overlayPx, ImVec2(gx0 + 5.0f, gy1 - 14.0f), TextDimU32(), IM_COL32(0, 0, 0, 255), "0");
            cur_y += gh;
        }
        if (g_movementKeysOpt)
        {
            if (g_movementVelocityOpt || g_movementGraphOpt)
            {
                cur_y += 4.0f;
                DrawGlowLine(dl, b_min.x + 8.0f, b_max.x - 8.0f, cur_y, AccentU32());
                cur_y += 5.0f;
            }
            auto draw_key_tile = [&](ImVec2 k0, ImVec2 k1, const char* lbl, bool down)
                {
                    ImU32 bg = down ? CtrlHovU32() : FrameU32();
                    ImU32 bor = down ? BorderHovU32() : BorderU32();
                    ImU32 col = down ? AccentU32() : TextDimU32();
                    dl->AddRectFilled(k0, k1, bg);
                    dl->AddRect(k0, k1, bor, 0.0f, 0, 1.0f);
                    if (down)
                    {
                        dl->AddRectFilled(ImVec2(k0.x + 1.0f, k0.y + 1.0f), ImVec2(k1.x - 1.0f, k0.y + 2.0f), AccentU32());
                    }
                    ImVec2 lsz = f->CalcTextSizeA(overlayPx, FLT_MAX, 0.0f, lbl);
                    float lx = floorf(k0.x + (k1.x - k0.x - lsz.x) * 0.5f);
                    float ly = floorf(k0.y + (k1.y - k0.y - lsz.y) * 0.5f);
                    DrawOutlinedText(dl, f, overlayPx, ImVec2(lx, ly), col, IM_COL32(0, 0, 0, 255), lbl);
                };
            float kw = 32.0f;
            float kh = 22.0f;
            float kgap = 4.0f;
            float total_kw = kw * 3.0f + kgap * 2.0f;
            float start_kx = b_min.x + floorf((w - total_kw) * 0.5f);
            float w_x0 = start_kx + kw + kgap;
            float w_y0 = cur_y;
            draw_key_tile(ImVec2(w_x0, w_y0), ImVec2(w_x0 + kw, w_y0 + kh), "W", w_down);
            cur_y += kh + kgap;
            float a_x0 = start_kx;
            draw_key_tile(ImVec2(a_x0, cur_y), ImVec2(a_x0 + kw, cur_y + kh), "A", a_down);
            float s_x0 = start_kx + kw + kgap;
            draw_key_tile(ImVec2(s_x0, cur_y), ImVec2(s_x0 + kw, cur_y + kh), "S", s_down);
            float d_x0 = start_kx + (kw + kgap) * 2.0f;
            draw_key_tile(ImVec2(d_x0, cur_y), ImVec2(d_x0 + kw, cur_y + kh), "D", d_down);
            cur_y += kh + kgap;
            float sp_h = 16.0f;
            draw_key_tile(ImVec2(start_kx, cur_y), ImVec2(start_kx + total_kw, cur_y + sp_h), "SPACE", space_down);
        }
    }
    inline bool CopyTextToClipboard(const std::string& text)
    {
        if (text.empty())
            return false;
        HWND hwnd = Overlay::GetOverlayWindow();
        if (!hwnd)
            hwnd = GetForegroundWindow();
        if (!hwnd || !OpenClipboard(hwnd))
            return false;
        bool ok = false;
        EmptyClipboard();
        size_t bytes = text.size() + 1;
        HGLOBAL mem = GlobalAlloc(GMEM_MOVEABLE, bytes);
        if (mem)
        {
            void* dst = GlobalLock(mem);
            if (dst)
            {
                memcpy(dst, text.c_str(), bytes);
                GlobalUnlock(mem);
                ok = SetClipboardData(CF_TEXT, mem) != nullptr;
            }
            if (!ok)
                GlobalFree(mem);
        }
        CloseClipboard();
        return ok;
    }
    inline void RenderInternalDebug(ImDrawList* dl, int width, int height, float fps)
    {
        dl = ImGui::GetForegroundDrawList();
        (void)width;
        (void)height;
        if (!g_internalDebug)
        {
            return;
        }
        const float overlayPx = OverlayFontPx();
        float w = 352.0f;
        float hh = 24.0f;
        float row_h = ImMax(18.0f, overlayPx + 7.0f);
        float pad_y = 6.0f;
        struct DebugRow {
            std::string label;
            std::string val;
            ImU32 col;
        };
        std::vector<DebugRow> rows;
        rows.reserve(14);
        bool connected = thenwefuckin::g_proc && thenwefuckin::g_proc->connected();
        if (connected)
        {
            char b[64];
            snprintf(b, sizeof(b), "attached (PID %u)", (unsigned)thenwefuckin::g_proc->pid());
            rows.push_back({ "Process", b, IM_COL32(70, 220, 100, 255) });
            snprintf(b, sizeof(b), "0x%llX", (unsigned long long)thenwefuckin::g_proc->base());
            rows.push_back({ "Base", b, AccentU32() });
        }
        else
        {
            rows.push_back({ "Process", "waiting...", IM_COL32(230, 80, 80, 255) });
        }
        char bfps[64];
        snprintf(bfps, sizeof(bfps), "%.1f", (double)fps);
        rows.push_back({ "Overlay FPS", bfps, TextU32() });
        {
            char b[96];
            snprintf(b, sizeof(b), "r:%.2f pf:%.2f m:%.2f a:%.2f v:%.2f x:%.2f",
                g_dbgMsRefresh, g_dbgMsPf, g_dbgMsMenu, g_dbgMsAim, g_dbgMsVisual, g_dbgMsMisc);
            rows.push_back({ "Frame ms", b, TextU32() });
        }
        if (thenwefuckin::g_ctx.datamodel)
        {
            char b[64];
            snprintf(b, sizeof(b), "0x%llX", (unsigned long long)thenwefuckin::g_ctx.datamodel.addr);
            rows.push_back({ "DataModel", b, TextU32() });
        }
        else
        {
            rows.push_back({ "DataModel", "not resolved", TextDimU32() });
        }
        if (thenwefuckin::g_ctx.players)
        {
            char b[64];
            std::string sname = thenwefuckin::g_ctx.players.name();
            size_t count = thenwefuckin::g_ctx.player_list().size();
            snprintf(b, sizeof(b), "%zu [%s]", count, sname.c_str());
            rows.push_back({ "Players", b, TextU32() });
        }
        else
        {
            rows.push_back({ "Players", "none", TextDimU32() });
        }
        if (thenwefuckin::g_ctx.local_player)
        {
            char b[64];
            std::string lpName = thenwefuckin::g_ctx.local_player.name();
            snprintf(b, sizeof(b), "%s", lpName.empty() ? "valid" : lpName.c_str());
            rows.push_back({ "LocalPlayer", b, AccentU32() });
        }
        else
        {
            rows.push_back({ "LocalPlayer", "none", TextDimU32() });
        }
        if (thenwefuckin::g_ctx.local_root)
        {
            char b[64];
            thenwefuckin::math::vec3 pos = thenwefuckin::g_ctx.local_pos;
            snprintf(b, sizeof(b), "%.0f, %.0f, %.0f", pos.x, pos.y, pos.z);
            rows.push_back({ "LocalPos", b, TextU32() });
            float sp = g_localSpeed >= 0.0f ? g_localSpeed : 0.0f;
            snprintf(b, sizeof(b), "%.1f studs/s", sp);
            rows.push_back({ "Speed", b, AccentU32() });
        }
        else
        {
            rows.push_back({ "LocalRoot", "none", TextDimU32() });
        }
        if (thenwefuckin::g_ctx.camera)
        {
            char b[64];
            snprintf(b, sizeof(b), "0x%llX", (unsigned long long)thenwefuckin::g_ctx.camera.addr);
            rows.push_back({ "Camera", b, TextU32() });
            if (S::freecam_enabled && thenwefuckin::g_proc && thenwefuckin::g_proc->connected())
            {
                int camType = Offsets::Camera::CameraType ? thenwefuckin::g_proc->read<int>(
                    thenwefuckin::g_ctx.camera.addr + Offsets::Camera::CameraType) : -1;
                uintptr_t subj = thenwefuckin::g_proc->read<uintptr_t>(
                    thenwefuckin::g_ctx.camera.addr + Offsets::Camera::CameraSubject);
                snprintf(b, sizeof(b), "%d%s", camType, camType == 6 ? " (scriptable)" : " (!!)");
                rows.push_back({ "FCamType", b, camType == 6 ? IM_COL32(70, 220, 100, 255) : IM_COL32(230, 80, 80, 255) });
                snprintf(b, sizeof(b), subj == 0 ? "0 (detached)" : "0x%llX (!!)", (unsigned long long)subj);
                rows.push_back({ "FCamSubj", b, subj == 0 ? IM_COL32(70, 220, 100, 255) : IM_COL32(230, 80, 80, 255) });
            }
        }
        char brdy[64];
        snprintf(brdy, sizeof(brdy), "%s", thenwefuckin::g_ctx.ready ? "ready" : "not ready");
        rows.push_back({ "SDK Cache", brdy, thenwefuckin::g_ctx.ready ? IM_COL32(70, 220, 100, 255) : IM_COL32(230, 80, 80, 255) });
        if (PfCache::workspacePlayersAddr)
        {
            char bpf[96];
            snprintf(bpf, sizeof(bpf), "%zu players (%s)", PfCache::players.size(), PfCache::dbg.failStage);
            rows.push_back({ "PF Cache", bpf, TextU32() });
        }
        if (thenwefuckin::g_ctx.local_player)
        {
            char buid[64];
            int64_t luid = thenwefuckin::g_proc && thenwefuckin::g_proc->connected()
                ? thenwefuckin::g_proc->read<int64_t>(thenwefuckin::g_ctx.local_player.addr + Offsets::Player::UserId)
                : 0;
            snprintf(buid, sizeof(buid), "%lld", (long long)luid);
            rows.push_back({ "LocalUID", buid, luid > 0 ? AccentU32() : IM_COL32(230, 80, 80, 255) });
        }
        float body_h = pad_y * 2.0f + (float)rows.size() * row_h + 42.0f;
        float total_h = hh + 2.0f + body_h;
        g_debugSize = ImVec2(w, total_h);
        ImGuiIO& io = ImGui::GetIO();
        ImVec2 m = io.MousePos;
        if (g_menuOpen)
        {
            bool bHov = (m.x >= g_debugPos.x && m.x <= g_debugPos.x + w && m.y >= g_debugPos.y && m.y <= g_debugPos.y + total_h);
            bool anyPop = ImGui::IsPopupOpen(nullptr, ImGuiPopupFlags_AnyPopup);
            bool overBinds = g_keybinds && (m.x >= g_bindsPos.x && m.x <= g_bindsPos.x + g_bindsSize.x && m.y >= g_bindsPos.y && m.y <= g_bindsPos.y + g_bindsSize.y);
            bool overMove = g_movement && (m.x >= g_movementPos.x && m.x <= g_movementPos.x + g_movementSize.x && m.y >= g_movementPos.y && m.y <= g_movementPos.y + g_movementSize.y);
            if (!g_debugDragging && ImGui::IsMouseClicked(0) && bHov && !anyPop && !overBinds && !overMove && g_activeBindId == nullptr)
            {
                g_debugDragging = true;
                g_debugDragOff = ImVec2(m.x - g_debugPos.x, m.y - g_debugPos.y);
            }
            if (g_debugDragging)
            {
                if (ImGui::IsMouseDown(0))
                {
                    g_debugPos.x = m.x - g_debugDragOff.x;
                    g_debugPos.y = m.y - g_debugDragOff.y;
                }
                else
                {
                    g_debugDragging = false;
                }
            }
        }
        else
        {
            g_debugDragging = false;
        }
        if (g_menuGlow) DrawSoftWindowGlow(dl, g_debugPos,
            g_debugPos + ImVec2(w, total_h), 8.0f);
        ImVec2 h_min = g_debugPos;
        ImVec2 h_max = ImVec2(g_debugPos.x + w, g_debugPos.y + hh);
        DrawPixelBox(dl, h_min, h_max, CtrlBgU32(), BorderU32(), IM_COL32(0, 0, 0, 255));
        ImFont* f = SelectedMenuFont();
        if (!f) f = g_fontSmall ? g_fontSmall : ImGui::GetFont();
        ImVec2 title_sz = f->CalcTextSizeA(overlayPx, FLT_MAX, 0.0f, "logs");
        float tx = floorf(h_min.x + (w - title_sz.x) * 0.5f);
        float ty = floorf(h_min.y + (hh - title_sz.y) * 0.5f);
        DrawOutlinedText(dl, f, overlayPx, ImVec2(tx, ty), TextU32(), IM_COL32(0, 0, 0, 255), "logs");
        ImVec2 b_min = ImVec2(g_debugPos.x, g_debugPos.y + hh + 2.0f);
        ImVec2 b_max = ImVec2(g_debugPos.x + w, b_min.y + body_h);
        DrawPixelBox(dl, b_min, b_max, CtrlBgU32(), BorderU32(), IM_COL32(0, 0, 0, 255));
        for (size_t i = 0; i < rows.size(); i++)
        {
            float ry = b_min.y + pad_y + (float)i * row_h;
            const float debugTextPx = overlayPx;
            float text_y = floorf(ry + (row_h - debugTextPx) * 0.5f);
            const float labelLeft = floorf(b_min.x + 9.0f);
            const float valueLeft = floorf(b_min.x + w * 0.39f);
            dl->PushClipRect(ImVec2(labelLeft, ry), ImVec2(valueLeft - 8.0f, ry + row_h), true);
            DrawOutlinedText(dl, f, debugTextPx, ImVec2(labelLeft, text_y), TextDimU32(),
                IM_COL32(0, 0, 0, 255), rows[i].label.c_str());
            dl->PopClipRect();
            const ImVec2 val_sz = f->CalcTextSizeA(debugTextPx, FLT_MAX, 0.0f, rows[i].val.c_str());
            const float val_x = ImMax(valueLeft, floorf(b_max.x - 9.0f - val_sz.x));
            dl->PushClipRect(ImVec2(valueLeft, ry), ImVec2(b_max.x - 8.0f, ry + row_h), true);
            DrawOutlinedText(dl, f, debugTextPx, ImVec2(val_x, text_y), rows[i].col,
                IM_COL32(0, 0, 0, 255), rows[i].val.c_str());
            dl->PopClipRect();
        }
        {
            float by = b_min.y + pad_y + (float)rows.size() * row_h + 3.0f;
            bool copy_hov = false;
            bool copy_click = g_menuOpen && DrawButton(dl, ImVec2(b_min.x + 8.0f, by), w - 16.0f, 22.0f, "Copy logs", f, overlayPx, &copy_hov);
            static double s_copyMsgUntil = 0.0;
            if (copy_click)
            {
                std::string txt;
                txt.reserve(4096);
                for (auto& r : rows)
                {
                    txt += r.label;
                    txt += ": ";
                    txt += r.val;
                    txt += "\r\n";
                }
                {
                    std::lock_guard<std::mutex> lk(Logger::mtx);
                    for (auto& l : Logger::recent)
                    {
                        txt += l;
                        txt += "\r\n";
                    }
                }
                if (CopyTextToClipboard(txt))
                    s_copyMsgUntil = ImGui::GetTime() + 1.5;
            }
            if (ImGui::GetTime() < s_copyMsgUntil)
                DrawOutlinedText(dl, f, overlayPx, ImVec2(floorf(b_min.x + 8.0f), floorf(by + 23.0f)), IM_COL32(70, 220, 100, 255), IM_COL32(0, 0, 0, 255), "copied!");
        }
    }
    inline bool RenderNavBar(ImDrawList* dl, int width, int height)
    {

        RenderCustomCrosshair(dl);
        dl = ImGui::GetForegroundDrawList();
        UpdateThemeFromMask();
        ApplySharedImGuiStyle();
        g_navBarHov = false;
        if (g_navHidden) return false;
        ImVec2 barMin, barMax;
        CalcNavBarRect(width, height, barMin, barMax);
        if (g_menuGlow) DrawSoftWindowGlow(dl, barMin, barMax, 12.0f);
        dl->AddRectFilled(barMin, barMax, SurfaceU32(), 12.0f);
        dl->AddRect(barMin, barMax, BorderU32(), 12.0f);
        const char* tips[6] = { "Main Menu", "Player List", "Explorer", "Theme", "ESP Preview", "Lua Editor" };
        bool* windows[6] = { &g_menuOpen, &g_playersOpen, &g_explorerOpen, &g_themeOpen, &g_playerPreviewOpen, &g_luaOpen };
        const ImVec2 m = ImGui::GetIO().MousePos;
        const float tileY = barMin.y + NavPad();
        for (int i = 0; i < 6; ++i)
        {
            const float tile = NavTile();
            const float tx = barMin.x + NavPad() + (float)i * (tile + NavGap());


            const ImVec2 tileMin(tx, tileY);
            const ImVec2 tileMax(tx + tile, tileY + tile);
            const bool hov = m.x >= tileMin.x && m.x <= tileMax.x &&
                m.y >= tileMin.y && m.y <= tileMax.y && !IsModalActive();
            bool active = *windows[i];
            if (hov)
            {
                g_navBarHov = true;
                ImGui::SetMouseCursor(ImGuiMouseCursor_Hand);
                ImGui::SetTooltip("%s", tips[i]);
                if (ImGui::IsMouseClicked(0))
                {
                    UiClick();
                    if (i == 0 && g_menuOpen)
                    {
                        g_menuOpen = false;
                        g_playersOpen = false;
                        g_explorerOpen = false;
                        g_settingsOpen = false;
                        g_themeOpen = false;
                        g_playerPreviewOpen = false;
                        g_luaOpen = false;
                    }
                    else
                    {
                        *windows[i] = !*windows[i];
                        if (i == 0 && g_menuOpen) g_activeTab = 0;
                    }
                    active = *windows[i];
                }
            }
            if (hov || active)
                dl->AddRectFilled(ImVec2(tx + 1.0f, tileY + 1.0f), ImVec2(tx + tile - 1.0f, tileY + tile - 1.0f),
                    active ? AccentAlphaU32(26) : CtrlHovU32(), 7.0f);
            DrawDockGlyph(dl, i >= 3 ? i + 1 : i, ImVec2(tx + tile * 0.5f, tileY + tile * 0.48f), active ? AccentU32() : hov ? TextU32() : TextDimU32());
            if (active)
                dl->AddCircleFilled(ImVec2(tx + tile * 0.5f, tileY + tile + 2.0f), 2.0f, AccentU32(), 16);
        }
        return g_navBarHov;
    }

    inline void RefreshConfigList();
    inline bool SaveConfig(const char* name);
    inline bool LoadConfig(const char* name);
    inline bool DeleteConfigFile(const char* name);
    inline bool ExportConfig(const char* name);
    inline bool ImportConfig();
    extern std::vector<std::string> g_configFiles;
    extern int g_configSelectedIdx;

    // Defaults based on the supplied ESP preset. Explicit config loads take priority.
    inline void ApplyEspPresetDefaults()
    {
        V::esp_style.enabled = true;
        V::esp_style.name_text_case = 0;
        V::esp_style.name_font_size = 10.0f;
        V::esp_style.distance_font_size = 9.0f;
        V::esp_style.tool_font_size = 9.0f;
        V::esp_style.team_font_size = 9.0f;
        V::esp_style.health_font_size = 9.0f;
        V::esp_style.box_fill_grad = true;
        // esp_style_box_fill_grad_top
        V::esp_style.box_fill_grad_top[0] = 1.0f;
        V::esp_style.box_fill_grad_top[1] = 0.519379854f;
        V::esp_style.box_fill_grad_top[2] = 0.75599283f;
        V::esp_style.box_fill_grad_top[3] = 0.25f;
        // esp_style_box_fill_grad_bottom
        V::esp_style.box_fill_grad_bottom[0] = 0.0f;
        V::esp_style.box_fill_grad_bottom[1] = 0.0f;
        V::esp_style.box_fill_grad_bottom[2] = 0.0f;
        V::esp_style.box_fill_grad_bottom[3] = 0.25f;
        V::esp_style.corner_gradient = false;
        // esp_style_corner_gradient_end
        V::esp_style.corner_gradient_end[0] = 0.300000012f;
        V::esp_style.corner_gradient_end[1] = 0.75f;
        V::esp_style.corner_gradient_end[2] = 1.0f;
        V::esp_style.corner_gradient_end[3] = 1.0f;
        V::esp_style.corner_glow = false;
        V::esp_style.corner_glow_size = 4.0f;
        // esp_style_corner_glow_color
        V::esp_style.corner_glow_color[0] = 1.0f;
        V::esp_style.corner_glow_color[1] = 0.239999995f;
        V::esp_style.corner_glow_color[2] = 0.639999986f;
        V::esp_style.corner_glow_color[3] = 0.550000012f;
        V::esp_style.text_deco[0] = 0;
        V::esp_style.text_deco[1] = 0;
        V::esp_style.text_deco[2] = 0;
        V::esp_style.text_deco[3] = 0;
        V::esp_style.text_deco[4] = 0;
        V::esp_style.text_deco[5] = 0;
        V::esp_style.text_deco[6] = 0;
        V::esp_style.text_deco[7] = 0;
        V::esp_style.text_deco[8] = 0;
        V::esp_style.box_gradient_animated = false;
        V::esp_style.box_gradient_speed = 1.0f;
        V::esp_style.box_gradient = true;
        V::esp_style.box_gradient_angle = 72.0f;
        // esp_style_box_gradient_end
        V::esp_style.box_gradient_end[0] = 0.279153556f;
        V::esp_style.box_gradient_end[1] = 0.0403821841f;
        V::esp_style.box_gradient_end[2] = 0.325581372f;
        V::esp_style.box_gradient_end[3] = 1.0f;
        V::esp_style.box_line_thickness = 1.0f;
        V::esp_style.box_corner_length = 0.25f;
        V::esp_style.box_glow = false;
        V::esp_style.box_glow_size = 4.0f;
        V::esp_style.avatar_enabled = false;
        V::esp_style.avatar_size = 33.0f;
        V::esp_style.avatar_glow = true;
        V::esp_style.avatar_glow_size = 6.79268312f;
        // esp_style_avatar_glow_color
        V::esp_style.avatar_glow_color[0] = 1.0f;
        V::esp_style.avatar_glow_color[1] = 0.403100789f;
        V::esp_style.avatar_glow_color[2] = 0.717258453f;
        V::esp_style.avatar_glow_color[3] = 0.550000012f;
        V::esp_style.avatar_outline = true;
        // esp_style_avatar_outline_color
        V::esp_style.avatar_outline_color[0] = 0.958896101f;
        V::esp_style.avatar_outline_color[1] = 0.41085273f;
        V::esp_style.avatar_outline_color[2] = 1.0f;
        V::esp_style.avatar_outline_color[3] = 0.627906978f;
        // esp_style_avatar_bg_color
        V::esp_style.avatar_bg_color[0] = 0.217054248f;
        V::esp_style.avatar_bg_color[1] = 0.217054248f;
        V::esp_style.avatar_bg_color[2] = 0.217054248f;
        V::esp_style.avatar_bg_color[3] = 1.0f;
        V::esp_style.player_list_avatars = false;
        thenwefuckin::visual::players::role_style::only_priority = false;
        thenwefuckin::visual::players::role_style::only_whitelist = false;
        g_playersOnlyPriority = false;
        g_playersOnlyWhitelist = false;
        thenwefuckin::visual::players::role_style::team_color_enabled = false;
        thenwefuckin::visual::players::role_style::show_team_text = false;
        thenwefuckin::visual::players::role_style::font_size[0] = 9.0f;
        thenwefuckin::visual::players::role_style::text_position[0] = 2;
        thenwefuckin::visual::players::role_style::font_size[1] = 9.0f;
        thenwefuckin::visual::players::role_style::text_position[1] = 2;
        thenwefuckin::visual::players::role_style::font_size[2] = 9.0f;
        thenwefuckin::visual::players::role_style::text_position[2] = 2;
        thenwefuckin::visual::players::role_style::font_size[3] = 9.0f;
        thenwefuckin::visual::players::role_style::text_position[3] = 3;
        // role_team_color
        thenwefuckin::visual::players::role_style::team_color[0] = 1.0f;
        thenwefuckin::visual::players::role_style::team_color[1] = 1.0f;
        thenwefuckin::visual::players::role_style::team_color[2] = 1.0f;
        thenwefuckin::visual::players::role_style::team_color[3] = 1.0f;
        // role_friend_color
        thenwefuckin::visual::players::role_style::friend_color[0] = 0.25f;
        thenwefuckin::visual::players::role_style::friend_color[1] = 1.0f;
        thenwefuckin::visual::players::role_style::friend_color[2] = 0.419999987f;
        thenwefuckin::visual::players::role_style::friend_color[3] = 1.0f;
        thenwefuckin::visual::players::role_style::show_priority_text = false;
        thenwefuckin::visual::players::role_style::priority_override = false;
        // role_priority_color
        thenwefuckin::visual::players::role_style::priority_color[0] = 1.0f;
        thenwefuckin::visual::players::role_style::priority_color[1] = 0.720000029f;
        thenwefuckin::visual::players::role_style::priority_color[2] = 0.180000007f;
        thenwefuckin::visual::players::role_style::priority_color[3] = 1.0f;
        thenwefuckin::visual::players::role_style::show_whitelist_text = true;
        thenwefuckin::visual::players::role_style::whitelist_override = false;
        // role_whitelist_color
        thenwefuckin::visual::players::role_style::whitelist_color[0] = 0.300000012f;
        thenwefuckin::visual::players::role_style::whitelist_color[1] = 0.949999988f;
        thenwefuckin::visual::players::role_style::whitelist_color[2] = 0.720000029f;
        thenwefuckin::visual::players::role_style::whitelist_color[3] = 1.0f;
        // esp_style_box_glow_color
        V::esp_style.box_glow_color[0] = 1.0f;
        V::esp_style.box_glow_color[1] = 0.239999995f;
        V::esp_style.box_glow_color[2] = 0.639999986f;
        V::esp_style.box_glow_color[3] = 0.550000012f;
        V::esp_style.chams = false;
        V::esp_style.chams_fill = true;
        // esp_style_chams_color
        V::esp_style.chams_color[0] = 0.992248058f;
        V::esp_style.chams_color[1] = 0.584580302f;
        V::esp_style.chams_color[2] = 0.785278261f;
        V::esp_style.chams_color[3] = 1.0f;
        // esp_style_chams_fill_color
        V::esp_style.chams_fill_color[0] = 0.674418569f;
        V::esp_style.chams_fill_color[1] = 0.355507463f;
        V::esp_style.chams_fill_color[2] = 0.512509882f;
        V::esp_style.chams_fill_color[3] = 0.821705461f;
        V::esp_style.chams_mode = 2;
        V::esp_style.chams_thickness = 0.5f;
        V::esp_style.chams_glow = true;
        V::esp_style.chams_glow_size = 5.96341467f;
        V::esp_style.skeleton_thickness = 0.975609779f;
        V::esp_style.skeleton_outline_thickness = 2.52032518f;
        V::esp_style.health_position = 1;
        V::esp_style.text_position[0] = 0;
        V::esp_style.text_position[1] = 3;
        V::esp_style.text_position[2] = 3;
        V::esp_style.text_position[3] = 2;
        V::esp_style.skeleton_glow = false;
        V::esp_style.skeleton_glow_size = 4.0f;
        // esp_style_skeleton_glow_color
        V::esp_style.skeleton_glow_color[0] = 1.0f;
        V::esp_style.skeleton_glow_color[1] = 0.349999994f;
        V::esp_style.skeleton_glow_color[2] = 0.670000017f;
        V::esp_style.skeleton_glow_color[3] = 0.449999988f;
        V::esp_style.health_thickness = 2.0f;
        V::esp_style.health_hide_max = true;
        V::esp_style.health_next_to_name = false;
        V::esp_style.health_name_dynamic_color = true;
        V::esp_style.health_name_show_heart = true;
        // esp_style_health_heart_color
        V::esp_style.health_heart_color[0] = 1.0f;
        V::esp_style.health_heart_color[1] = 0.612403095f;
        V::esp_style.health_heart_color[2] = 0.954930782f;
        V::esp_style.health_heart_color[3] = 1.0f;
        V::esp_style.health_glow_match_bar = true;
        V::esp_style.headdot_style = 0;
        V::esp_style.headdot_glow = true;
        V::esp_style.headdot_glow_size = 4.97967482f;
        V::esp_style.health_glow = true;
        V::esp_style.health_glow_size = 4.0f;
        // esp_style_health_glow_color
        V::esp_style.health_glow_color[0] = 0.200000003f;
        V::esp_style.health_glow_color[1] = 1.0f;
        V::esp_style.health_glow_color[2] = 0.300000012f;
        V::esp_style.health_glow_color[3] = 0.600000024f;
        V::esp_style.dist_on[0] = false;
        V::esp_style.dist_max[0] = 500.0f;
        V::esp_style.dist_on[1] = false;
        V::esp_style.dist_max[1] = 500.0f;
        V::esp_style.dist_on[2] = false;
        V::esp_style.dist_max[2] = 500.0f;
        V::esp_style.dist_on[3] = false;
        V::esp_style.dist_max[3] = 500.0f;
        V::esp_style.dist_on[4] = false;
        V::esp_style.dist_max[4] = 500.0f;
        V::esp_style.dist_on[5] = false;
        V::esp_style.dist_max[5] = 500.0f;
        V::esp_style.dist_on[6] = false;
        V::esp_style.dist_max[6] = 500.0f;
        V::esp_style.dist_on[7] = false;
        V::esp_style.dist_max[7] = 500.0f;
        V::esp_style.dist_on[8] = false;
        V::esp_style.dist_max[8] = 500.0f;
        V::esp_style.dist_on[9] = false;
        V::esp_style.dist_max[9] = 500.0f;
        V::esp_style.text_el[0].tcase = 1;
        V::esp_style.text_el[1].tcase = 1;
        V::esp_style.text_el[2].tcase = 1;
        V::esp_style.text_el[3].tcase = 1;
        V::esp_style.text_el[4].tcase = 1;
        V::esp_style.text_el[5].tcase = 1;
        V::esp_style.text_el[6].tcase = 1;
        V::esp_style.text_el[7].tcase = 1;
        V::esp_style.text_el[8].tcase = 0;
        V::esp_style.text_gradient = false;
        V::esp_style.text_el[0].font = 2;
        V::esp_style.text_el[0].gradient = true;
        // esp_style_text_el0_end
        V::esp_style.text_el[0].color_end[0] = 1.0f;
        V::esp_style.text_el[0].color_end[1] = 0.604651153f;
        V::esp_style.text_el[0].color_end[2] = 0.799284399f;
        V::esp_style.text_el[0].color_end[3] = 1.0f;
        V::esp_style.text_el[0].animated = true;
        V::esp_style.text_el[0].speed = 3.1987803f;
        V::esp_style.text_el[0].background = false;
        // esp_style_text_el0_bg_color
        V::esp_style.text_el[0].background_color[0] = 0.0700000003f;
        V::esp_style.text_el[0].background_color[1] = 0.0549999997f;
        V::esp_style.text_el[0].background_color[2] = 0.0900000036f;
        V::esp_style.text_el[0].background_color[3] = 0.790000021f;
        V::esp_style.text_el[0].background_glow = false;
        // esp_style_text_el0_bg_glow_color
        V::esp_style.text_el[0].background_glow_color[0] = 1.0f;
        V::esp_style.text_el[0].background_glow_color[1] = 0.379999995f;
        V::esp_style.text_el[0].background_glow_color[2] = 0.649999976f;
        V::esp_style.text_el[0].background_glow_color[3] = 0.550000012f;
        V::esp_style.text_el[0].background_glow_size = 4.0f;
        V::esp_style.text_el[1].font = 0;
        V::esp_style.text_el[1].gradient = false;
        // esp_style_text_el1_end
        V::esp_style.text_el[1].color_end[0] = 1.0f;
        V::esp_style.text_el[1].color_end[1] = 0.349999994f;
        V::esp_style.text_el[1].color_end[2] = 0.670000017f;
        V::esp_style.text_el[1].color_end[3] = 1.0f;
        V::esp_style.text_el[1].animated = false;
        V::esp_style.text_el[1].speed = 1.0f;
        V::esp_style.text_el[1].background = false;
        // esp_style_text_el1_bg_color
        V::esp_style.text_el[1].background_color[0] = 0.0700000003f;
        V::esp_style.text_el[1].background_color[1] = 0.0549999997f;
        V::esp_style.text_el[1].background_color[2] = 0.0900000036f;
        V::esp_style.text_el[1].background_color[3] = 0.790000021f;
        V::esp_style.text_el[1].background_glow = false;
        // esp_style_text_el1_bg_glow_color
        V::esp_style.text_el[1].background_glow_color[0] = 1.0f;
        V::esp_style.text_el[1].background_glow_color[1] = 0.379999995f;
        V::esp_style.text_el[1].background_glow_color[2] = 0.649999976f;
        V::esp_style.text_el[1].background_glow_color[3] = 0.550000012f;
        V::esp_style.text_el[1].background_glow_size = 4.0f;
        V::esp_style.text_el[2].font = 0;
        V::esp_style.text_el[2].gradient = false;
        // esp_style_text_el2_end
        V::esp_style.text_el[2].color_end[0] = 1.0f;
        V::esp_style.text_el[2].color_end[1] = 0.349999994f;
        V::esp_style.text_el[2].color_end[2] = 0.670000017f;
        V::esp_style.text_el[2].color_end[3] = 1.0f;
        V::esp_style.text_el[2].animated = false;
        V::esp_style.text_el[2].speed = 1.0f;
        V::esp_style.text_el[2].background = false;
        // esp_style_text_el2_bg_color
        V::esp_style.text_el[2].background_color[0] = 0.0700000003f;
        V::esp_style.text_el[2].background_color[1] = 0.0549999997f;
        V::esp_style.text_el[2].background_color[2] = 0.0900000036f;
        V::esp_style.text_el[2].background_color[3] = 0.790000021f;
        V::esp_style.text_el[2].background_glow = false;
        // esp_style_text_el2_bg_glow_color
        V::esp_style.text_el[2].background_glow_color[0] = 1.0f;
        V::esp_style.text_el[2].background_glow_color[1] = 0.379999995f;
        V::esp_style.text_el[2].background_glow_color[2] = 0.649999976f;
        V::esp_style.text_el[2].background_glow_color[3] = 0.550000012f;
        V::esp_style.text_el[2].background_glow_size = 4.0f;
        V::esp_style.text_el[3].font = 0;
        V::esp_style.text_el[3].gradient = false;
        // esp_style_text_el3_end
        V::esp_style.text_el[3].color_end[0] = 1.0f;
        V::esp_style.text_el[3].color_end[1] = 0.349999994f;
        V::esp_style.text_el[3].color_end[2] = 0.670000017f;
        V::esp_style.text_el[3].color_end[3] = 1.0f;
        V::esp_style.text_el[3].animated = false;
        V::esp_style.text_el[3].speed = 1.0f;
        V::esp_style.text_el[3].background = false;
        // esp_style_text_el3_bg_color
        V::esp_style.text_el[3].background_color[0] = 0.0700000003f;
        V::esp_style.text_el[3].background_color[1] = 0.0549999997f;
        V::esp_style.text_el[3].background_color[2] = 0.0900000036f;
        V::esp_style.text_el[3].background_color[3] = 0.790000021f;
        V::esp_style.text_el[3].background_glow = false;
        // esp_style_text_el3_bg_glow_color
        V::esp_style.text_el[3].background_glow_color[0] = 1.0f;
        V::esp_style.text_el[3].background_glow_color[1] = 0.379999995f;
        V::esp_style.text_el[3].background_glow_color[2] = 0.649999976f;
        V::esp_style.text_el[3].background_glow_color[3] = 0.550000012f;
        V::esp_style.text_el[3].background_glow_size = 4.0f;
        V::esp_style.text_el[4].font = 0;
        V::esp_style.text_el[4].gradient = false;
        // esp_style_text_el4_end
        V::esp_style.text_el[4].color_end[0] = 1.0f;
        V::esp_style.text_el[4].color_end[1] = 0.349999994f;
        V::esp_style.text_el[4].color_end[2] = 0.670000017f;
        V::esp_style.text_el[4].color_end[3] = 1.0f;
        V::esp_style.text_el[4].animated = false;
        V::esp_style.text_el[4].speed = 1.0f;
        V::esp_style.text_el[4].background = false;
        // esp_style_text_el4_bg_color
        V::esp_style.text_el[4].background_color[0] = 0.0700000003f;
        V::esp_style.text_el[4].background_color[1] = 0.0549999997f;
        V::esp_style.text_el[4].background_color[2] = 0.0900000036f;
        V::esp_style.text_el[4].background_color[3] = 0.790000021f;
        V::esp_style.text_el[4].background_glow = false;
        // esp_style_text_el4_bg_glow_color
        V::esp_style.text_el[4].background_glow_color[0] = 1.0f;
        V::esp_style.text_el[4].background_glow_color[1] = 0.379999995f;
        V::esp_style.text_el[4].background_glow_color[2] = 0.649999976f;
        V::esp_style.text_el[4].background_glow_color[3] = 0.550000012f;
        V::esp_style.text_el[4].background_glow_size = 4.0f;
        V::esp_style.text_el[5].font = 0;
        V::esp_style.text_el[5].gradient = false;
        // esp_style_text_el5_end
        V::esp_style.text_el[5].color_end[0] = 1.0f;
        V::esp_style.text_el[5].color_end[1] = 0.349999994f;
        V::esp_style.text_el[5].color_end[2] = 0.670000017f;
        V::esp_style.text_el[5].color_end[3] = 1.0f;
        V::esp_style.text_el[5].animated = false;
        V::esp_style.text_el[5].speed = 1.0f;
        V::esp_style.text_el[5].background = false;
        // esp_style_text_el5_bg_color
        V::esp_style.text_el[5].background_color[0] = 0.0700000003f;
        V::esp_style.text_el[5].background_color[1] = 0.0549999997f;
        V::esp_style.text_el[5].background_color[2] = 0.0900000036f;
        V::esp_style.text_el[5].background_color[3] = 0.790000021f;
        V::esp_style.text_el[5].background_glow = false;
        // esp_style_text_el5_bg_glow_color
        V::esp_style.text_el[5].background_glow_color[0] = 1.0f;
        V::esp_style.text_el[5].background_glow_color[1] = 0.379999995f;
        V::esp_style.text_el[5].background_glow_color[2] = 0.649999976f;
        V::esp_style.text_el[5].background_glow_color[3] = 0.550000012f;
        V::esp_style.text_el[5].background_glow_size = 4.0f;
        V::esp_style.text_el[6].font = 0;
        V::esp_style.text_el[6].gradient = false;
        // esp_style_text_el6_end
        V::esp_style.text_el[6].color_end[0] = 1.0f;
        V::esp_style.text_el[6].color_end[1] = 0.349999994f;
        V::esp_style.text_el[6].color_end[2] = 0.670000017f;
        V::esp_style.text_el[6].color_end[3] = 1.0f;
        V::esp_style.text_el[6].animated = false;
        V::esp_style.text_el[6].speed = 1.0f;
        V::esp_style.text_el[6].background = false;
        // esp_style_text_el6_bg_color
        V::esp_style.text_el[6].background_color[0] = 0.0700000003f;
        V::esp_style.text_el[6].background_color[1] = 0.0549999997f;
        V::esp_style.text_el[6].background_color[2] = 0.0900000036f;
        V::esp_style.text_el[6].background_color[3] = 0.790000021f;
        V::esp_style.text_el[6].background_glow = false;
        // esp_style_text_el6_bg_glow_color
        V::esp_style.text_el[6].background_glow_color[0] = 1.0f;
        V::esp_style.text_el[6].background_glow_color[1] = 0.379999995f;
        V::esp_style.text_el[6].background_glow_color[2] = 0.649999976f;
        V::esp_style.text_el[6].background_glow_color[3] = 0.550000012f;
        V::esp_style.text_el[6].background_glow_size = 4.0f;
        V::esp_style.text_el[7].font = 0;
        V::esp_style.text_el[7].gradient = false;
        // esp_style_text_el7_end
        V::esp_style.text_el[7].color_end[0] = 1.0f;
        V::esp_style.text_el[7].color_end[1] = 0.349999994f;
        V::esp_style.text_el[7].color_end[2] = 0.670000017f;
        V::esp_style.text_el[7].color_end[3] = 1.0f;
        V::esp_style.text_el[7].animated = false;
        V::esp_style.text_el[7].speed = 1.0f;
        V::esp_style.text_el[7].background = false;
        // esp_style_text_el7_bg_color
        V::esp_style.text_el[7].background_color[0] = 0.0700000003f;
        V::esp_style.text_el[7].background_color[1] = 0.0549999997f;
        V::esp_style.text_el[7].background_color[2] = 0.0900000036f;
        V::esp_style.text_el[7].background_color[3] = 0.790000021f;
        V::esp_style.text_el[7].background_glow = false;
        // esp_style_text_el7_bg_glow_color
        V::esp_style.text_el[7].background_glow_color[0] = 1.0f;
        V::esp_style.text_el[7].background_glow_color[1] = 0.379999995f;
        V::esp_style.text_el[7].background_glow_color[2] = 0.649999976f;
        V::esp_style.text_el[7].background_glow_color[3] = 0.550000012f;
        V::esp_style.text_el[7].background_glow_size = 4.0f;
        V::esp_style.text_el[8].font = 0;
        V::esp_style.text_el[8].gradient = false;
        // esp_style_text_el8_end
        V::esp_style.text_el[8].color_end[0] = 1.0f;
        V::esp_style.text_el[8].color_end[1] = 0.349999994f;
        V::esp_style.text_el[8].color_end[2] = 0.670000017f;
        V::esp_style.text_el[8].color_end[3] = 1.0f;
        V::esp_style.text_el[8].animated = false;
        V::esp_style.text_el[8].speed = 1.0f;
        V::esp_style.text_el[8].background = false;
        // esp_style_text_el8_bg_color
        V::esp_style.text_el[8].background_color[0] = 0.0700000003f;
        V::esp_style.text_el[8].background_color[1] = 0.0549999997f;
        V::esp_style.text_el[8].background_color[2] = 0.0900000036f;
        V::esp_style.text_el[8].background_color[3] = 0.790000021f;
        V::esp_style.text_el[8].background_glow = false;
        // esp_style_text_el8_bg_glow_color
        V::esp_style.text_el[8].background_glow_color[0] = 1.0f;
        V::esp_style.text_el[8].background_glow_color[1] = 0.379999995f;
        V::esp_style.text_el[8].background_glow_color[2] = 0.649999976f;
        V::esp_style.text_el[8].background_glow_color[3] = 0.550000012f;
        V::esp_style.text_el[8].background_glow_size = 4.0f;
        // esp_style_text_gradient_end
        V::esp_style.text_gradient_end[0] = 1.0f;
        V::esp_style.text_gradient_end[1] = 0.349999994f;
        V::esp_style.text_gradient_end[2] = 0.670000017f;
        V::esp_style.text_gradient_end[3] = 1.0f;
        V::esp_style.text_case = 1;
        V::esp_style.text_shadow = false;
        V::esp_style.text_outline_thickness = 1.0f;
        V::esp_style.tracer_glow = true;
        // esp_style_tracer_glow_color
        V::esp_style.tracer_glow_color[0] = 1.0f;
        V::esp_style.tracer_glow_color[1] = 0.349999994f;
        V::esp_style.tracer_glow_color[2] = 0.670000017f;
        V::esp_style.tracer_glow_color[3] = 0.449999988f;
        V::esp_style.tracer_glow_size = 6.97154474f;
        V::esp_style.arrow_blink = false;
        V::esp_style.arrow_blink_speed = 0.978048801f;
        S::box_enabled = false;
        S::box_mode = 1;
        S::box_style = 0;
        S::box_outline = true;
        S::box_filled = true;
        S::box_fill_gradient = false;
        S::health_follow_bar = true;
        S::health_suffix_mode = 2;
        S::esp_anticrowd = false;
        S::skeleton_enabled = false;
        S::skeleton_outline = true;
        S::health_enabled = false;
        S::health_outline = true;
        S::health_gradient = false;
        S::health_text = true;
        S::health_bar_mode = 1;
        S::name_enabled = false;
        S::name_outline = true;
        S::headdot_enabled = false;
        S::headdot_fill = true;
        S::headdot_outline = true;
        S::headdot_thickness = 4.32926846f;
        S::distance_enabled = false;
        S::distance_outline = true;
        S::visual_maxdist = 10000.0f;
        S::tool_enabled = false;
        S::tool_outline = true;
        S::tool_distance_check = false;
        S::tool_distance_value = 500.0f;
        S::flags_enabled = false;
        S::flags_global = false;
        S::flags_outline = true;
        S::flags_team = true;
        S::flags_team_outline = true;
        S::flags_state = true;
        S::flags_state_outline = true;
        S::flags_health = true;
        S::flags_health_outline = true;
        // flags_color
        S::flags_color[0] = 1.0f;
        S::flags_color[1] = 1.0f;
        S::flags_color[2] = 1.0f;
        S::flags_color[3] = 1.0f;
        // flags_outline_color
        S::flags_outline_color[0] = 0.0f;
        S::flags_outline_color[1] = 0.0f;
        S::flags_outline_color[2] = 0.0f;
        S::flags_outline_color[3] = 1.0f;
        // flags_team_color
        S::flags_team_color[0] = 1.0f;
        S::flags_team_color[1] = 1.0f;
        S::flags_team_color[2] = 1.0f;
        S::flags_team_color[3] = 1.0f;
        // flags_team_outline_color
        S::flags_team_outline_color[0] = 0.0f;
        S::flags_team_outline_color[1] = 0.0f;
        S::flags_team_outline_color[2] = 0.0f;
        S::flags_team_outline_color[3] = 1.0f;
        // flags_state_color
        S::flags_state_color[0] = 1.0f;
        S::flags_state_color[1] = 1.0f;
        S::flags_state_color[2] = 1.0f;
        S::flags_state_color[3] = 1.0f;
        // flags_state_outline_color
        S::flags_state_outline_color[0] = 0.0f;
        S::flags_state_outline_color[1] = 0.0f;
        S::flags_state_outline_color[2] = 0.0f;
        S::flags_state_outline_color[3] = 1.0f;
        // flags_health_color
        S::flags_health_color[0] = 1.0f;
        S::flags_health_color[1] = 1.0f;
        S::flags_health_color[2] = 1.0f;
        S::flags_health_color[3] = 1.0f;
        // flags_health_outline_color
        S::flags_health_outline_color[0] = 0.0f;
        S::flags_health_outline_color[1] = 0.0f;
        S::flags_health_outline_color[2] = 0.0f;
        S::flags_health_outline_color[3] = 1.0f;
        S::tracer_enabled = false;
        S::tracer_outline = true;
        S::tracer_origin = 1;
        S::tracer_thickness = 0.991869926f;
        S::oof_enabled = false;
        S::oof_outline = false;
        S::oof_size = 8.0f;
        S::oof_radius = 225.0f;
        S::oof_arrow_style = 1;
        S::oof_names = false;
        S::oof_health = false;
        S::oof_distance = false;
        S::oof_avatar = false;
        // box_color
        S::box_color[0] = 0.968631446f;
        S::box_color[1] = 0.550387621f;
        S::box_color[2] = 1.0f;
        S::box_color[3] = 1.0f;
        // box_outline_color
        S::box_outline_color[0] = 0.0f;
        S::box_outline_color[1] = 0.0f;
        S::box_outline_color[2] = 0.0f;
        S::box_outline_color[3] = 1.0f;
        // box_fill_color
        S::box_fill_color[0] = 0.0f;
        S::box_fill_color[1] = 0.0f;
        S::box_fill_color[2] = 0.0f;
        S::box_fill_color[3] = 0.5f;
        // box_fill_color2
        S::box_fill_color2[0] = 0.0f;
        S::box_fill_color2[1] = 0.0f;
        S::box_fill_color2[2] = 0.0f;
        S::box_fill_color2[3] = 0.0f;
        // skeleton_color
        S::skeleton_color[0] = 1.0f;
        S::skeleton_color[1] = 0.798449636f;
        S::skeleton_color[2] = 0.99531287f;
        S::skeleton_color[3] = 1.0f;
        // skeleton_outline_color
        S::skeleton_outline_color[0] = 0.0f;
        S::skeleton_outline_color[1] = 0.0f;
        S::skeleton_outline_color[2] = 0.0f;
        S::skeleton_outline_color[3] = 1.0f;
        // health_color
        S::health_color[0] = 0.0f;
        S::health_color[1] = 1.0f;
        S::health_color[2] = 0.0f;
        S::health_color[3] = 1.0f;
        // health_outline_color
        S::health_outline_color[0] = 0.0f;
        S::health_outline_color[1] = 0.0f;
        S::health_outline_color[2] = 0.0f;
        S::health_outline_color[3] = 1.0f;
        // health_low_color
        S::health_low_color[0] = 0.503435671f;
        S::health_low_color[1] = 0.389279485f;
        S::health_low_color[2] = 0.612403095f;
        S::health_low_color[3] = 1.0f;
        // health_high_color
        S::health_high_color[0] = 1.0f;
        S::health_high_color[1] = 0.674418569f;
        S::health_high_color[2] = 0.992428482f;
        S::health_high_color[3] = 1.0f;
        // name_color
        S::name_color[0] = 1.0f;
        S::name_color[1] = 1.0f;
        S::name_color[2] = 1.0f;
        S::name_color[3] = 1.0f;
        // name_outline_color
        S::name_outline_color[0] = 0.0f;
        S::name_outline_color[1] = 0.0f;
        S::name_outline_color[2] = 0.0f;
        S::name_outline_color[3] = 1.0f;
        // headdot_color
        S::headdot_color[0] = 0.977465212f;
        S::headdot_color[1] = 0.806201577f;
        S::headdot_color[2] = 1.0f;
        S::headdot_color[3] = 1.0f;
        // headdot_outline_color
        S::headdot_outline_color[0] = 0.0f;
        S::headdot_outline_color[1] = 0.0f;
        S::headdot_outline_color[2] = 0.0f;
        S::headdot_outline_color[3] = 1.0f;
        // distance_color
        S::distance_color[0] = 0.705426335f;
        S::distance_color[1] = 0.667147398f;
        S::distance_color[2] = 0.667147398f;
        S::distance_color[3] = 1.0f;
        // distance_outline_color
        S::distance_outline_color[0] = 0.0f;
        S::distance_outline_color[1] = 0.0f;
        S::distance_outline_color[2] = 0.0f;
        S::distance_outline_color[3] = 1.0f;
        // tool_color
        S::tool_color[0] = 0.859383345f;
        S::tool_color[1] = 0.596899211f;
        S::tool_color[2] = 1.0f;
        S::tool_color[3] = 1.0f;
        // tool_outline_color
        S::tool_outline_color[0] = 0.0f;
        S::tool_outline_color[1] = 0.0f;
        S::tool_outline_color[2] = 0.0f;
        S::tool_outline_color[3] = 1.0f;
        // tracer_color
        S::tracer_color[0] = 0.974580646f;
        S::tracer_color[1] = 0.63565892f;
        S::tracer_color[2] = 1.0f;
        S::tracer_color[3] = 1.0f;
        // tracer_outline_color
        S::tracer_outline_color[0] = 0.0f;
        S::tracer_outline_color[1] = 0.0f;
        S::tracer_outline_color[2] = 0.0f;
        S::tracer_outline_color[3] = 1.0f;
        // oof_color
        S::oof_color[0] = 1.0f;
        S::oof_color[1] = 1.0f;
        S::oof_color[2] = 1.0f;
        S::oof_color[3] = 1.0f;
        // oof_outline_color
        S::oof_outline_color[0] = 0.0f;
        S::oof_outline_color[1] = 0.0f;
        S::oof_outline_color[2] = 0.0f;
        S::oof_outline_color[3] = 1.0f;
        // oof_name_color
        S::oof_name_color[0] = 1.0f;
        S::oof_name_color[1] = 1.0f;
        S::oof_name_color[2] = 1.0f;
        S::oof_name_color[3] = 1.0f;
        // oof_health_color
        S::oof_health_color[0] = 0.0f;
        S::oof_health_color[1] = 1.0f;
        S::oof_health_color[2] = 0.0f;
        S::oof_health_color[3] = 1.0f;
        // oof_distance_color
        S::oof_distance_color[0] = 1.0f;
        S::oof_distance_color[1] = 1.0f;
        S::oof_distance_color[2] = 1.0f;
        S::oof_distance_color[3] = 1.0f;
        thenwefuckin::visual::players::role_style::show_friend_text = false;
    }

    inline void Render()
    {
        if (g_espTextDefaultsPending)
        {
            ApplyEspPresetDefaults();
            g_espTextDefaultsPending = false;
            g_espOutlineDefaultsPending = false;
        }
        if (!g_menuOpen)
        {
            g_activeBindId = nullptr;
            g_modalAtFrameStart = false;
            return;
        }
        g_modalAtFrameStart = (ImGui::IsPopupOpen(nullptr, ImGuiPopupFlags_AnyPopup) || g_activeBindId != nullptr);
        g_menuFrameScale = MenuScale();
        UpdateThemeFromMask();
        ApplySharedImGuiStyle();

        if (g_espOutlineDefaultsPending)
        {
            S::box_outline = true;
            S::health_outline = true;
            S::name_outline = true;
            S::distance_outline = true;
            S::tool_outline = true;
            S::flags_outline = true;
            S::flags_team_outline = true;
            S::flags_state_outline = true;
            S::flags_health_outline = true;
            S::tracer_outline = true;
            S::oof_outline = true;
            S::headdot_outline = true;
            V::esp_style.avatar_outline = true;
            for (int i = 0; i < 9; ++i) V::esp_style.text_deco[i] = 0;

            g_espOutlineDefaultsPending = false;
        }


        const ImVec2 screen = ImGui::GetIO().DisplaySize;
        const float scale = g_menuFrameScale;
        if (!g_menuScaleInitialized)
        {
            g_menuLogicalSize = g_menuSize;
            g_menuScaleInitialized = true;
        }
        const float minW = UiPx(415.0f);
        const float minH = UiPx(320.0f);

        const float screenW = ImMax(120.0f, screen.x - 12.0f);
        const float screenH = ImMax(120.0f, screen.y - 12.0f);
        const float boundedW = std::clamp(g_menuLogicalSize.x * scale,
            ImMin(minW, screenW), ImMax(minW, screenW));
        const float boundedH = std::clamp(g_menuLogicalSize.y * scale,
            ImMin(minH, screenH), ImMax(minH, screenH));
        g_menuSize = ImVec2(boundedW, boundedH);
        const ImVec2 size = g_menuSize;
        if (!g_menuPositionInitialized)
        {
            g_pos = ImVec2(ImMax(0.0f, (screen.x - size.x) * 0.5f),
                ImMax(0.0f, (screen.y - size.y) * 0.5f));
            g_menuPositionInitialized = true;
        }
        if (!g_dragging && !g_menuResizing)
        {
            g_pos.x = std::clamp(g_pos.x, 0.0f, ImMax(0.0f, screen.x - size.x));
            g_pos.y = std::clamp(g_pos.y, 0.0f, ImMax(0.0f, screen.y - size.y));
        }
        DrawOverlayBackdrop();
        ImGui::SetNextWindowPos(g_pos, ImGuiCond_Always);
        ImGui::SetNextWindowSize(size, ImGuiCond_Always);
        ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(0.0f, 0.0f));
        ImGui::PushStyleVar(ImGuiStyleVar_WindowBorderSize, 0.0f);
        ImGui::PushStyleVar(ImGuiStyleVar_WindowRounding, UiPx(10.0f));
        ImGuiWindowFlags flags = ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoBackground
            | ImGuiWindowFlags_NoSavedSettings | ImGuiWindowFlags_NoBringToFrontOnFocus;
        if (ImGui::Begin("##menu", nullptr, flags))
        {
            ImFont* menuFont = SelectedMenuFont();
            if (!menuFont) menuFont = ImGui::GetFont();
            ImGui::PushFont(menuFont);


            static ImFont* lastMenuFont = nullptr;
            static float baseFontSize = 13.0f;
            if (lastMenuFont != menuFont)
            {


                const float previousScale = ImMax(0.01f, ImGui::GetCurrentWindow()->FontWindowScale);
                baseFontSize = ImMax(1.0f, ImGui::GetFontSize() / previousScale);
                lastMenuFont = menuFont;
            }
            const float nativeFontSize = baseFontSize;
            g_menuNativeFontPx = ImMax(1.0f, nativeFontSize);
            ImGui::SetWindowFontScale(MenuBodyFontPx() / nativeFontSize);
            ui::PushStyle();
            ImDrawList* dl = ImGui::GetWindowDrawList();
            ImVec2 wp = ImGui::GetWindowPos();
            ImU32 bg_col = ImGui::ColorConvertFloat4ToU32(ImVec4(g_colFrame.x, g_colFrame.y, g_colFrame.z,
                (g_menuTransparency ? 0.76f : 1.0f)));
            if (g_menuGlow) DrawSoftWindowGlow(dl, wp, wp + size, UiPx(10.0f));
            dl->AddRectFilled(wp, wp + size, bg_col, UiPx(10.0f));
            DrawSoftSurfaceGradient(dl, wp, wp + size, false, UiPx(10.0f));
            dl->AddRect(wp, wp + size, col::border, UiPx(10.0f));


            dl->AddRectFilled(wp + ImVec2(1.0f, 1.0f), wp + ImVec2(size.x - 1.0f, UiPx(44.0f)), ChromeU32(), UiPx(8.0f), ImDrawFlags_RoundCornersTop);
            dl->AddLine(wp + ImVec2(UiPx(14.0f), UiPx(44.0f)),
                wp + ImVec2(size.x - UiPx(14.0f), UiPx(44.0f)),
                ImGui::ColorConvertFloat4ToU32(ImVec4(g_colBorder.x,
                    g_colBorder.y, g_colBorder.z, 0.28f)));
            {
                float x = UiPx(18.0f);
                const float chromeFontPx = MenuChromeFontPx();
                DrawThemedText(dl, menuFont, chromeFontPx, wp + ImVec2(x, (UiPx(44.0f) - chromeFontPx) * 0.5f), col::accent, "SpitWare");
                x += menuFont->CalcTextSizeA(chromeFontPx, FLT_MAX, 0.0f, "SpitWare").x;
                dl->AddCircleFilled(wp + ImVec2(x + UiPx(6.0f), UiPx(22.0f)), 1.5f, col::white(18));
                x += UiPx(11.0f);
                const char* username = "user";
                const float labelPx = MenuChromeFontPx();
                const float textY = (UiPx(44.0f) - labelPx) * 0.5f;
                const float uw = menuFont->CalcTextSizeA(labelPx, FLT_MAX, 0.0f, username).x;
                const float rightTextStart = size.x - UiPx(17.0f) - uw;
                const float interfaceW = menuFont->CalcTextSizeA(labelPx, FLT_MAX, 0.0f, "Interface").x;
                if (x + interfaceW + UiPx(8.0f) < rightTextStart - UiPx(9.0f))
                {
                    DrawThemedText(dl, menuFont, labelPx, wp + ImVec2(x, textY), col::text, "Interface");
                    x += interfaceW + UiPx(9.0f);
                    const float badgeW = menuFont->CalcTextSizeA(labelPx, FLT_MAX, 0.0f, "Pro").x + UiPx(16.0f);
                    if (x + badgeW < rightTextStart - UiPx(8.0f))
                    {
                        const ImVec2 bMin = wp + ImVec2(x, (UiPx(44.0f) - ImMax(20.0f, labelPx + 6.0f)) * 0.5f);
                        const ImVec2 bMax = bMin + ImVec2(badgeW, ImMax(20.0f, labelPx + 6.0f));
                        dl->AddRectFilled(bMin, bMax, AccentAlphaU32(28), 6.0f);
                        dl->AddRect(bMin, bMax, AccentAlphaU32(80), 6.0f);
                        DrawThemedText(dl, menuFont, labelPx, bMin + ImVec2(UiPx(8.0f), (bMax.y - bMin.y - labelPx) * 0.5f), AccentU32(), "Pro");
                    }
                }
                if (rightTextStart > x + UiPx(8.0f))
                    DrawThemedText(dl, menuFont, labelPx, wp + ImVec2(rightTextStart, textY), col::text, username);
            }


            int navRowCount = 1;
            static const char* const kTabNames[6] = { "Aimbot", "Visuals", "World", "Misc", "Settings", "Configs" };
            {
                ImGuiWindow* tw = ImGui::GetCurrentWindow();
                float x = UiPx(14.0f);
                float tabsY = UiPx(53.0f);
                for (int i = 0; i < 6; ++i)
                {
                    const float labelW = menuFont->CalcTextSizeA(MenuChromeFontPx(), FLT_MAX, 0.0f, kTabNames[i]).x;
                    const float iconSize = UiPx(20.0f);
                    const float iconGap = UiPx(8.0f);
                    const float leftPad = UiPx(12.0f);
                    const float buttonW = leftPad + iconSize + iconGap + labelW + UiPx(12.0f);
                    if (x + buttonW + UiPx(8.0f) > size.x && x > UiPx(14.0f))
                    {
                        x = UiPx(14.0f);
                        tabsY += ImMax(UiPx(32.0f), 24.0f);
                        ++navRowCount;
                    }
                    const ImRect bb(wp + ImVec2(x, tabsY), wp + ImVec2(x + buttonW, tabsY + ImMax(UiPx(28.0f), 20.0f)));
                    const ImGuiID id = tw->GetID(kTabNames[i]);
                    ImGui::ItemAdd(bb, id);
                    bool hovered = false, held = false;
                    if (ImGui::ButtonBehavior(bb, id, &hovered, &held)) g_activeTab = i;
                    const bool active = (g_activeTab == i);
                    if (hovered) DrawProximityEdgeGlow(dl, bb.Min, bb.Max, UiPx(10.0f), true);
                    if (active)
                    {
                        DrawSoftSelectionGlow(dl, bb.Min, bb.Max, UiPx(10.0f));
                        dl->AddRectFilled(bb.Min, bb.Max, AccentAlphaU32(20), UiPx(10.0f));
                        DrawAccentGradientFill(dl, bb.Min, bb.Max, UiPx(10.0f), 0.12f);
                        dl->AddRect(bb.Min, bb.Max, AccentAlphaU32(104), 10.0f, 0, 1.0f);
                    }
                    const ImU32 color = active ? AccentU32() : hovered ? TextU32() : TextDimU32();
                    const ImVec2 gc(bb.Min.x + leftPad + iconSize * 0.5f, bb.GetCenter().y);

                    DrawMainTabGlyph(dl, i, gc, color);
                    DrawThemedText(dl, menuFont, MenuChromeFontPx(),
                        ImVec2(bb.Min.x + leftPad + iconSize + iconGap,
                            bb.Min.y + (bb.GetHeight() - MenuChromeFontPx()) * 0.5f),
                        color, kTabNames[i]);
                    x = bb.Max.x - wp.x + UiPx(6.0f);
                }
            }

            if (g_activeTab < 0 || g_activeTab >= 6)
            {
                g_activeTab = 0;
            }


            {
                ImVec2 m = ImGui::GetIO().MousePos;
                bool overTitle = (m.x >= wp.x && m.x <= wp.x + size.x && m.y >= wp.y && m.y <= wp.y + UiPx(44.0f));
                if (!g_dragging && ImGui::IsMouseClicked(ImGuiMouseButton_Left) && overTitle
                    && !ImGui::IsAnyItemHovered() && !ImGui::IsPopupOpen(nullptr, ImGuiPopupFlags_AnyPopup))
                {
                    g_dragging = true;
                    g_dragOff = ImVec2(m.x - g_pos.x, m.y - g_pos.y);
                }
                if (g_dragging)
                {
                    if (ImGui::IsMouseDown(ImGuiMouseButton_Left))
                    {
                        const ImVec2 screen = ImGui::GetIO().DisplaySize;
                        g_pos = ImVec2(std::clamp(m.x - g_dragOff.x, 0.0f, ImMax(0.0f, screen.x - size.x)),
                            std::clamp(m.y - g_dragOff.y, 0.0f, ImMax(0.0f, screen.y - size.y)));
                    }
                    else
                    {
                        g_dragging = false;
                    }
                }
            }


            {
                ImVec2 m = ImGui::GetIO().MousePos;
                ImVec2 gripMin = wp + ImVec2(size.x - UiPx(16.0f), size.y - UiPx(16.0f));
                ImVec2 gripMax = wp + size;
                bool overGrip = (m.x >= gripMin.x && m.x <= gripMax.x && m.y >= gripMin.y && m.y <= gripMax.y);
                if (overGrip || g_menuResizing) ImGui::SetMouseCursor(ImGuiMouseCursor_ResizeNWSE);
                if (!g_menuResizing && ImGui::IsMouseClicked(ImGuiMouseButton_Left) && overGrip && !ImGui::IsAnyItemHovered())
                {
                    g_menuResizing = true;
                }
                if (g_menuResizing)
                {
                    if (ImGui::IsMouseDown(ImGuiMouseButton_Left))
                    {
                        g_menuLogicalSize.x = std::clamp((m.x - wp.x) / scale, 415.0f, ImMax(415.0f, (screen.x - wp.x - 4.0f) / scale));
                        g_menuLogicalSize.y = std::clamp((m.y - wp.y) / scale, 320.0f, ImMax(320.0f, (screen.y - wp.y - 4.0f) / scale));
                    }
                    else
                    {
                        g_menuResizing = false;
                    }
                }
            }


            const float contentTop = UiPx(53.0f) +
                (navRowCount - 1) * ImMax(UiPx(32.0f), 24.0f) +
                ImMax(UiPx(28.0f), 20.0f) + UiPx(11.0f);
            ImGui::SetCursorPos(ImVec2(UiPx(6.0f), contentTop));
            const float canvas_h = ImMax(24.0f, size.y - contentTop - ImMax(UiPx(32.0f), 31.0f));
            ImGui::PushStyleColor(ImGuiCol_ChildBg, ImVec4(0, 0, 0, 0));
            ImGui::BeginChild("##menu_content_scroll", ImVec2(size.x - UiPx(12.0f), canvas_h),
                ImGuiChildFlags_None, ImGuiWindowFlags_AlwaysVerticalScrollbar);
            ImGui::PopStyleColor();
            ui::detail::content_top = UiPx(12.0f);
            ui::detail::column_gap = UiPx(12.0f);
            ImGui::SetWindowFontScale(MenuBodyFontPx() / ImMax(1.0f, g_menuNativeFontPx));
            ui::detail::view_width = ImMax(UiPx(120.0f), ImGui::GetWindowSize().x -
                ImGui::GetStyle().ScrollbarSize - UiPx(6.0f));
            ui::detail::content_bottom = canvas_h - UiPx(12.0f);
            if (g_activeTab == 0)
            {
                static int aimSubtab = 0;
                static const char* const aimSubtabs[] = { "Aimbot", "Prediction", "Smoothness", "FOV" };
                ui::column(0);
                ui::begin_panel("Aim Settings", aimSubtabs, 4, &aimSubtab);
                if (aimSubtab == 0)
                {

                    ui::checkbox("Enabled", &S::aim_enabled);
                    int aim_mode_tmp = 0; (void)aim_mode_tmp;

                    ui::keybind("##aim_key", &S::aim_key, &S::aim_key_mode);
                    static const char* const kAimMethodItems[] = { "Camera", "Mouse" };
                    ui::combo("Method", &S::aim_method, kAimMethodItems, 2);
                    static const char* const kAimTargetPartItems[] = { "Head", "Torso", "Pelvis", "Left arm", "Right arm", "Left leg", "Right leg" };
                    ui::combo_multi("Target parts", &S::aim_parts_mask, kAimTargetPartItems, 7);
                    static const char* const kAimPriorityItems[] = { "Crosshair", "Distance", "Camera" };
                    ui::combo("Priority", &S::aim_priority, kAimPriorityItems, 3);
                    static const char* const kAimPriorityModeItems[] = { "Off", "Soft priority", "Hard priority" };
                    ui::combo("Target priority mode", &S::aim_priority_mode, kAimPriorityModeItems, 3);
                    ui::slider("Aim FOV", &S::aim_fov, 10.0f, 500.0f, "%.0f");
                    ui::checkbox("360 mode", &S::aim_360);

                }
                else if (aimSubtab == 1)
                {
                    ui::checkbox("Prediction", &S::aim_prediction);
                    if (S::aim_prediction)
                    {
                        static const char* const kPredModeItems[] = { "Global", "Fallen", "Dynamic" };
                        ui::combo("Mode##pred", &S::aim_pred_mode, kPredModeItems, 3);
                        if (S::aim_pred_mode == 1)
                        {
                            ui::combo("Weapon##pred", &S::aim_weapon, thenwefuckin::aim::predict::FALLEN_WEAPON_ITEMS, thenwefuckin::aim::predict::FALLEN_WEAPON_COUNT);
                            ui::slider("Bullet vel##pred", &S::aim_fallen_bv, -1.0f, 3000.0f, "%.0f");
                            ui::slider("Gravity mult##pred", &S::aim_fallen_grav, 0.0f, 2.0f, "%.2f");
                            ui::label(("Detected: " + thenwefuckin::aim::predict::detected_weapon_name).c_str());
                        }
                        else
                        {
                            ui::slider("Height##pred", &S::aim_pred_height, -5.0f, 10.0f, "%.1f");
                            ui::slider("Forward##pred", &S::aim_pred_forward, -10.0f, 20.0f, "%.1f");
                        }
                    }
                }
                else if (aimSubtab == 2)
                {
                    ui::checkbox("Smoothing", &S::aim_smoothing_enabled);
                    if (S::aim_smoothing_enabled)
                    {
                        ui::slider("Smooth X", &S::aim_smoothing_x, 1.0f, 30.0f, "%.1f");
                        ui::slider("Smooth Y", &S::aim_smoothing_y, 1.0f, 30.0f, "%.1f");
                    }
                    ui::checkbox("Deadzone", &S::aim_deadzone_enabled);
                    if (S::aim_deadzone_enabled)
                    {
                        ui::slider("Deadzone min", &S::aim_deadzone_min, 0, 150);
                        ui::slider("Deadzone max", &S::aim_deadzone_max, 0, 150);
                    }
                }
                else
                {

                    ui::checkbox("Show FOV", &S::aim_show_fov);
                    ui::color("##col_fov", S::aim_fov_color);
                    ui::checkbox("Outline##fov", &S::aim_fov_outline);
                    if (S::aim_fov_outline) ui::color("##fov_outline_color", S::aim_fov_outline_color);
                    ui::checkbox("Fill##fov", &S::aim_fov_fill);
                    if (S::aim_fov_fill) ui::color("##fov_fill_color", S::aim_fov_fill_color);
                    int fovOrigin = thenwefuckin::visual::players::role_style::aim_fov_follow_cursor ? 1 : 0;
                    static const char* const originOptions[] = { "Center", "Cursor" };
                    ui::combo("Position", &fovOrigin, originOptions, 2);
                    thenwefuckin::visual::players::role_style::aim_fov_follow_cursor = fovOrigin == 1;
                    static const char* const kAimFovStyleItems[] = { "Ring", "Dots", "Box", "Hexagon", "Diamond" };
                    ui::combo("Style##fov", &S::aim_fov_style, kAimFovStyleItems, 5);
                }
                ui::end_panel();

                ui::column(1);
                ui::begin_panel("Aim Checks");

                ui::checkbox("Distance check", &S::aim_distance_check);
                if (S::aim_distance_check)
                    ui::slider("Max distance##aimdist", &S::aim_distance_value, 10.0f, 2000.0f, "%.0f");
                ui::checkbox("Health check", &S::aim_health_check);
                if (S::aim_health_check)
                    ui::slider("Max health##aimhp", &S::aim_health_value, 1.0f, 100.0f, "%.0f");
                ui::checkbox("Team check", &S::aim_team_check);
                ui::checkbox("Visible check", &S::aim_visible_check);
                ui::checkbox("Include bots", &S::aim_bots);
                ui::checkbox("Auto shoot", &S::aim_autoshoot);
                ui::keybind("##autoshoot_key", &S::aim_autoshoot_key, &S::aim_autoshoot_key_mode);
                if (S::aim_autoshoot)
                    ui::slider("Shoot delay (ms)", &S::aim_autoshoot_delay, 0.0f, 500.0f, "%.0f");
                ui::end_panel();
                ui::begin_panel("Tracer");
                ui::checkbox("Aim tracer", &S::aim_tracer);
                ui::color("##col_aimtracer", S::aim_tracer_color);
                ui::checkbox("Outline##aimtracer", &S::aim_tracer_outline);
                ui::slider("Thickness##aimtracer", &S::aim_tracer_thickness, 0.5f, 5.0f, "%.1f");
                ui::end_panel();
            }
            else if (g_activeTab == 1)
            {
                auto& e = V::esp_style;
                auto distOpt = [&](int i, const char* id) {
                    ui::checkbox((std::string("Distance check##dc") + id).c_str(), &e.dist_on[i]);
                    if (e.dist_on[i])
                        ui::slider((std::string("Max distance##dm") + id).c_str(), &e.dist_max[i], 10.f, 5000.f, "%.0f");
                    };
                static int boxTab = 0, textElementTab = 0, textAppearanceTab = 0, indicatorTab = 0;
                static int visualSettingsTab = 0;
                static const char* const boxTabs[] = { "Shape", "Fill", "Effects" };
                static const char* const textTabs[] = { "Name", "Distance", "Tool", "Flags", "Health", "Priority", "Whitelist", "Team" };
                static const char* const indicatorTabs[] = { "Tracer", "Offscreen", "Head dot" };
                static const char* const visualCategories[] = {
                    "Boxes", "Text", "Skeleton", "Health bar", "Chams", "Indicators", "Avatars"
                };

                ui::column(0);
                ui::begin_panel("ESP Features");
                ui::checkbox("Enabled", &e.enabled);
                ui::checkbox("Team check", &S::vis_team_check);
                ui::slider("Render distance", &S::visual_maxdist, 100.f, 10000.f, "%.0f");
                ui::separator();
                ui::checkbox("Box", &S::box_enabled); ui::color("##feature_box_color", S::box_color);
                ui::checkbox("Name", &S::name_enabled); ui::color("##feature_name_color", S::name_color);
                ui::checkbox("Tool", &S::tool_enabled); ui::color("##feature_tool_color", S::tool_color);
                ui::checkbox("Distance", &S::distance_enabled); ui::color("##feature_distance_color", S::distance_color);
                ui::checkbox("Skeleton", &S::skeleton_enabled); ui::color("##feature_skeleton_color", S::skeleton_color);
                ui::checkbox("Health bar", &S::health_enabled);
                if (S::health_bar_mode == 2) ui::color("##feature_health_static", S::health_color);
                else {
                    ui::color("##feature_health_low", S::health_low_color);
                    ui::color("##feature_health_high", S::health_high_color);
                }
                ui::checkbox("Flags", &S::flags_enabled); ui::color("##feature_flags_color", S::flags_color);
                ui::checkbox("Chams", &e.chams); ui::color("##feature_chams_color", e.chams_color);
                ui::checkbox("Tracers", &S::tracer_enabled); ui::color("##feature_tracer_color", S::tracer_color);
                ui::checkbox("Head dot", &S::headdot_enabled); ui::color("##feature_head_color", S::headdot_color);
                ui::checkbox("Off-screen arrows", &S::oof_enabled); ui::color("##feature_oof_color", S::oof_color);
                ui::checkbox("Player avatars", &e.avatar_enabled);
                ui::end_panel();

                ui::begin_panel("Player roles");
                ui::checkbox("Only priority", &thenwefuckin::visual::players::role_style::only_priority);
                ui::checkbox("Only whitelist", &thenwefuckin::visual::players::role_style::only_whitelist);
                ui::separator();
                ui::checkbox("Team color", &thenwefuckin::visual::players::role_style::team_color_enabled);
                ui::color("##team_esp_role_fallback", thenwefuckin::visual::players::role_style::team_color);
                ui::checkbox("Team text", &thenwefuckin::visual::players::role_style::show_team_text);
                ui::separator();
                ui::checkbox("Priority text", &thenwefuckin::visual::players::role_style::show_priority_text);
                ui::color("##priority_role_color", thenwefuckin::visual::players::role_style::priority_color);
                ui::checkbox("Priority override", &thenwefuckin::visual::players::role_style::priority_override);
                ui::checkbox("Whitelist text", &thenwefuckin::visual::players::role_style::show_whitelist_text);
                ui::color("##whitelist_role_color", thenwefuckin::visual::players::role_style::whitelist_color);
                ui::checkbox("Whitelist override", &thenwefuckin::visual::players::role_style::whitelist_override);
                ui::end_panel();

                ui::column(1);
                ui::begin_panel("ESP Settings");
                ui::combo("Edit feature", &visualSettingsTab, visualCategories, 7);
                ui::end_panel();
                if (visualSettingsTab == 0)
                {
                    ui::begin_panel("Boxes", boxTabs, 3, &boxTab);
                    if (boxTab == 0) {

                        static const char* const sizing[] = { "Static", "Dynamic" };
                        static const char* const shapes[] = { "2D", "2D Corners", "3D", "3D Corners" };
                        ui::combo("Bounding box", &S::box_mode, sizing, 2);
                        ui::combo("Box type", &S::box_style, shapes, 4);
                        if (S::box_style >= 2)

                            ui::checkbox("Outline", &S::box_outline);
                        if (S::box_outline) ui::color("##espboxoutline", S::box_outline_color);
                        ui::slider("Line thickness", &e.box_line_thickness, 0.5f, 5.f, "%.1f");
                        if (S::box_style == 1 || S::box_style == 3)
                            ui::slider("Corner length", &e.box_corner_length, 0.08f, 0.45f, "%.2f");
                        distOpt(0, "box");
                    }
                    else if (boxTab == 1) {
                        ui::checkbox("Fill", &S::box_filled);
                        if (S::box_filled) {
                            ui::row("Color"); ui::color("##espboxfill", S::box_fill_color);
                            ui::checkbox("Gradient", &e.box_fill_grad);
                            if (e.box_fill_grad) {
                                ui::color("##boxfillgradtop", e.box_fill_grad_top);
                                ui::color("##boxfillgradbottom", e.box_fill_grad_bottom);
                            }
                            else {
                                ui::checkbox("Legacy fill gradient", &S::box_fill_gradient);
                                if (S::box_fill_gradient)
                                {
                                    ui::row("Legacy end color"); ui::color("##espboxfillend", S::box_fill_color2);
                                }
                            }
                        }
                    }
                    else {
                        if (S::box_style == 1) {
                            ui::checkbox("Corner gradient", &e.corner_gradient);
                            if (e.corner_gradient) {
                                ui::row("Gradient end"); ui::color("##espcornergradend", e.corner_gradient_end);
                                ui::slider("Gradient angle", &e.box_gradient_angle, 0.f, 360.f, "%.0f");
                                ui::checkbox("Animate gradient", &e.box_gradient_animated);
                                if (e.box_gradient_animated) ui::slider("Animation speed", &e.box_gradient_speed, 0.1f, 6.f, "%.1f");
                            }
                            ui::checkbox("Corner glow", &e.corner_glow);
                            if (e.corner_glow) {

                                ui::slider("Glow size", &e.corner_glow_size, 1.f, 12.f, "%.1f");
                            }
                        }
                        else {
                            ui::checkbox("Line gradient", &e.box_gradient);
                            if (e.box_gradient) {
                                ui::row("Gradient end"); ui::color("##espboxgradientend", e.box_gradient_end);
                                ui::slider("Gradient angle", &e.box_gradient_angle, 0.f, 360.f, "%.0f");
                                ui::checkbox("Animate gradient", &e.box_gradient_animated);
                                if (e.box_gradient_animated) ui::slider("Animation speed", &e.box_gradient_speed, 0.1f, 6.f, "%.1f");
                            }
                            ui::checkbox("Glow", &e.box_glow);
                            if (e.box_glow) {

                                ui::slider("Glow size", &e.box_glow_size, 1.f, 12.f, "%.1f");
                            }
                        }
                    }
                    ui::end_panel();
                }
                else if (visualSettingsTab == 1)
                {
                    ui::begin_panel("Text Elements", textTabs, 8, &textElementTab);


                    if (textElementTab == 0) {

                        ui::checkbox("Outline", &S::name_outline);
                        if (S::name_outline) ui::color("##espnameoutline", S::name_outline_color);
                        distOpt(4, "name");
                    }
                    else if (textElementTab == 1) {

                        ui::checkbox("Outline", &S::distance_outline);
                        if (S::distance_outline) ui::color("##espdistanceoutline", S::distance_outline_color);
                        distOpt(5, "dist");
                    }
                    else if (textElementTab == 2) {

                        ui::checkbox("Outline", &S::tool_outline);
                        if (S::tool_outline) ui::color("##esptooloutline", S::tool_outline_color);
                        distOpt(6, "tool");
                    }
                    else if (textElementTab == 3) {

                        ui::checkbox("Team name", &S::flags_team);
                        ui::checkbox("Player state", &S::flags_state);
                        ui::checkbox("Health flag", &S::flags_health);
                        ui::checkbox("Use global colors", &S::flags_global);
                        ui::checkbox("Outline", &S::flags_outline);
                        if (S::flags_outline) ui::color("##espflagoutline", S::flags_outline_color);
                        distOpt(7, "flags");
                    }
                    else if (textElementTab == 4) {
                        ui::checkbox("Hide at max health", &e.health_hide_max);
                    }
                    else {
                        namespace rs = thenwefuckin::visual::players::role_style;
                        if (textElementTab == 5) ui::color("##prtxtclr", rs::priority_color);
                        if (textElementTab == 6) ui::color("##wltxtclr", rs::whitelist_color);
                        if (textElementTab == 7) ui::color("##tmtxtfallback", rs::team_color);
                    }
                    ui::checkbox("Background", &e.text_el[textElementTab].background);
                    ui::end_panel();
                    ui::begin_panel("Text Appearance", textTabs, 8, &textAppearanceTab);
                    {
                        const int i = textAppearanceTab;
                        auto& t = e.text_el[i];
                        static const char* const cases[] = { "Normal", "UPPERCASE", "lowercase" };
                        static const char* const decorations[] = { "Outline", "Drop shadow", "None" };
                        float* sizes[] = { &e.name_font_size, &e.distance_font_size,
                            &e.tool_font_size, &e.team_font_size, &e.health_font_size,
                            &thenwefuckin::visual::players::role_style::font_size[0],
                            &thenwefuckin::visual::players::role_style::font_size[1],
                            &thenwefuckin::visual::players::role_style::font_size[2],
                            &thenwefuckin::visual::players::role_style::font_size[3] };
                        std::vector<const char*> fontItems;
                        fontItems.reserve(g_espFontNames.size());
                        for (const auto& font : g_espFontNames) fontItems.push_back(font.c_str());
                        if (!fontItems.empty()) {
                            e.text_el[i].font = std::clamp(e.text_el[i].font, 0, (int)fontItems.size() - 1);
                            ui::combo("Font", &t.font, fontItems.data(), (int)fontItems.size());
                            if (ImGui::SmallButton("Folder##esp_font")) OpenFontsFolder();
                        }
                        else { /* fall back to default font */ }
                        ui::combo("Case", &t.tcase, cases, 3);
                        if (i < 4) {
                            static const char* const positions[] = { "Top", "Left", "Right", "Bottom" };
                            ui::combo("Text position", &e.text_position[i], positions, 4);
                        }
                        else if (i >= 5) {
                            static const char* const positions[] = { "Top", "Left", "Right", "Bottom" };
                            ui::combo("Text position", &thenwefuckin::visual::players::role_style::text_position[i - 5], positions, 4);
                        }
                        ui::slider("Font size", sizes[i], 8.f, 28.f, "%.0f");
                        if (t.background || (i == 0 && e.health_next_to_name)) {
                            ui::color("##text_background_color", t.background_color);
                            ui::checkbox("Background glow", &t.background_glow);
                            if (t.background_glow) {
                                ui::color("##text_background_glow_color", t.background_glow_color);
                                ui::slider("Background glow size", &t.background_glow_size, 1.f, 14.f, "%.1f");
                            }
                        }
                        ui::combo("Decoration", &e.text_deco[i], decorations, 3);
                        if (e.text_deco[i] == 0)
                            ui::slider("Outline size", &e.text_outline_thickness, 1.f, 3.f, "%.0f");
                        ui::checkbox("Gradient", &t.gradient);
                        if (t.gradient) {
                            ui::color("##esptextgradend", t.color_end);
                            ui::checkbox("Animated gradient", &t.animated);
                            if (t.animated) ui::slider("Animation speed", &t.speed, 0.1f, 10.f, "%.1f");
                        }
                    }
                    ui::end_panel();
                }
                else if (visualSettingsTab == 2)
                {
                    ui::begin_panel("Skeleton");

                    ui::checkbox("Outline", &S::skeleton_outline);
                    if (S::skeleton_outline) {
                        ui::color("##espskeloutline", S::skeleton_outline_color);
                        ui::slider("Outline thickness", &e.skeleton_outline_thickness, 1.f, 12.f, "%.1f");
                    }
                    ui::slider("Line thickness", &e.skeleton_thickness, 0.5f, 5.f, "%.1f");
                    ui::checkbox("Glow", &e.skeleton_glow);
                    if (e.skeleton_glow) {
                        ui::row("Glow color"); ui::color("##espskelglow", e.skeleton_glow_color);
                        ui::slider("Glow size", &e.skeleton_glow_size, 1.f, 12.f, "%.1f");
                    }
                    distOpt(2, "skel");
                    ui::end_panel();
                }
                else if (visualSettingsTab == 3)
                {
                    ui::begin_panel("Health Bar");

                    static const char* const healthModes[] = { "Default", "Gradient", "Static" };
                    ui::combo("Mode##healthbarmode", &S::health_bar_mode, healthModes, 3);
                    static const char* const healthPositions[] = { "Top", "Left", "Right", "Bottom" };
                    ui::combo("Bar position", &e.health_position, healthPositions, 4);

                    ui::checkbox("Health percentage", &S::health_text);
                    ui::checkbox("Follow healthbar", &S::health_follow_bar);
                    ui::checkbox("Next to name", &e.health_next_to_name);
                    if (e.health_next_to_name) {
                        ui::checkbox("Value color", &e.health_name_dynamic_color);
                        ui::checkbox("Heart", &e.health_name_show_heart);
                        if (e.health_name_show_heart)
                            ui::color("##health_name_heart_color", e.health_heart_color);
                    }
                    static const char* const kHealthSuffixItems[] = { "HP", "%", "Number only" };
                    ui::combo("Health suffix", &S::health_suffix_mode, kHealthSuffixItems, 3);
                    ui::checkbox("Outline", &S::health_outline);
                    if (S::health_outline) ui::color("##esphealthoutline", S::health_outline_color);
                    ui::slider("Bar thickness", &e.health_thickness, 1.f, 10.f, "%.0f");
                    ui::checkbox("Glow##healthglow", &e.health_glow);
                    if (e.health_glow) {
                        ui::checkbox("Match color", &e.health_glow_match_bar);
                        if (!e.health_glow_match_bar) {
                            ui::row("Custom glow color"); ui::color("##esphealthglowcol", e.health_glow_color);
                        }
                        ui::slider("Glow size##healthglowsz", &e.health_glow_size, 1.f, 12.f, "%.0f");
                    }
                    distOpt(3, "health");
                    ui::end_panel();
                }
                else if (visualSettingsTab == 4)
                {
                    ui::begin_panel("Chams");

                    static const char* const chamsModes[] = { "Edges", "Parts", "Unified" };
                    ui::combo("Style", &e.chams_mode, chamsModes, 3);
                    ui::slider("Line thickness", &e.chams_thickness, 0.5f, 6.f, "%.1f");
                    ui::checkbox("Fill", &e.chams_fill);
                    if (e.chams_fill) { ui::row("Fill color"); ui::color("##espchamsfill", e.chams_fill_color); }
                    ui::checkbox("Glow", &e.chams_glow);
                    if (e.chams_glow) ui::slider("Glow size", &e.chams_glow_size, 1.f, 12.f, "%.1f");
                    distOpt(1, "chams");
                    ui::end_panel();
                }
                else if (visualSettingsTab == 5)
                {
                    ui::begin_panel("Indicators", indicatorTabs, 3, &indicatorTab);
                    if (indicatorTab == 0) {

                        ui::checkbox("Outline", &S::tracer_outline);
                        if (S::tracer_outline) ui::color("##esptraceroutline", S::tracer_outline_color);
                        ui::slider("Thickness", &S::tracer_thickness, 0.5f, 6.f, "%.1f");
                        static const char* const origins[] = { "Bottom", "Top", "Mouse", "Center" };
                        ui::combo("Origin", &S::tracer_origin, origins, 4);
                        ui::checkbox("Tracer glow", &e.tracer_glow);
                        if (e.tracer_glow) {
                            ui::row("Glow color"); ui::color("##esptracerglow", e.tracer_glow_color);
                            ui::slider("Glow size", &e.tracer_glow_size, 1.f, 14.f, "%.1f");
                        }
                        distOpt(9, "tracer");
                    }
                    else if (indicatorTab == 1) {

                        ui::checkbox("Outline", &S::oof_outline);
                        if (S::oof_outline) ui::color("##espoofoutline", S::oof_outline_color);
                        static const char* const arrowStyles[] = { "Arrow", "Triangle", "Chevron" };
                        ui::combo("Arrow style", &S::oof_arrow_style, arrowStyles, 3);
                        ui::slider("Arrow size", &S::oof_size, 5.f, 80.f, "%.0f");
                        ui::slider("Arrow radius", &S::oof_radius, 30.f, 420.f, "%.0f");
                        ui::checkbox("Blink", &e.arrow_blink);
                        if (e.arrow_blink) ui::slider("Blink speed", &e.arrow_blink_speed, 0.2f, 6.f, "%.1f");
                        ui::checkbox("Show names##oof", &S::oof_names);
                        if (S::oof_names) ui::color("##espoofname", S::oof_name_color);
                        ui::checkbox("Show health", &S::oof_health);
                        if (S::oof_health) ui::color("##espoofhealth", S::oof_health_color);
                        ui::checkbox("Show distance##oof", &S::oof_distance);
                        if (S::oof_distance) ui::color("##espoofdist", S::oof_distance_color);
                        ui::checkbox("Profile picture", &S::oof_avatar);
                    }
                    else {

                        static const char* const headStyles[] = { "Circle / FOV ring", "Cross +" };
                        ui::combo("Style", &e.headdot_style, headStyles, 2);
                        if (e.headdot_style == 0) ui::checkbox("Filled", &S::headdot_fill);
                        ui::checkbox("Outline", &S::headdot_outline);
                        if (S::headdot_outline) ui::color("##head_outline_col", S::headdot_outline_color);
                        ui::checkbox("Glow", &e.headdot_glow);
                        if (e.headdot_glow) ui::slider("Glow size##head", &e.headdot_glow_size, 1.f, 12.f, "%.1f");
                        ui::slider("Head marker radius", &S::headdot_thickness, 1.f, 14.f, "%.1f");
                        distOpt(8, "head");
                    }
                    ui::end_panel();
                }
                else if (visualSettingsTab == 6)
                {
                    ui::begin_panel("Player Avatars");

                    ui::slider("Avatar size", &e.avatar_size, 12.f, 64.f, "%.0f");
                    ui::checkbox("Outline", &e.avatar_outline);
                    if (e.avatar_outline) ui::color("##avoutline", e.avatar_outline_color);
                    ui::row("Background"); ui::color("##avbg", e.avatar_bg_color);
                    ui::checkbox("Glow", &e.avatar_glow);
                    if (e.avatar_glow) {
                        ui::row("Glow color"); ui::color("##avglow", e.avatar_glow_color);
                        ui::slider("Glow size", &e.avatar_glow_size, 1.f, 20.f, "%.1f");
                    }
                    ui::checkbox("Show in player list", &e.player_list_avatars);
                    ui::end_panel();
                }
            }
            else if (g_activeTab == 2)
            {
                static int worldEnvTab = 0, worldEffectTab = 0;
                static const char* const envTabs[] = { "Time", "Fog", "Exposure", "Ambient" };
                static const char* const effectsTabs[] = { "Fullbright", "Night", "Shadows", "Grass" };
                ui::column(0);
                ui::begin_panel("Environment", envTabs, 4, &worldEnvTab);
                if (worldEnvTab == 0)
                {
                    ui::checkbox("Time changer", &S::time_enabled);
                    ui::keybind("##time_key", &S::time_key, &S::time_key_mode);
                    ui::slider("Time", &S::time_value, 0.0f, 24.0f, "%.1f");
                }
                else if (worldEnvTab == 1)
                {
                    ui::checkbox("Fog", &S::world_fog_enabled);
                    ui::keybind("##fog_key", &S::world_fog_key, &S::world_fog_key_mode);
                    ui::slider("Start##fog", &S::world_fog_start, 0.0f, 2000.0f, "%.0f");
                    ui::slider("End##fog", &S::world_fog_end, 0.0f, 5000.0f, "%.0f");
                    ui::color("##col_fog", S::world_fog_color);
                }
                else if (worldEnvTab == 2)
                {
                    ui::checkbox("Exposure", &S::world_exposure_enabled);
                    ui::keybind("##exposure_key", &S::world_exposure_key, &S::world_exposure_key_mode);
                    ui::slider("Exposure", &S::world_exposure_value, -5.0f, 5.0f, "%.2f");
                }
                else
                {
                    ui::checkbox("Ambient", &S::ambient_enabled);
                    ui::keybind("##ambient_key", &S::ambient_key, &S::ambient_key_mode);
                    ui::color("##col_ambient", S::ambient_color);
                }
                ui::end_panel();
                ui::column(1);
                ui::begin_panel("World Effects", effectsTabs, 4, &worldEffectTab);
                if (worldEffectTab == 0)
                {
                    ui::checkbox("Fullbright", &S::fullbright_enabled);
                    ui::keybind("##fullbright_key", &S::fullbright_key, &S::fullbright_key_mode);
                    ui::slider("Brightness", &S::fullbright_value, 1.0f, 5.0f, "%.1f");
                }
                else if (worldEffectTab == 1)
                {
                    ui::checkbox("Night mode", &S::night_enabled);
                    ui::keybind("##night_key", &S::night_key, &S::night_key_mode);
                    ui::slider("Darkness", &S::night_level, 0.0f, 1.0f, "%.2f");
                }
                else if (worldEffectTab == 2)
                {
                    ui::checkbox("No shadows", &S::noshadow_enabled);
                    ui::keybind("##noshadow_key", &S::noshadow_key, &S::noshadow_key_mode);
                    ui::slider("Softness", &S::shadow_softness, 0.0f, 1.0f, "%.2f");
                }
                else
                {
                    ui::checkbox("No grass", &S::nograss_enabled);
                    ui::keybind("##nograss_key", &S::nograss_key, &S::nograss_key_mode);
                    ui::slider("Height##grass", &S::grass_value, 0.0f, 3.0f, "%.2f");
                }
                ui::end_panel();
            }
            else if (g_activeTab == 3)
            {
                ui::column(0);
                static int movementSubtab = 0;
                static const char* const movementSubtabs[] = { "Movement", "Camera", "Utility" };
                ui::begin_panel("Movement", movementSubtabs, 3, &movementSubtab);
                if (movementSubtab == 0)
                {

                    ui::checkbox("Walkspeed", &S::walkspeed_enabled);

                    ui::keybind("##walkspeed_key", &S::walkspeed_key, &S::walkspeed_key_mode);
                    ui::slider("Speed##walkspeed", &S::walkspeed_value, 8.0f, 250.0f, "%.0f");
                    ui::checkbox("Jump power", &S::jumppower_enabled);

                    ui::keybind("##jumppower_key", &S::jumppower_key, &S::jumppower_key_mode);
                    ui::slider("Power##jump", &S::jumppower_value, 10.0f, 300.0f, "%.0f");
                    ui::checkbox("Gravity", &S::gravity_enabled);

                    ui::keybind("##gravity_key", &S::gravity_key, &S::gravity_key_mode);
                    ui::slider("Gravity##val", &S::gravity_value, 0.0f, 1000.0f, "%.1f");
                    ui::checkbox("No fall damage", &S::nofall_enabled);

                    ui::keybind("##nofall_key", &S::nofall_key, &S::nofall_key_mode);
                    ui::slider("Max fall speed", &S::nofall_value, 0.0f, 200.0f, "%.0f");
                }
                else if (movementSubtab == 1)
                {
                    ui::checkbox("Camera FOV", &S::fov_enabled);

                    ui::keybind("##fov_key", &S::fov_key, &S::fov_key_mode);
                    ui::slider("FOV##camera", &S::fov_value, 30.0f, 120.0f, "%.0f");
                    ui::checkbox("Zoom", &S::zoom_enabled);

                    ui::keybind("##zoom_key", &S::zoom_key, &S::zoom_key_mode);
                    ui::slider("Zoom##val", &S::zoom_value, 5.0f, 60.0f, "%.0f");
                    ui::checkbox("Noclip", &S::noclip_enabled);

                    ui::keybind("##noclip_key", &S::noclip_key, &S::noclip_key_mode);
                    ui::checkbox("Fly", &S::fly_enabled);

                    ui::keybind("##fly_key", &S::fly_key, &S::fly_key_mode);
                    ui::slider("Speed##fly", &S::fly_speed, 5.0f, 500.0f, "%.0f");
                    ui::checkbox("Freecam", &S::freecam_enabled);

                    ui::keybind("##freecam_key", &S::freecam_key, &S::freecam_key_mode);
                    ui::slider("Speed##freecam", &S::freecam_speed, 5.0f, 500.0f, "%.0f");
                    ui::slider("Sensitivity##freecam", &S::freecam_sensitivity, 0.0005f, 0.01f, "%.4f");
                }
                else
                {
                    ui::checkbox("Hip height", &S::hipheight_enabled);

                    ui::keybind("##hipheight_key", &S::hipheight_key, &S::hipheight_key_mode);
                    ui::slider("Height##hip", &S::hipheight_value, 0.0f, 20.0f, "%.1f");
                    ui::checkbox("Infinite jump", &S::infjump_enabled);

                    ui::keybind("##infjump_key", &S::infjump_key, &S::infjump_key_mode);
                    ui::checkbox("Anti-AFK", &S::antiafk_enabled);
                    ui::slider("Minutes##afk", &S::antiafk_interval, 1.0f, 15.0f, "%.0f");
                }
                ui::end_panel();
                ui::column(1);
                ui::begin_panel("Hitsound");
                ui::checkbox("Hitsound", &S::hitsound_enabled);
                {
                    std::vector<std::string> sndList = thenwefuckin::misc::hitsound::get_sound_list();
                    const char* sndItems[64];
                    char sndBuf[64][64];
                    int sndCount = (int)sndList.size();
                    if (sndCount > 64) sndCount = 64;
                    for (int i = 0; i < sndCount; i++)
                    {
                        snprintf(sndBuf[i], sizeof(sndBuf[i]), "%s", sndList[i].c_str());
                        sndItems[i] = sndBuf[i];
                    }
                    if (sndCount == 0)
                    {
                        sndItems[0] = "-";
                        sndCount = 1;
                    }
                    if (S::hitsound_selected < 0 || S::hitsound_selected >= sndCount) S::hitsound_selected = 0;
                    ui::combo("Sound", &S::hitsound_selected, sndItems, sndCount);
                    static const char* const hitsoundmode_items[] = { "On damage", "On shoot" };
                    ui::combo("Mode##hitsound", &S::hitsound_mode, hitsoundmode_items, 2);
                    ui::slider("Volume##hitsound", &S::hitsound_volume, 0.0f, 100.0f, "%.0f");
                    if (ImGui::Button("Play")) thenwefuckin::misc::hitsound::play();
                    ImGui::SameLine();
                    if (ImGui::Button("Folder")) thenwefuckin::misc::hitsound::open_folder();
                    ImGui::SameLine();
                    if (ImGui::Button("Refresh")) thenwefuckin::misc::hitsound::refresh_sounds();
                }
                ui::end_panel();
                ui::begin_panel("Custom Crosshair");
                ui::checkbox("Enable custom crosshair", &g_customCrosshair);
                ui::checkbox("Follow mouse", &g_crosshairFollowMouse);
                static const char* const crosshairTypes[] = { "Plus", "T shape", "X shape" };
                ui::combo("Shape", &g_crosshairShape, crosshairTypes, 3);
                ui::checkbox("Center dot", &g_crosshairDot);
                if (g_crosshairDot)
                {
                    static const char* const dotTypes[] = { "Circle", "Diamond", "Square", "Triangle" };
                    ui::combo("Dot shape", &g_crosshairDotShape, dotTypes, 4);
                    ui::slider("Dot size", &g_crosshairDotSize, 1.0f, 6.0f, "%.0f px");
                }
                ui::row("Primary color"); ui::color("##crosshair_primary", &g_crosshairColor.x);
                ui::checkbox("Gradient", &g_crosshairGradient);
                if (g_crosshairGradient)
                {
                    ui::row("Second color"); ui::color("##crosshair_secondary", &g_crosshairSecondColor.x);
                }
                ui::checkbox("Outline", &g_crosshairOutline);
                ui::checkbox("Glow", &g_crosshairGlow);
                if (g_crosshairGlow)
                    ui::slider("Glow intensity##crosshair", &g_crosshairGlowIntensity, 0.0f, 2.5f, "%.2f");
                ui::checkbox("Spin", &g_crosshairSpin);
                if (g_crosshairSpin)
                    ui::slider("Rotation speed", &g_crosshairSpinSpeed, 5.0f, 360.0f, "%.0f deg/s");
                ui::slider("Gap", &g_crosshairGap, 0.0f, 25.0f, "%.0f px");
                ui::slider("Arm length", &g_crosshairLength, 2.0f, 30.0f, "%.0f px");
                ui::slider("Thickness", &g_crosshairThickness, 1.0f, 6.0f, "%.1f px");
                ui::checkbox("Show target name + health", &g_crosshairShowTarget);
                ui::checkbox("Show custom label", &g_crosshairShowText);
                if (g_crosshairShowText)
                    ui::input("##crosshair_label", g_crosshairText, sizeof(g_crosshairText), "Text below crosshair...");
                if (g_crosshairShowText || g_crosshairShowTarget) {
                    ui::checkbox("Match ESP name text style", &g_crosshairLabelMatchName);
                    if (!g_crosshairLabelMatchName) {
                        std::vector<const char*> fontLabels;
                        for (int i = 0;i < 5;++i) fontLabels.push_back(MatchaMenuFonts::labels[i]);
                        for (const auto& item : g_documentFonts) fontLabels.push_back(item.label.c_str());
                        g_crosshairLabelFont = std::clamp(g_crosshairLabelFont, 0, (int)fontLabels.size() - 1);
                        ui::combo("Label font", &g_crosshairLabelFont, fontLabels.data(), (int)fontLabels.size());
                        if (ImGui::SmallButton("Folder##crosshair_font")) OpenFontsFolder();
                        ui::slider("Label size", &g_crosshairLabelFontSize, 8.0f, 40.0f, "%.0f");
                        ui::checkbox("Label gradient", &g_crosshairLabelGradient);
                        if (g_crosshairLabelGradient) ui::color("##crosshair_label_gradient", g_crosshairLabelGradientEnd);
                    }
                }
                ui::end_panel();
            }
            else if (g_activeTab == 4)
            {
                ui::column(0);
                ui::begin_panel("Menu Customization");
                static const char* const theme_preset_items[] = { "Midnight Rose", "Cyan", "Purple", "Mint", "Red", "Amber", "Halloween" };
                int themePreset = 0;
                for (int k = 0; k < 7; ++k) if (g_themeMask & (1 << k)) { themePreset = k; break; }
                if (ui::combo("Theme preset", &themePreset, theme_preset_items, 7))
                {
                    ApplyThemePalette(themePreset);
                    g_themeMask = 1 << themePreset;
                }
                ui::section("Palette and colors");
                ui::row("Accent / glow"); ui::color("##accent_settings", &g_accent1.x);
                ui::row("Window background"); ui::color("##window_settings", &g_colFrame.x);
                ui::row("Sections"); ui::color("##panel_settings", &g_colGroup.x);
                ui::row("Header and footer"); ui::color("##chrome_settings", &g_colChrome.x);
                ui::row("Controls"); ui::color("##control_settings", &g_colCtrl.x);
                ui::row("Control hover"); ui::color("##ctrl_hover_settings", &g_colCtrlHov.x);
                ui::row("Control outlines"); ui::color("##ctrl_border_settings", &g_colControlBorder.x);
                ui::row("Window border"); ui::color("##window_border_settings", &g_colBorder.x);
                ui::row("Text"); ui::color("##text_settings", &g_colText.x);
                ui::checkbox("Text gradient", &g_textGradient);
                if (g_textGradient)
                {
                    ui::row("Text gradient end"); ui::color("##text_gradient_end", &g_textGradientSecond.x);
                }
                ui::separator();
                ui::section("Gradients");
                ui::section("Accent gradient");
                ui::checkbox("Accent gradient", &g_accentGradient);
                if (g_accentGradient)
                {
                    ui::row("Accent start"); ui::color("##accent_start_gradient", &g_accent1.x);
                    ui::row("Accent end"); ui::color("##accent_end_gradient", &g_accentSecond.x);
                }
                ui::section("Background gradient");
                ui::checkbox("Background gradient", &g_menuGradient);
                if (g_menuGradient)
                {
                    ui::row("Background top"); ui::color("##background_gradient_start", &g_backgroundGradientTop.x);
                    ui::row("Background bottom"); ui::color("##background_gradient_end", &g_backgroundGradientBottom.x);
                }
                ui::section("Section gradient");
                ui::checkbox("Section gradient", &g_sectionGradient);
                if (g_sectionGradient)
                {
                    ui::row("Section top"); ui::color("##section_gradient_start", &g_sectionGradientTop.x);
                    ui::row("Section bottom"); ui::color("##section_gradient_end", &g_sectionGradientBottom.x);
                }
                if (g_menuGradient || g_sectionGradient)
                    ui::slider("Gradient intensity", &g_gradientStrength, 0.0f, 1.0f, "%.2f");
                ui::spacing(UiPx(5.0f));
                if (ui::button("Restore Midnight Rose"))
                {
                    ApplyThemePalette(0); g_themeMask = 1;

                }
                ui::end_panel();

                ui::begin_panel("Layout & Effects");
                {
                    std::vector<const char*> fontLabels;
                    fontLabels.reserve(5 + g_documentFonts.size());
                    for (int i = 0; i < 5; ++i) fontLabels.push_back(MatchaMenuFonts::labels[i]);
                    for (const auto& customFont : g_documentFonts) fontLabels.push_back(customFont.label.c_str());
                    g_menuFontChoice = std::clamp(g_menuFontChoice, 0, (int)fontLabels.size() - 1);
                    ui::combo("Menu font", &g_menuFontChoice, fontLabels.data(), (int)fontLabels.size());
                    if (ImGui::SmallButton("Folder##menu_font")) OpenFontsFolder();
                }
                ui::checkbox("Custom font sizing", &g_menuFontOverride);
                if (g_menuFontOverride)
                    ui::slider("Extra text pixels", &g_menuFontExtraPx, -2.0f, 5.0f, "%.0f px");
                ui::combo("Menu scale", &g_menuScaleChoice, kMenuScaleLabels, 5);
                g_menuScaleChoice = std::clamp(g_menuScaleChoice, 0, 4);
                ui::separator();
                ui::section("Effects");
                ui::checkbox("Glow outline", &g_menuGlow);
                if (g_menuGlow) ui::slider("Glow intensity", &g_glowIntensity, 0.0f, 2.0f, "%.2f");
                ui::checkbox("Hover glow", &g_hoverOutlineGlow);
                if (g_hoverOutlineGlow)
                    ui::slider("Hover intensity", &g_hoverGlowIntensity, 0.0f, 2.5f, "%.2f");
                ui::checkbox("Transparency", &g_menuTransparency);
                ui::checkbox("Blur", &g_overlayBlur);
                if (g_overlayBlur)
                    ui::slider("Blur strength", &g_overlayDimStrength, 0.10f, 0.50f, "%.2f");
                ui::checkbox("Text outline", &g_textOutline);
                ui::end_panel();

                ui::column(1);
                ui::begin_panel("HUD & Overlays");
                ui::section("On-screen information");
                ui::checkbox("Watermark", &g_watermark);
                ui::checkbox("Show FPS", &g_watermarkFps);
                ui::checkbox("Show players", &g_watermarkPlayers);
                ui::checkbox("Show date", &g_watermarkDate);
                ui::checkbox("Keybind list", &g_keybinds);
                ui::section("Target HUD");
                ui::checkbox("Target HUD", &S::target_hud_enabled);
                ui::checkbox("Target HUD glow", &S::target_hud_glow);
                if (S::target_hud_glow)
                {
                    ui::row("Glow color"); ui::color("##target_hud_glow_color", S::target_hud_glow_color);
                }
                ui::section("Movement display");
                ui::checkbox("Movement display", &g_movement);
                ui::checkbox("Velocity", &g_movementVelocityOpt);
                ui::checkbox("Movement graph", &g_movementGraphOpt);
                ui::checkbox("Movement keys", &g_movementKeysOpt);
                ui::end_panel();

                ui::begin_panel("Performance & Advanced");
                ui::section("Rendering");
                ui::checkbox("Vertical Sync", &g_vsync);
                ui::checkbox("Streamproof", &g_streamProof);
                ui::slider("FPS cap (0 = off)", &g_fpsCap, 0, 1000);
                if (g_fpsCap > 0 && g_fpsCap < 30) g_fpsCap = 30;
                ui::section("Diagnostics");
                ui::checkbox("Debug logs", &g_internalDebug);
                ui::section("Menu");
                ui::row("Menu open/close key");
                { static int s_menuKeyModeFixed = 2; ui::keybind("##menu_toggle_key", &S::menu_toggle_key, &s_menuKeyModeFixed); }
                ui::section("World geometry");
                ui::checkbox("World geo", &S::world_geo_enabled);
                ui::row("World geo key");
                ui::keybind("##settings_geo_key", &S::world_geo_key, &S::world_geo_key_mode);
                ui::end_panel();
            }
            else if (g_activeTab == 5)
            {
                static bool initialized = false;
                if (!initialized) { RefreshConfigList(); initialized = true; }
                ui::column(0);
                ui::begin_panel("Saved configs");
                if (ui::button("Refresh configs")) RefreshConfigList();
                if (ImGui::BeginListBox("##config_list", ImVec2(-FLT_MIN, 260.0f)))
                {
                    for (int k = 0; k < (int)g_configFiles.size(); ++k)
                    {
                        const bool chosen = (g_configSelectedIdx == k);
                        if (ImGui::Selectable(g_configFiles[k].c_str(), chosen))
                        {
                            g_configSelectedIdx = k;
                            snprintf(g_configName, sizeof(g_configName), "%s", g_configFiles[k].c_str());
                        }
                        if (chosen) ImGui::SetItemDefaultFocus();
                    }
                    ImGui::EndListBox();
                }
                ui::end_panel();
                ui::column(1);
                ui::begin_panel("Configuration");
                ui::label("Config name");
                ui::input("##config_name_main", g_configName, sizeof(g_configName), "Enter config name...");
                static std::string configStatus;
                if (ui::button("Save")) { configStatus = SaveConfig(g_configName) ? "Saved" : "Save failed"; RefreshConfigList(); }
                if (ui::button("Load")) configStatus = LoadConfig(g_configName) ? "Loaded" : "Load failed";
                if (ui::button("Delete")) { configStatus = DeleteConfigFile(g_configName) ? "Deleted" : "Delete failed"; RefreshConfigList(); }
                if (ui::button("Export to clipboard")) configStatus = ExportConfig(g_configName) ? "Exported" : "Export failed";
                if (ui::button("Import from clipboard")) { configStatus = ImportConfig() ? "Imported" : "Import failed"; RefreshConfigList(); }
                ImGui::TextWrapped("%s", configStatus.c_str());
                ui::end_panel();
            }

            ImGui::SetCursorPos(ImVec2(0.0f, ImMax(ui::detail::bottom_max, 20.0f)));
            ImGui::Dummy(ImVec2(1.0f, 1.0f));
            ImGui::EndChild();


            {
                const float footerH = ImMax(UiPx(30.0f), 29.0f);
                const float footerFont = MenuChromeFontPx();
                dl->AddRectFilled(wp + ImVec2(1.0f, size.y - footerH),
                    wp + ImVec2(size.x - 1.0f, size.y - 1.0f), ChromeU32(),
                    UiPx(7.0f), ImDrawFlags_RoundCornersBottom);
                const float cy = size.y - footerH + (footerH - footerFont) * 0.5f;
                dl->AddCircleFilled(wp + ImVec2(UiPx(16.0f), size.y - footerH * 0.5f), ImMax(2.0f, UiPx(3.0f)), col::green);
                const char* leftFooter = "Cracked your mom";
                const char* build = __DATE__;
                const float leftW = menuFont->CalcTextSizeA(footerFont, FLT_MAX, 0.0f, leftFooter).x;
                const float rightW = menuFont->CalcTextSizeA(footerFont, FLT_MAX, 0.0f, build).x;
                const float leftX = UiPx(26.0f);
                const float rightX = size.x - rightW - UiPx(16.0f);
                dl->PushClipRect(wp + ImVec2(leftX, size.y - footerH),
                    wp + ImVec2(ImMax(leftX, rightX - 6.0f), size.y), true);
                DrawThemedText(dl, menuFont, footerFont, wp + ImVec2(leftX, cy), col::dim, leftFooter);
                dl->PopClipRect();
                if (size.x > leftW + rightW + UiPx(115.0f))
                {
                    const char* mid = "-?-";
                    const float midw = menuFont->CalcTextSizeA(footerFont, FLT_MAX, 0.0f, mid).x;
                    DrawThemedText(dl, menuFont, footerFont,
                        wp + ImVec2(size.x * 0.5f - midw * 0.5f, cy), col::faint, mid);
                }
                DrawThemedText(dl, menuFont, footerFont, wp + ImVec2(rightX, cy), col::dim, build);
            }

            ui::PopStyle();
            ImGui::SetWindowFontScale(1.0f);
            ImGui::PopFont();
        }
        ImGui::End();
        DrawHalloweenMascot();
        ImGui::PopStyleVar(3);
    }
    inline std::string CfgEscapeStr(const char* s)
    {
        std::string out;
        if (!s) return out;
        for (const char* p = s; *p; ++p)
        {
            unsigned char c = (unsigned char)*p;
            if (c == '\"') out += "\\\"";
            else if (c == '\\') out += "\\\\";
            else if (c == '\n') out += "\\n";
            else if (c == '\r') out += "\\r";
            else if (c == '\t') out += "\\t";
            else if (c < 0x20) { char b[8]; snprintf(b, sizeof(b), "\\u%04x", c); out += b; }
            else out += (char)c;
        }
        return out;
    }
    struct CfgJsonWriter
    {
        std::string s;
        bool first = true;
        void key(const char* k)
        {
            if (!first) s += ",";
            first = false;
            s += "\"";
            s += CfgEscapeStr(k);
            s += "\":";
        }
        void b(const char* k, bool v) { key(k); s += v ? "true" : "false"; }
        void i(const char* k, int v) { key(k); char b[32]; snprintf(b, sizeof(b), "%d", v); s += b; }
        void f(const char* k, double v) { key(k); char b[32]; snprintf(b, sizeof(b), "%.9g", v); s += b; }
        void str(const char* k, const char* v) { key(k); s += "\""; s += CfgEscapeStr(v ? v : ""); s += "\""; }
        void arr4(const char* k, const float v[4]) { key(k); char b[128]; snprintf(b, sizeof(b), "[%.9g,%.9g,%.9g,%.9g]", (double)v[0], (double)v[1], (double)v[2], (double)v[3]); s += b; }
        void arrB(const char* k, const bool* v, int n) { key(k); s += "["; for (int j = 0; j < n; ++j) { if (j) s += ","; s += v[j] ? "true" : "false"; } s += "]"; }
        void arrV2(const char* k, float x, float y) { key(k); char b[64]; snprintf(b, sizeof(b), "[%.9g,%.9g]", (double)x, (double)y); s += b; }
        std::string finish() { return "{" + s + "}"; }
    };
    struct CfgJsonDoc
    {
        std::unordered_map<std::string, std::string> kv;
        bool ok = false;
        static void skipWs(const char* t, size_t n, size_t& i) { while (i < n && (t[i] == ' ' || t[i] == '\t' || t[i] == '\n' || t[i] == '\r')) ++i; }
        static bool parseStr(const char* t, size_t n, size_t& i, std::string& out)
        {
            out.clear();
            if (i >= n || t[i] != '\"') return false;
            ++i;
            while (i < n)
            {
                char c = t[i];
                if (c == '\"') { ++i; return true; }
                if (c == '\\' && i + 1 < n)
                {
                    char e = t[i + 1];
                    if (e == '\"') out += '\"';
                    else if (e == '\\') out += '\\';
                    else if (e == 'n') out += '\n';
                    else if (e == 'r') out += '\r';
                    else if (e == 't') out += '\t';
                    else if (e == 'u' && i + 5 < n) { i += 6; continue; }
                    else out += e;
                    i += 2;
                    continue;
                }
                out += c;
                ++i;
            }
            return false;
        }
        static bool parseVal(const char* t, size_t n, size_t& i, std::string& out, bool& wasStr)
        {
            out.clear();
            wasStr = false;
            if (i >= n) return false;
            if (t[i] == '\"') { wasStr = true; return parseStr(t, n, i, out); }
            if (t[i] == '[')
            {
                size_t start = i;
                int depth = 0;
                bool instr = false;
                while (i < n)
                {
                    char c = t[i];
                    if (instr)
                    {
                        if (c == '\\') { i += 2; continue; }
                        if (c == '\"') instr = false;
                        ++i;
                        continue;
                    }
                    if (c == '\"') instr = true;
                    else if (c == '[') ++depth;
                    else if (c == ']') { --depth; ++i; if (depth == 0) break; continue; }
                    ++i;
                }
                if (depth != 0) return false;
                out.assign(t + start, i - start);
                return true;
            }
            size_t start = i;
            while (i < n && t[i] != ',' && t[i] != '}' && t[i] != '\n' && t[i] != '\r') ++i;
            while (i > start && (t[i - 1] == ' ' || t[i - 1] == '\t')) --i;
            out.assign(t + start, i - start);
            return !out.empty();
        }
        bool parse(const std::string& text)
        {
            kv.clear();
            ok = false;
            const char* t = text.c_str();
            size_t n = text.size(), i = 0;
            skipWs(t, n, i);
            if (i >= n || t[i] != '{') return false;
            ++i;
            for (;;)
            {
                skipWs(t, n, i);
                if (i >= n) return false;
                if (t[i] == '}') { ++i; ok = true; return true; }
                std::string k;
                if (!parseStr(t, n, i, k)) return false;
                skipWs(t, n, i);
                if (i >= n || t[i] != ':') return false;
                ++i;
                skipWs(t, n, i);
                std::string v;
                bool wasStr = false;
                if (!parseVal(t, n, i, v, wasStr)) return false;
                kv[k] = v;
                skipWs(t, n, i);
                if (i < n && t[i] == ',') { ++i; continue; }
            }
        }
        const std::string* find(const char* k) const
        {
            auto it = kv.find(k ? k : "");
            return (it == kv.end()) ? nullptr : &it->second;
        }
        bool getBool(const char* k, bool& out) const
        {
            const std::string* v = find(k);
            if (!v || v->empty()) return false;
            if (*v == "true" || *v == "1") { out = true; return true; }
            if (*v == "false" || *v == "0") { out = false; return true; }
            char* end = nullptr;
            long n = strtol(v->c_str(), &end, 10);
            if (end == v->c_str()) return false;
            out = (n != 0);
            return true;
        }
        bool getInt(const char* k, int& out) const
        {
            const std::string* v = find(k);
            if (!v || v->empty()) return false;
            char* end = nullptr;
            long n = strtol(v->c_str(), &end, 10);
            if (end == v->c_str()) return false;
            out = (int)n;
            return true;
        }
        bool getFloat(const char* k, float& out) const
        {
            const std::string* v = find(k);
            if (!v || v->empty()) return false;
            char* end = nullptr;
            double d = strtod(v->c_str(), &end);
            if (end == v->c_str()) return false;
            out = (float)d;
            return true;
        }
        bool getStr(const char* k, char* out, size_t max_l) const
        {
            const std::string* v = find(k);
            if (!v || max_l == 0) return false;
            size_t l = v->size();
            if (l >= max_l) l = max_l - 1;
            memcpy(out, v->data(), l);
            out[l] = '\0';
            return true;
        }
        bool getNumArr(const char* k, float* out, int n) const
        {
            const std::string* v = find(k);
            if (!v || v->empty() || (*v)[0] != '[') return false;
            const char* s = v->c_str() + 1;
            for (int j = 0; j < n; ++j)
            {
                while (*s == ' ' || *s == '\t') ++s;
                if (*s == ']' || *s == '\0') return j > 0;
                char* end = nullptr;
                double d = strtod(s, &end);
                if (end == s) return j > 0;
                out[j] = (float)d;
                s = end;
                while (*s == ' ' || *s == '\t') ++s;
                if (*s == ',') ++s;
            }
            return true;
        }
        bool getBoolArr(const char* k, bool* out, int n) const
        {
            const std::string* v = find(k);
            if (!v || v->empty() || (*v)[0] != '[') return false;
            const char* s = v->c_str() + 1;
            for (int j = 0; j < n; ++j)
            {
                while (*s == ' ' || *s == '\t') ++s;
                if (*s == ']' || *s == '\0') return j > 0;
                if (strncmp(s, "true", 4) == 0) { out[j] = true; s += 4; }
                else if (strncmp(s, "false", 5) == 0) { out[j] = false; s += 5; }
                else
                {
                    char* end = nullptr;
                    long num = strtol(s, &end, 10);
                    if (end == s) return j > 0;
                    out[j] = (num != 0);
                    s = end;
                }
                while (*s == ' ' || *s == '\t') ++s;
                if (*s == ',') ++s;
            }
            return true;
        }
    };
    inline void GetDesktopConfigDir(char* out_path, size_t max_len)
    {
        char desktop[MAX_PATH] = "";
        if (SHGetFolderPathA(nullptr, CSIDL_DESKTOPDIRECTORY, nullptr, 0, desktop) != S_OK)
        {
            char user_prof[MAX_PATH] = "";
            GetEnvironmentVariableA("USERPROFILE", user_prof, sizeof(user_prof));
            if (user_prof[0] != '\0')
            {
                snprintf(desktop, sizeof(desktop), "%s\\Desktop", user_prof);
            }
            else
            {
                snprintf(desktop, sizeof(desktop), ".");
            }
        }
        snprintf(out_path, max_len, "%s\\saved-configs", desktop);
        CreateDirectoryA(out_path, nullptr);
    }
    inline std::vector<std::string> g_configFiles;
    inline int g_configSelectedIdx = 0;
    inline void RefreshConfigList()
    {
        g_configFiles.clear();
        char dir[MAX_PATH];
        GetDesktopConfigDir(dir, sizeof(dir));
        char search_pattern[MAX_PATH];
        snprintf(search_pattern, sizeof(search_pattern), "%s\\*.json", dir);
        WIN32_FIND_DATAA fd;
        HANDLE hFind = FindFirstFileA(search_pattern, &fd);
        if (hFind != INVALID_HANDLE_VALUE)
        {
            do
            {
                if (!(fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY))
                {
                    std::string fname = fd.cFileName;
                    size_t dot = fname.rfind(".json");
                    if (dot != std::string::npos)
                    {
                        fname = fname.substr(0, dot);
                    }
                    if (!fname.empty())
                    {
                        g_configFiles.push_back(fname);
                    }
                }
            } while (FindNextFileA(hFind, &fd));
            FindClose(hFind);
        }
        if (g_configFiles.empty())
        {
            g_configFiles.push_back("default");
        }
        if (g_configSelectedIdx < 0) g_configSelectedIdx = 0;
        if (g_configSelectedIdx >= (int)g_configFiles.size())
        {
            g_configSelectedIdx = 0;
        }
    }
    inline bool DeleteConfigFile(const char* name)
    {
        if (!name || name[0] == '\0')
        {
            return false;
        }
        char dir[MAX_PATH];
        GetDesktopConfigDir(dir, sizeof(dir));
        char file_name[128];
        if (strstr(name, ".json"))
        {
            snprintf(file_name, sizeof(file_name), "%s", name);
        }
        else
        {
            snprintf(file_name, sizeof(file_name), "%s.json", name);
        }
        char full_path[MAX_PATH];
        snprintf(full_path, sizeof(full_path), "%s\\%s", dir, file_name);
        BOOL ok = DeleteFileA(full_path);
        RefreshConfigList();
        return ok != FALSE;
    }
    inline std::string BuildConfigPayload(const char* name)
    {
        CfgJsonWriter j;
        j.str("type", "IsraelPaypalware");
        j.i("version", 1);
        j.str("name", (name && name[0] != '\0') ? name : "default");
        j.b("aim_enabled", S::aim_enabled);
        j.i("aim_key", S::aim_key);
        j.i("aim_key_mode", S::aim_key_mode);
        j.i("aim_method", S::aim_method);
        j.i("aim_part", S::aim_part);
        j.i("aim_parts_mask", S::aim_parts_mask);
        j.f("aim_mouse_sensitivity", S::aim_mouse_sensitivity);
        j.i("aim_priority", S::aim_priority);
        j.i("aim_priority_mode", S::aim_priority_mode);
        j.f("aim_fov", (double)S::aim_fov);
        j.b("aim_360", S::aim_360);
        j.b("aim_smoothing_enabled", S::aim_smoothing_enabled);
        j.f("aim_smoothing", (double)S::aim_smoothing);
        j.f("aim_smoothing_x", (double)S::aim_smoothing_x);
        j.f("aim_smoothing_y", (double)S::aim_smoothing_y);
        j.b("aim_show_fov", S::aim_show_fov);
        j.b("aim_fov_follow_cursor", thenwefuckin::visual::players::role_style::aim_fov_follow_cursor);
        j.b("aim_fov_fill", S::aim_fov_fill);
        j.b("aim_fov_outline", S::aim_fov_outline);
        j.b("aim_tracer_outline", S::aim_tracer_outline);
        j.i("aim_fov_style", S::aim_fov_style);
        j.b("aim_team_check", S::aim_team_check);
        j.b("aim_bots", S::aim_bots);
        j.b("aim_visible_check", S::aim_visible_check);
        j.b("aim_magicbullet", S::aim_magicbullet);
        j.b("aim_tracer", S::aim_tracer);
        j.f("aim_tracer_thickness", (double)S::aim_tracer_thickness);
        j.b("vis_team_check", S::vis_team_check);
        j.b("aim_health_check", S::aim_health_check);
        j.f("aim_health_value", (double)S::aim_health_value);
        j.b("aim_distance_check", S::aim_distance_check);
        j.f("aim_distance_value", (double)S::aim_distance_value);
        j.b("aim_autoshoot", S::aim_autoshoot);
        j.i("aim_autoshoot_key", S::aim_autoshoot_key);
        j.i("aim_autoshoot_key_mode", S::aim_autoshoot_key_mode);
        j.f("aim_autoshoot_delay", (double)S::aim_autoshoot_delay);
        j.b("aim_deadzone_enabled", S::aim_deadzone_enabled);
        j.i("aim_deadzone_min", S::aim_deadzone_min);
        j.i("aim_deadzone_max", S::aim_deadzone_max);
        j.b("aim_prediction", S::aim_prediction);
        j.i("aim_pred_mode", S::aim_pred_mode);
        j.f("aim_pred_height", (double)S::aim_pred_height);
        j.f("aim_pred_forward", (double)S::aim_pred_forward);
        j.f("aim_fallen_bv", (double)S::aim_fallen_bv);
        j.f("aim_fallen_grav", (double)S::aim_fallen_grav);
        j.i("aim_weapon", S::aim_weapon);

        j.b("esp_style_enabled", V::esp_style.enabled);
        j.i("esp_style_name_text_case", V::esp_style.name_text_case);
        j.f("esp_style_name_font_size", (double)V::esp_style.name_font_size);
        j.f("esp_style_distance_font_size", (double)V::esp_style.distance_font_size);
        j.f("esp_style_tool_font_size", (double)V::esp_style.tool_font_size);
        j.f("esp_style_team_font_size", (double)V::esp_style.team_font_size);
        j.f("esp_style_health_font_size", (double)V::esp_style.health_font_size);
        j.b("esp_style_box_fill_grad", V::esp_style.box_fill_grad);
        j.arr4("esp_style_box_fill_grad_top", V::esp_style.box_fill_grad_top);
        j.arr4("esp_style_box_fill_grad_bottom", V::esp_style.box_fill_grad_bottom);
        j.b("esp_style_corner_gradient", V::esp_style.corner_gradient);
        j.arr4("esp_style_corner_gradient_end", V::esp_style.corner_gradient_end);
        j.b("esp_style_corner_glow", V::esp_style.corner_glow);
        j.f("esp_style_corner_glow_size", (double)V::esp_style.corner_glow_size);
        j.arr4("esp_style_corner_glow_color", V::esp_style.corner_glow_color);
        for (int i = 0; i < 9; ++i)
            j.i(("esp_style_text_deco" + std::to_string(i)).c_str(), V::esp_style.text_deco[i]);
        j.b("esp_style_box_gradient_animated", V::esp_style.box_gradient_animated);
        j.f("esp_style_box_gradient_speed", (double)V::esp_style.box_gradient_speed);
        j.b("esp_style_box_gradient", V::esp_style.box_gradient);
        j.f("esp_style_box_gradient_angle", (double)V::esp_style.box_gradient_angle);
        j.arr4("esp_style_box_gradient_end", V::esp_style.box_gradient_end);
        j.f("esp_style_box_line_thickness", (double)V::esp_style.box_line_thickness);
        j.f("esp_style_box_corner_length", (double)V::esp_style.box_corner_length);
        j.b("esp_style_box_glow", V::esp_style.box_glow);
        j.f("esp_style_box_glow_size", (double)V::esp_style.box_glow_size);
        j.b("esp_style_avatar_enabled", V::esp_style.avatar_enabled);
        j.f("esp_style_avatar_size", (double)V::esp_style.avatar_size);
        j.b("esp_style_avatar_glow", V::esp_style.avatar_glow);
        j.f("esp_style_avatar_glow_size", (double)V::esp_style.avatar_glow_size);
        j.arr4("esp_style_avatar_glow_color", V::esp_style.avatar_glow_color);
        j.b("esp_style_avatar_outline", V::esp_style.avatar_outline);
        j.arr4("esp_style_avatar_outline_color", V::esp_style.avatar_outline_color);
        j.arr4("esp_style_avatar_bg_color", V::esp_style.avatar_bg_color);
        j.b("esp_style_player_list_avatars", V::esp_style.player_list_avatars);
        j.b("role_only_priority", thenwefuckin::visual::players::role_style::only_priority);
        j.b("role_only_whitelist", thenwefuckin::visual::players::role_style::only_whitelist);
        j.b("playerlist_only_priority", g_playersOnlyPriority);
        j.b("playerlist_only_whitelist", g_playersOnlyWhitelist);
        j.b("role_team_color_enabled", thenwefuckin::visual::players::role_style::team_color_enabled);
        j.b("role_show_team_text", thenwefuckin::visual::players::role_style::show_team_text);
        for (int k = 0;k < 4;++k) { j.f(("role_font_size_" + std::to_string(k)).c_str(), thenwefuckin::visual::players::role_style::font_size[k]); j.i(("role_text_position_" + std::to_string(k)).c_str(), thenwefuckin::visual::players::role_style::text_position[k]); }
        j.arr4("role_team_color", thenwefuckin::visual::players::role_style::team_color);
        j.b("role_show_friend_text", thenwefuckin::visual::players::role_style::show_friend_text);
        j.arr4("role_friend_color", thenwefuckin::visual::players::role_style::friend_color);
        j.b("role_show_priority_text", thenwefuckin::visual::players::role_style::show_priority_text);
        j.b("role_priority_override", thenwefuckin::visual::players::role_style::priority_override);
        j.arr4("role_priority_color", thenwefuckin::visual::players::role_style::priority_color);
        j.b("role_show_whitelist_text", thenwefuckin::visual::players::role_style::show_whitelist_text);
        j.b("role_whitelist_override", thenwefuckin::visual::players::role_style::whitelist_override);
        j.arr4("role_whitelist_color", thenwefuckin::visual::players::role_style::whitelist_color);
        { const std::string roleMap = thenwefuckin::visual::players::friends::serialize_user_roles(); j.str("player_role_map", roleMap.c_str()); }
        j.arr4("esp_style_box_glow_color", V::esp_style.box_glow_color);
        j.b("esp_style_chams", V::esp_style.chams);
        j.b("esp_style_chams_fill", V::esp_style.chams_fill);
        j.arr4("esp_style_chams_color", V::esp_style.chams_color);
        j.arr4("esp_style_chams_fill_color", V::esp_style.chams_fill_color);
        j.i("esp_style_chams_mode", V::esp_style.chams_mode);
        j.f("esp_style_chams_thickness", (double)V::esp_style.chams_thickness);
        j.b("esp_style_chams_glow", V::esp_style.chams_glow);
        j.f("esp_style_chams_glow_size", (double)V::esp_style.chams_glow_size);
        j.f("esp_style_skeleton_thickness", (double)V::esp_style.skeleton_thickness);
        j.f("esp_style_skeleton_outline_thickness", (double)V::esp_style.skeleton_outline_thickness);
        j.i("esp_health_position", V::esp_style.health_position);
        for (int k = 0;k < 4;++k) j.i(("esp_text_position_" + std::to_string(k)).c_str(), V::esp_style.text_position[k]);
        j.b("esp_style_skeleton_glow", V::esp_style.skeleton_glow);
        j.f("esp_style_skeleton_glow_size", (double)V::esp_style.skeleton_glow_size);
        j.arr4("esp_style_skeleton_glow_color", V::esp_style.skeleton_glow_color);
        j.f("esp_style_health_thickness", (double)V::esp_style.health_thickness);
        j.b("esp_style_health_hide_max", V::esp_style.health_hide_max);
        j.b("esp_style_health_next_to_name", V::esp_style.health_next_to_name);
        j.b("esp_style_health_name_dynamic_color", V::esp_style.health_name_dynamic_color);
        j.b("esp_style_health_name_show_heart", V::esp_style.health_name_show_heart);
        j.arr4("esp_style_health_heart_color", V::esp_style.health_heart_color);
        j.b("esp_style_health_glow_match_bar", V::esp_style.health_glow_match_bar);
        j.i("esp_style_headdot_style", V::esp_style.headdot_style);
        j.b("esp_style_headdot_glow", V::esp_style.headdot_glow);
        j.f("esp_style_headdot_glow_size", (double)V::esp_style.headdot_glow_size);
        j.b("esp_style_health_glow", V::esp_style.health_glow);
        j.f("esp_style_health_glow_size", (double)V::esp_style.health_glow_size);
        j.arr4("esp_style_health_glow_color", V::esp_style.health_glow_color);
        for (int i = 0; i < 10; ++i) { j.b(("esp_style_dist_on" + std::to_string(i)).c_str(), V::esp_style.dist_on[i]); j.f(("esp_style_dist_max" + std::to_string(i)).c_str(), (double)V::esp_style.dist_max[i]); }
        for (int i = 0; i < 9; ++i) j.i(("esp_style_tcase" + std::to_string(i)).c_str(), V::esp_style.text_el[i].tcase);
        j.b("esp_style_text_gradient", V::esp_style.text_gradient);
        for (int i = 0; i < 9; ++i) {
            auto& t = V::esp_style.text_el[i]; std::string k = "esp_style_text_el" + std::to_string(i);
            j.i((k + "_font").c_str(), t.font); j.b((k + "_grad").c_str(), t.gradient);
            j.arr4((k + "_end").c_str(), t.color_end); j.b((k + "_anim").c_str(), t.animated);
            j.f((k + "_speed").c_str(), (double)t.speed);
            j.b((k + "_bg").c_str(), t.background);
            j.arr4((k + "_bg_color").c_str(), t.background_color);
            j.b((k + "_bg_glow").c_str(), t.background_glow);
            j.arr4((k + "_bg_glow_color").c_str(), t.background_glow_color);
            j.f((k + "_bg_glow_size").c_str(), (double)t.background_glow_size);
        }
        j.arr4("esp_style_text_gradient_end", V::esp_style.text_gradient_end);
        j.i("esp_style_text_case", V::esp_style.text_case);
        j.b("esp_style_text_shadow", V::esp_style.text_shadow);
        j.f("esp_style_text_outline_thickness", (double)V::esp_style.text_outline_thickness);
        j.b("esp_style_tracer_glow", V::esp_style.tracer_glow);
        j.arr4("esp_style_tracer_glow_color", V::esp_style.tracer_glow_color);
        j.f("esp_style_tracer_glow_size", (double)V::esp_style.tracer_glow_size);
        j.b("esp_style_arrow_blink", V::esp_style.arrow_blink);
        j.f("esp_style_arrow_blink_speed", (double)V::esp_style.arrow_blink_speed);
        j.b("box_enabled", S::box_enabled);
        j.i("box_mode", S::box_mode);
        j.i("box_style", S::box_style);
        j.b("box_outline", S::box_outline);
        j.b("box_filled", S::box_filled);
        j.b("box_fill_gradient", S::box_fill_gradient);
        j.b("health_follow_bar", S::health_follow_bar);
        j.i("health_suffix_mode", S::health_suffix_mode);
        j.b("esp_anticrowd", S::esp_anticrowd);
        j.b("skeleton_enabled", S::skeleton_enabled);
        j.b("skeleton_outline", S::skeleton_outline);
        j.b("health_enabled", S::health_enabled);
        j.b("health_outline", S::health_outline);
        j.b("health_gradient", S::health_gradient);
        j.b("health_text", S::health_text);
        j.i("health_bar_mode", S::health_bar_mode);
        j.b("name_enabled", S::name_enabled);
        j.b("name_outline", S::name_outline);
        j.b("headdot_enabled", S::headdot_enabled);
        j.b("headdot_fill", S::headdot_fill);
        j.b("headdot_outline", S::headdot_outline);
        j.f("headdot_thickness", (double)S::headdot_thickness);
        j.b("distance_enabled", S::distance_enabled);
        j.b("distance_outline", S::distance_outline);
        j.f("visual_maxdist", (double)S::visual_maxdist);
        j.b("tool_enabled", S::tool_enabled);
        j.b("tool_outline", S::tool_outline);
        j.b("tool_distance_check", S::tool_distance_check);
        j.f("tool_distance_value", (double)S::tool_distance_value);
        j.b("flags_enabled", S::flags_enabled);
        j.b("flags_global", S::flags_global);
        j.b("flags_outline", S::flags_outline);
        j.b("flags_team", S::flags_team);
        j.b("flags_team_outline", S::flags_team_outline);
        j.b("flags_state", S::flags_state);
        j.b("flags_state_outline", S::flags_state_outline);
        j.b("flags_health", S::flags_health);
        j.b("flags_health_outline", S::flags_health_outline);
        j.arr4("flags_color", S::flags_color);
        j.arr4("flags_outline_color", S::flags_outline_color);
        j.arr4("flags_team_color", S::flags_team_color);
        j.arr4("flags_team_outline_color", S::flags_team_outline_color);
        j.arr4("flags_state_color", S::flags_state_color);
        j.arr4("flags_state_outline_color", S::flags_state_outline_color);
        j.arr4("flags_health_color", S::flags_health_color);
        j.arr4("flags_health_outline_color", S::flags_health_outline_color);
        j.b("tracer_enabled", S::tracer_enabled);
        j.b("tracer_outline", S::tracer_outline);
        j.i("tracer_origin", S::tracer_origin);
        j.f("tracer_thickness", (double)S::tracer_thickness);
        j.b("oof_enabled", S::oof_enabled);
        j.b("oof_outline", S::oof_outline);
        j.f("oof_size", (double)S::oof_size);
        j.f("oof_radius", (double)S::oof_radius);
        j.i("oof_arrow_style", S::oof_arrow_style);
        j.b("oof_names", S::oof_names);
        j.b("oof_health", S::oof_health);
        j.b("oof_distance", S::oof_distance);
        j.b("oof_avatar", S::oof_avatar);
        j.b("walkspeed_enabled", S::walkspeed_enabled);
        j.f("walkspeed_value", (double)S::walkspeed_value);
        j.i("walkspeed_key", S::walkspeed_key);
        j.i("walkspeed_key_mode", S::walkspeed_key_mode);
        j.b("jumppower_enabled", S::jumppower_enabled);
        j.f("jumppower_value", (double)S::jumppower_value);
        j.i("jumppower_key", S::jumppower_key);
        j.i("jumppower_key_mode", S::jumppower_key_mode);
        j.b("gravity_enabled", S::gravity_enabled);
        j.f("gravity_value", (double)S::gravity_value);
        j.i("gravity_key", S::gravity_key);
        j.i("gravity_key_mode", S::gravity_key_mode);
        j.b("nofall_enabled", S::nofall_enabled);
        j.f("nofall_value", (double)S::nofall_value);
        j.i("nofall_key", S::nofall_key);
        j.i("nofall_key_mode", S::nofall_key_mode);
        j.b("antiafk_enabled", S::antiafk_enabled);
        j.f("antiafk_interval", (double)S::antiafk_interval);
        j.b("hitsound_enabled", S::hitsound_enabled);
        j.i("hitsound_selected", S::hitsound_selected);
        j.i("hitsound_mode", S::hitsound_mode);
        j.f("hitsound_volume", (double)S::hitsound_volume);
        j.b("fov_enabled", S::fov_enabled);
        j.f("fov_value", (double)S::fov_value);
        j.i("fov_key", S::fov_key);
        j.i("fov_key_mode", S::fov_key_mode);
        j.b("zoom_enabled", S::zoom_enabled);
        j.f("zoom_value", (double)S::zoom_value);
        j.i("zoom_key", S::zoom_key);
        j.i("zoom_key_mode", S::zoom_key_mode);
        j.b("noclip_enabled", S::noclip_enabled);
        j.i("noclip_key", S::noclip_key);
        j.i("noclip_key_mode", S::noclip_key_mode);
        j.b("fly_enabled", S::fly_enabled);
        j.i("fly_key", S::fly_key);
        j.i("fly_key_mode", S::fly_key_mode);
        j.f("fly_speed", (double)S::fly_speed);
        j.b("freecam_enabled", S::freecam_enabled);
        j.i("freecam_key", S::freecam_key);
        j.i("freecam_key_mode", S::freecam_key_mode);
        j.f("freecam_speed", (double)S::freecam_speed);
        j.f("freecam_sensitivity", (double)S::freecam_sensitivity);
        j.b("hipheight_enabled", S::hipheight_enabled);
        j.f("hipheight_value", (double)S::hipheight_value);
        j.i("hipheight_key", S::hipheight_key);
        j.i("hipheight_key_mode", S::hipheight_key_mode);
        j.b("infjump_enabled", S::infjump_enabled);
        j.i("infjump_key", S::infjump_key);
        j.i("infjump_key_mode", S::infjump_key_mode);
        j.b("time_enabled", S::time_enabled);
        j.f("time_value", (double)S::time_value);
        j.i("time_key", S::time_key);
        j.i("time_key_mode", S::time_key_mode);
        j.b("night_enabled", S::night_enabled);
        j.i("night_key", S::night_key);
        j.i("night_key_mode", S::night_key_mode);
        j.f("night_level", (double)S::night_level);
        j.b("world_fog_enabled", S::world_fog_enabled);
        j.f("world_fog_start", (double)S::world_fog_start);
        j.f("world_fog_end", (double)S::world_fog_end);
        j.i("world_fog_key", S::world_fog_key);
        j.i("world_fog_key_mode", S::world_fog_key_mode);
        j.arr4("world_fog_color", S::world_fog_color);
        j.b("world_exposure_enabled", S::world_exposure_enabled);
        j.f("world_exposure_value", (double)S::world_exposure_value);
        j.i("world_exposure_key", S::world_exposure_key);
        j.i("world_exposure_key_mode", S::world_exposure_key_mode);
        j.b("fullbright_enabled", S::fullbright_enabled);
        j.f("fullbright_value", (double)S::fullbright_value);
        j.i("fullbright_key", S::fullbright_key);
        j.i("fullbright_key_mode", S::fullbright_key_mode);
        j.b("noshadow_enabled", S::noshadow_enabled);
        j.i("noshadow_key", S::noshadow_key);
        j.i("noshadow_key_mode", S::noshadow_key_mode);
        j.f("shadow_softness", (double)S::shadow_softness);
        j.b("nograss_enabled", S::nograss_enabled);
        j.i("nograss_key", S::nograss_key);
        j.i("nograss_key_mode", S::nograss_key_mode);
        j.f("grass_value", (double)S::grass_value);
        j.b("world_geo_enabled", S::world_geo_enabled);
        j.i("world_geo_key", S::world_geo_key);
        j.i("world_geo_key_mode", S::world_geo_key_mode);
        j.b("ambient_enabled", S::ambient_enabled);
        j.i("ambient_key", S::ambient_key);
        j.i("ambient_key_mode", S::ambient_key_mode);
        j.arr4("ambient_color", S::ambient_color);
        j.b("world_ore_enabled", S::world_ore_enabled);
        j.i("world_ore_key", S::world_ore_key);
        j.i("world_ore_key_mode", S::world_ore_key_mode);
        j.arrB("world_ore_name", S::world_ore_name, 3);
        j.arrB("world_ore_dist", S::world_ore_dist, 3);
        j.b("world_ore_stone", S::world_ore_stone);
        j.b("world_ore_phosphate", S::world_ore_phosphate);
        j.b("world_ore_metal", S::world_ore_metal);
        j.arr4("world_ore_stone_color", S::world_ore_stone_color);
        j.arr4("world_ore_phosphate_color", S::world_ore_phosphate_color);
        j.arr4("world_ore_metal_color", S::world_ore_metal_color);
        j.b("world_plant_enabled", S::world_plant_enabled);
        j.i("world_plant_key", S::world_plant_key);
        j.i("world_plant_key_mode", S::world_plant_key_mode);
        j.arrB("world_plant_sel", S::world_plant_sel, 7);
        j.arrB("world_plant_name", S::world_plant_name, 7);
        j.arrB("world_plant_dist", S::world_plant_dist, 7);
        {
            char k[48];
            for (int i = 0; i < 7; ++i) { snprintf(k, sizeof(k), "world_plant_color%d", i); j.arr4(k, S::world_plant_color[i]); }
        }
        j.b("world_bots_enabled", S::world_bots_enabled);
        j.i("world_bots_key", S::world_bots_key);
        j.i("world_bots_key_mode", S::world_bots_key_mode);
        j.arrB("world_bots_sel", S::world_bots_sel, 4);
        j.arrB("world_bots_box", S::world_bots_box, 4);
        j.arrB("world_bots_name", S::world_bots_name, 4);
        j.arrB("world_bots_dist", S::world_bots_dist, 4);
        {
            char k[48];
            for (int i = 0; i < 4; ++i) { snprintf(k, sizeof(k), "world_bots_color%d", i); j.arr4(k, S::world_bots_color[i]); }
        }
        j.b("world_animals_enabled", S::world_animals_enabled);
        j.i("world_animals_key", S::world_animals_key);
        j.i("world_animals_key_mode", S::world_animals_key_mode);
        j.arrB("world_animals_sel", S::world_animals_sel, 3);
        j.arrB("world_animals_name", S::world_animals_name, 3);
        j.arrB("world_animals_dist", S::world_animals_dist, 3);
        {
            char k[48];
            for (int i = 0; i < 3; ++i) { snprintf(k, sizeof(k), "world_animals_color%d", i); j.arr4(k, S::world_animals_color[i]); }
        }
        j.b("world_tools_enabled", S::world_tools_enabled);
        j.i("world_tools_key", S::world_tools_key);
        j.i("world_tools_key_mode", S::world_tools_key_mode);
        j.arrB("world_tools_sel", S::world_tools_sel, 7);
        j.arrB("world_tools_name", S::world_tools_name, 7);
        j.arrB("world_tools_dist", S::world_tools_dist, 7);
        {
            char k[48];
            for (int i = 0; i < 7; ++i) { snprintf(k, sizeof(k), "world_tools_color%d", i); j.arr4(k, S::world_tools_color[i]); }
        }
        j.b("world_crates_enabled", S::world_crates_enabled);
        j.i("world_crates_key", S::world_crates_key);
        j.i("world_crates_key_mode", S::world_crates_key_mode);
        j.arrB("world_crates_sel", S::world_crates_sel, 8);
        j.arrB("world_crates_name", S::world_crates_name, 8);
        j.arrB("world_crates_dist", S::world_crates_dist, 8);
        {
            char k[48];
            for (int i = 0; i < 8; ++i) { snprintf(k, sizeof(k), "world_crates_color%d", i); j.arr4(k, S::world_crates_color[i]); }
        }
        j.b("world_keycards_enabled", S::world_keycards_enabled);
        j.i("world_keycards_key", S::world_keycards_key);
        j.i("world_keycards_key_mode", S::world_keycards_key_mode);
        j.arrB("world_keycards_sel", S::world_keycards_sel, 5);
        j.arrB("world_keycards_name", S::world_keycards_name, 5);
        j.arrB("world_keycards_dist", S::world_keycards_dist, 5);
        {
            char k[48];
            for (int i = 0; i < 5; ++i) { snprintf(k, sizeof(k), "world_keycards_color%d", i); j.arr4(k, S::world_keycards_color[i]); }
        }
        j.arr4("box_color", S::box_color);
        j.arr4("box_outline_color", S::box_outline_color);
        j.arr4("box_fill_color", S::box_fill_color);
        j.arr4("box_fill_color2", S::box_fill_color2);
        j.arr4("skeleton_color", S::skeleton_color);
        j.arr4("skeleton_outline_color", S::skeleton_outline_color);
        j.arr4("health_color", S::health_color);
        j.arr4("health_outline_color", S::health_outline_color);
        j.arr4("health_low_color", S::health_low_color);
        j.arr4("health_high_color", S::health_high_color);
        j.arr4("name_color", S::name_color);
        j.arr4("name_outline_color", S::name_outline_color);
        j.arr4("headdot_color", S::headdot_color);
        j.arr4("headdot_outline_color", S::headdot_outline_color);
        j.arr4("distance_color", S::distance_color);
        j.arr4("distance_outline_color", S::distance_outline_color);
        j.arr4("tool_color", S::tool_color);
        j.arr4("tool_outline_color", S::tool_outline_color);
        j.arr4("tracer_color", S::tracer_color);
        j.arr4("tracer_outline_color", S::tracer_outline_color);
        j.arr4("oof_color", S::oof_color);
        j.arr4("oof_outline_color", S::oof_outline_color);
        j.arr4("oof_name_color", S::oof_name_color);
        j.arr4("oof_health_color", S::oof_health_color);
        j.arr4("oof_distance_color", S::oof_distance_color);
        j.arr4("aim_fov_color", S::aim_fov_color);
        j.arr4("aim_fov_outline_color", S::aim_fov_outline_color);
        j.arr4("aim_fov_fill_color", S::aim_fov_fill_color);
        j.arr4("aim_tracer_color", S::aim_tracer_color);
        j.arr4("aim_tracer_outline_color", S::aim_tracer_outline_color);
        j.str("user_name", g_textinput1);
        j.i("menu_font_choice", g_menuFontChoice);
        j.i("menu_scale_choice", g_menuScaleChoice);
        j.b("menu_transparency", g_menuTransparency);
        j.b("menu_glow", g_menuGlow);
        j.f("glow_intensity", g_glowIntensity);
        j.b("menu_gradient", g_menuGradient);
        j.b("section_gradient", g_sectionGradient);
        j.f("gradient_strength", g_gradientStrength);
        j.b("accent_gradient", g_accentGradient);
        j.b("text_gradient", g_textGradient);
        j.arr4("text_gradient_end", &g_textGradientSecond.x);
        j.arr4("accent_gradient_end", &g_accentSecond.x);
        j.arr4("background_gradient_start", &g_backgroundGradientTop.x);
        j.arr4("background_gradient_end", &g_backgroundGradientBottom.x);
        j.arr4("section_gradient_start", &g_sectionGradientTop.x);
        j.arr4("section_gradient_end", &g_sectionGradientBottom.x);
        j.b("hover_outline_glow", g_hoverOutlineGlow);
        j.f("hover_glow_intensity", g_hoverGlowIntensity);
        j.b("overlay_blur", g_overlayBlur);
        j.f("overlay_dim_strength", g_overlayDimStrength);
        j.b("menu_font_override", g_menuFontOverride);
        j.f("menu_font_extra_px", g_menuFontExtraPx);
        j.b("crosshair_enabled", g_customCrosshair);
        j.b("crosshair_follow_mouse", g_crosshairFollowMouse);
        j.i("crosshair_shape", g_crosshairShape);
        j.b("crosshair_dot", g_crosshairDot);
        j.i("crosshair_dot_shape", g_crosshairDotShape);
        j.f("crosshair_dot_size", g_crosshairDotSize);
        j.b("crosshair_spin", g_crosshairSpin);
        j.f("crosshair_spin_speed", g_crosshairSpinSpeed);
        j.f("crosshair_gap", g_crosshairGap);
        j.f("crosshair_arm_length", g_crosshairLength);
        j.f("crosshair_thickness", g_crosshairThickness);
        j.b("crosshair_glow", g_crosshairGlow);
        j.f("crosshair_glow_intensity", g_crosshairGlowIntensity);
        j.b("crosshair_gradient", g_crosshairGradient);
        j.b("crosshair_outline", g_crosshairOutline);
        j.arr4("crosshair_primary", &g_crosshairColor.x);
        j.arr4("crosshair_secondary", &g_crosshairSecondColor.x);
        j.b("crosshair_target_info", g_crosshairShowTarget);
        j.b("crosshair_custom_label", g_crosshairShowText);
        j.str("crosshair_text", g_crosshairText);
        j.b("crosshair_label_match_name", g_crosshairLabelMatchName);
        j.i("crosshair_label_font", g_crosshairLabelFont);
        j.f("crosshair_label_size", g_crosshairLabelFontSize);
        j.b("crosshair_label_gradient", g_crosshairLabelGradient);
        j.arr4("crosshair_label_gradient_end", g_crosshairLabelGradientEnd);
        j.b("menu_text_outline", g_textOutline);
        j.b("vsync", g_vsync);
        j.b("stream_proof", g_streamProof);
        j.i("fps_cap", g_fpsCap);
        j.i("menu_toggle_key", S::menu_toggle_key);
        j.b("watermark", g_watermark);
        j.b("watermark_fps", g_watermarkFps);
        j.b("watermark_players", g_watermarkPlayers);
        j.b("watermark_date", g_watermarkDate);
        j.b("keybinds", g_keybinds);
        j.b("target_hud", S::target_hud_enabled);
        j.b("target_hud_glow", S::target_hud_glow);
        j.b("movement", g_movement);
        j.b("movement_vel", g_movementVelocityOpt);
        j.b("movement_graph", g_movementGraphOpt);
        j.b("movement_keys", g_movementKeysOpt);
        j.b("internal_debug", g_internalDebug);
        j.arrV2("binds_pos", g_bindsPos.x, g_bindsPos.y);
        j.arrV2("target_hud_pos", g_targetHudPos.x, g_targetHudPos.y);
        j.arrV2("movement_pos", g_movementPos.x, g_movementPos.y);
        j.arrV2("debug_pos", g_debugPos.x, g_debugPos.y);
        j.i("theme_mask", g_themeMask);
        j.arr4("accent", reinterpret_cast<const float*>(&g_accent1));
        j.arr4("col_frame", reinterpret_cast<const float*>(&g_colFrame));
        j.arr4("col_group", reinterpret_cast<const float*>(&g_colGroup));
        j.arr4("col_ctrl", reinterpret_cast<const float*>(&g_colCtrl));
        j.arr4("col_ctrl_hov", reinterpret_cast<const float*>(&g_colCtrlHov));
        j.arr4("col_border", reinterpret_cast<const float*>(&g_colBorder));
        j.arr4("col_control_border", reinterpret_cast<const float*>(&g_colControlBorder));
        j.arr4("col_chrome", reinterpret_cast<const float*>(&g_colChrome));
        j.arr4("col_text", reinterpret_cast<const float*>(&g_colText));
        j.arr4("col_text_dim", reinterpret_cast<const float*>(&g_colTextDim));
        return j.finish();
    }

    inline bool SaveConfig(const char* name)
    {
        char dir[MAX_PATH];
        GetDesktopConfigDir(dir, sizeof(dir));
        char file_name[128];
        if (!name || name[0] == '\0')
        {
            snprintf(file_name, sizeof(file_name), "default.json");
        }
        else
        {
            if (strstr(name, ".json"))
            {
                snprintf(file_name, sizeof(file_name), "%s", name);
            }
            else
            {
                snprintf(file_name, sizeof(file_name), "%s.json", name);
            }
        }
        char full_path[MAX_PATH];
        snprintf(full_path, sizeof(full_path), "%s\\%s", dir, file_name);
        std::string json = BuildConfigPayload(file_name);
        FILE* fp = nullptr;
        if (fopen_s(&fp, full_path, "wb") != 0 || !fp)
        {
            return false;
        }
        fwrite(json.data(), 1, json.size(), fp);
        fclose(fp);
        RefreshConfigList();
        return true;
    }
    inline bool ExportConfig(const char* name)
    {
        std::string json = BuildConfigPayload(name);
        ImGui::SetClipboardText(json.c_str());
        return true;
    }
    inline bool ApplyConfigRaw(const std::string& raw)
    {
        if (raw.empty())
        {
            return false;
        }
        CfgJsonDoc doc;
        if (!doc.parse(raw))
        {
            return false;
        }
        const std::string* type = doc.find("type");
        if (!type || *type != "SpitWare")
        {
            return false;
        }
        {
            char roleMap[65536]{};
            if (doc.getStr("player_role_map", roleMap, sizeof(roleMap)))
                thenwefuckin::visual::players::friends::deserialize_user_roles(roleMap);
        }
        auto get_int = [&](const char* key, int& out) {
            doc.getInt(key, out);
            };
        auto get_bool = [&](const char* key, bool& out) {
            doc.getBool(key, out);
            };
        auto get_col = [&](const char* key, ImVec4& out) {
            float v[4] = { out.x, out.y, out.z, out.w };
            if (doc.getNumArr(key, v, 4))
                out = ImVec4(v[0], v[1], v[2], v[3]);
            };
        auto get_str = [&](const char* key, char* out, size_t max_l) {
            doc.getStr(key, out, max_l);
            };
        auto get_float = [&](const char* key, float& out) {
            doc.getFloat(key, out);
            };
        auto get_arr4 = [&](const char* key, float out[4]) {
            doc.getNumArr(key, out, 4);
            };
        auto get_bool_arr = [&](const char* key, bool* out, int n) {
            doc.getBoolArr(key, out, n);
            };
        get_bool("aim_enabled", S::aim_enabled);
        get_int("aim_key", S::aim_key);
        get_int("aim_key_mode", S::aim_key_mode);
        get_int("aim_method", S::aim_method);
        if (S::aim_method < 0 || S::aim_method > 1) S::aim_method = 0;
        get_int("aim_priority_mode", S::aim_priority_mode);
        if (S::aim_priority_mode < 0 || S::aim_priority_mode > 2) S::aim_priority_mode = 0;
        get_int("aim_part", S::aim_part);
        get_int("aim_parts_mask", S::aim_parts_mask);
        if (S::aim_parts_mask == 0) S::aim_parts_mask = 1;
        get_float("aim_mouse_sensitivity", S::aim_mouse_sensitivity);
        if (S::aim_mouse_sensitivity <= 0.0f) S::aim_mouse_sensitivity = 1.0f;
        get_int("aim_priority", S::aim_priority);
        if (S::aim_priority < 0 || S::aim_priority > 2) S::aim_priority = 0;
        get_float("aim_fov", S::aim_fov);
        get_bool("aim_360", S::aim_360);
        get_bool("aim_smoothing_enabled", S::aim_smoothing_enabled);
        get_float("aim_smoothing", S::aim_smoothing);
        get_float("aim_smoothing_x", S::aim_smoothing_x);
        get_float("aim_smoothing_y", S::aim_smoothing_y);
        get_bool("aim_show_fov", S::aim_show_fov);
        get_bool("aim_fov_follow_cursor", thenwefuckin::visual::players::role_style::aim_fov_follow_cursor);
        get_bool("aim_fov_fill", S::aim_fov_fill);
        get_bool("aim_fov_outline", S::aim_fov_outline);
        get_bool("aim_tracer_outline", S::aim_tracer_outline);
        get_int("aim_fov_style", S::aim_fov_style);
        if (S::aim_fov_style < 0 || S::aim_fov_style > 4) S::aim_fov_style = 0;
        get_bool("aim_team_check", S::aim_team_check);
        get_bool("aim_bots", S::aim_bots);
        get_bool("aim_visible_check", S::aim_visible_check);
        get_bool("aim_magicbullet", S::aim_magicbullet);
        get_bool("aim_tracer", S::aim_tracer);
        get_float("aim_tracer_thickness", S::aim_tracer_thickness);
        get_bool("vis_team_check", S::vis_team_check);
        get_bool("aim_health_check", S::aim_health_check);
        get_float("aim_health_value", S::aim_health_value);
        get_bool("aim_distance_check", S::aim_distance_check);
        get_float("aim_distance_value", S::aim_distance_value);
        get_bool("aim_autoshoot", S::aim_autoshoot);
        get_int("aim_autoshoot_key", S::aim_autoshoot_key);
        get_int("aim_autoshoot_key_mode", S::aim_autoshoot_key_mode);
        get_float("aim_autoshoot_delay", S::aim_autoshoot_delay);
        get_bool("aim_deadzone_enabled", S::aim_deadzone_enabled);
        get_int("aim_deadzone_min", S::aim_deadzone_min);
        get_int("aim_deadzone_max", S::aim_deadzone_max);
        get_bool("aim_prediction", S::aim_prediction);
        get_int("aim_pred_mode", S::aim_pred_mode);
        if (S::aim_pred_mode < 0 || S::aim_pred_mode > 2) S::aim_pred_mode = 0;
        get_float("aim_pred_height", S::aim_pred_height);
        get_float("aim_pred_forward", S::aim_pred_forward);
        get_float("aim_fallen_bv", S::aim_fallen_bv);
        get_float("aim_fallen_grav", S::aim_fallen_grav);
        get_int("aim_weapon", S::aim_weapon);
        if (S::aim_weapon < 0 || S::aim_weapon >= thenwefuckin::aim::predict::FALLEN_WEAPON_COUNT) S::aim_weapon = 0;

        get_bool("esp_style_enabled", V::esp_style.enabled);
        get_int("esp_style_name_text_case", V::esp_style.name_text_case);
        get_float("esp_style_name_font_size", V::esp_style.name_font_size);
        get_float("esp_style_distance_font_size", V::esp_style.distance_font_size);
        get_float("esp_style_tool_font_size", V::esp_style.tool_font_size);
        get_float("esp_style_team_font_size", V::esp_style.team_font_size);
        get_float("esp_style_health_font_size", V::esp_style.health_font_size);
        get_bool("esp_style_box_fill_grad", V::esp_style.box_fill_grad);
        get_arr4("esp_style_box_fill_grad_top", V::esp_style.box_fill_grad_top);
        get_arr4("esp_style_box_fill_grad_bottom", V::esp_style.box_fill_grad_bottom);
        get_bool("esp_style_corner_gradient", V::esp_style.corner_gradient);
        get_arr4("esp_style_corner_gradient_end", V::esp_style.corner_gradient_end);
        get_bool("esp_style_corner_glow", V::esp_style.corner_glow);
        get_float("esp_style_corner_glow_size", V::esp_style.corner_glow_size);
        get_arr4("esp_style_corner_glow_color", V::esp_style.corner_glow_color);
        for (int i = 0; i < 9; ++i) {
            get_int(("esp_style_text_deco" + std::to_string(i)).c_str(), V::esp_style.text_deco[i]);
            V::esp_style.text_deco[i] = std::clamp(V::esp_style.text_deco[i], 0, 2);
        }
        get_bool("esp_style_box_gradient_animated", V::esp_style.box_gradient_animated);
        get_float("esp_style_box_gradient_speed", V::esp_style.box_gradient_speed);
        V::esp_style.box_gradient_speed = std::clamp(V::esp_style.box_gradient_speed, 0.1f, 6.0f);
        get_bool("esp_style_box_gradient", V::esp_style.box_gradient);
        get_float("esp_style_box_gradient_angle", V::esp_style.box_gradient_angle);
        get_arr4("esp_style_box_gradient_end", V::esp_style.box_gradient_end);
        get_float("esp_style_box_line_thickness", V::esp_style.box_line_thickness);
        get_float("esp_style_box_corner_length", V::esp_style.box_corner_length);
        get_bool("esp_style_box_glow", V::esp_style.box_glow);
        get_float("esp_style_box_glow_size", V::esp_style.box_glow_size);
        get_arr4("esp_style_box_glow_color", V::esp_style.box_glow_color);
        get_bool("esp_style_chams", V::esp_style.chams);
        get_bool("esp_style_chams_fill", V::esp_style.chams_fill);
        get_arr4("esp_style_chams_color", V::esp_style.chams_color);
        get_arr4("esp_style_chams_fill_color", V::esp_style.chams_fill_color);
        get_int("esp_style_chams_mode", V::esp_style.chams_mode);
        get_float("esp_style_chams_thickness", V::esp_style.chams_thickness);
        get_bool("esp_style_chams_glow", V::esp_style.chams_glow);
        get_float("esp_style_chams_glow_size", V::esp_style.chams_glow_size);
        get_float("esp_style_skeleton_thickness", V::esp_style.skeleton_thickness);
        get_float("esp_style_skeleton_outline_thickness", V::esp_style.skeleton_outline_thickness);
        get_int("esp_health_position", V::esp_style.health_position);
        V::esp_style.health_position = std::clamp(V::esp_style.health_position, 0, 3);
        for (int k = 0;k < 4;++k) {
            get_int(("esp_text_position_" + std::to_string(k)).c_str(), V::esp_style.text_position[k]);
            V::esp_style.text_position[k] = std::clamp(V::esp_style.text_position[k], 0, 3);
        }
        get_bool("esp_style_skeleton_glow", V::esp_style.skeleton_glow);
        get_float("esp_style_skeleton_glow_size", V::esp_style.skeleton_glow_size);
        get_arr4("esp_style_skeleton_glow_color", V::esp_style.skeleton_glow_color);
        get_float("esp_style_health_thickness", V::esp_style.health_thickness);
        get_bool("esp_style_avatar_enabled", V::esp_style.avatar_enabled);
        get_float("esp_style_avatar_size", V::esp_style.avatar_size);
        get_bool("esp_style_avatar_glow", V::esp_style.avatar_glow);
        get_float("esp_style_avatar_glow_size", V::esp_style.avatar_glow_size);
        get_arr4("esp_style_avatar_glow_color", V::esp_style.avatar_glow_color);
        get_bool("esp_style_avatar_outline", V::esp_style.avatar_outline);
        get_arr4("esp_style_avatar_outline_color", V::esp_style.avatar_outline_color);
        get_arr4("esp_style_avatar_bg_color", V::esp_style.avatar_bg_color);
        get_bool("esp_style_player_list_avatars", V::esp_style.player_list_avatars);
        get_bool("esp_style_health_hide_max", V::esp_style.health_hide_max);
        get_bool("esp_style_health_glow_match_bar", V::esp_style.health_glow_match_bar);
        get_int("esp_style_headdot_style", V::esp_style.headdot_style);
        V::esp_style.headdot_style = std::clamp(V::esp_style.headdot_style, 0, 1);
        get_bool("esp_style_headdot_glow", V::esp_style.headdot_glow);
        get_float("esp_style_headdot_glow_size", V::esp_style.headdot_glow_size);
        V::esp_style.headdot_glow_size = std::clamp(V::esp_style.headdot_glow_size, 1.0f, 12.0f);
        get_bool("esp_style_health_next_to_name", V::esp_style.health_next_to_name);
        get_bool("esp_style_health_name_dynamic_color", V::esp_style.health_name_dynamic_color);
        get_bool("esp_style_health_name_show_heart", V::esp_style.health_name_show_heart);
        get_arr4("esp_style_health_heart_color", V::esp_style.health_heart_color);
        get_bool("esp_style_health_glow", V::esp_style.health_glow);
        get_float("esp_style_health_glow_size", V::esp_style.health_glow_size);
        get_arr4("esp_style_health_glow_color", V::esp_style.health_glow_color);
        for (int i = 0; i < 10; ++i) { get_bool(("esp_style_dist_on" + std::to_string(i)).c_str(), V::esp_style.dist_on[i]); get_float(("esp_style_dist_max" + std::to_string(i)).c_str(), V::esp_style.dist_max[i]); }
        for (int i = 0; i < 9; ++i) get_int(("esp_style_tcase" + std::to_string(i)).c_str(), V::esp_style.text_el[i].tcase);
        get_bool("esp_style_text_gradient", V::esp_style.text_gradient);
        for (int i = 0; i < 9; ++i) {
            auto& t = V::esp_style.text_el[i]; std::string k = "esp_style_text_el" + std::to_string(i);
            get_int((k + "_font").c_str(), t.font); get_bool((k + "_grad").c_str(), t.gradient);
            get_arr4((k + "_end").c_str(), t.color_end); get_bool((k + "_anim").c_str(), t.animated);
            get_float((k + "_speed").c_str(), t.speed);
            get_bool((k + "_bg").c_str(), t.background);
            get_arr4((k + "_bg_color").c_str(), t.background_color);
            get_bool((k + "_bg_glow").c_str(), t.background_glow);
            get_arr4((k + "_bg_glow_color").c_str(), t.background_glow_color);
            get_float((k + "_bg_glow_size").c_str(), t.background_glow_size);
            t.background_glow_size = std::clamp(t.background_glow_size, 1.0f, 14.0f);
        }
        get_arr4("esp_style_text_gradient_end", V::esp_style.text_gradient_end);
        get_int("esp_style_text_case", V::esp_style.text_case);
        get_bool("esp_style_text_shadow", V::esp_style.text_shadow);
        get_float("esp_style_text_outline_thickness", V::esp_style.text_outline_thickness);
        get_bool("esp_style_tracer_glow", V::esp_style.tracer_glow);
        get_arr4("esp_style_tracer_glow_color", V::esp_style.tracer_glow_color);
        get_float("esp_style_tracer_glow_size", V::esp_style.tracer_glow_size);
        get_bool("esp_style_arrow_blink", V::esp_style.arrow_blink);
        get_float("esp_style_arrow_blink_speed", V::esp_style.arrow_blink_speed);
        get_bool("box_enabled", S::box_enabled);
        get_int("box_mode", S::box_mode);
        get_int("box_style", S::box_style);
        S::box_style = std::clamp(S::box_style, 0, 3);
        get_bool("box_outline", S::box_outline);
        get_bool("box_filled", S::box_filled);
        get_bool("box_fill_gradient", S::box_fill_gradient);
        get_bool("health_follow_bar", S::health_follow_bar);
        get_int("health_suffix_mode", S::health_suffix_mode);
        if (S::health_suffix_mode < 0 || S::health_suffix_mode > 2) S::health_suffix_mode = 1;
        get_bool("esp_anticrowd", S::esp_anticrowd);
        get_bool("skeleton_enabled", S::skeleton_enabled);
        get_bool("skeleton_outline", S::skeleton_outline);
        get_bool("health_enabled", S::health_enabled);
        get_bool("health_outline", S::health_outline);
        get_bool("health_gradient", S::health_gradient);
        get_bool("health_text", S::health_text);
        get_int("health_bar_mode", S::health_bar_mode);
        get_bool("name_enabled", S::name_enabled);
        get_bool("name_outline", S::name_outline);
        get_bool("headdot_enabled", S::headdot_enabled);
        get_bool("headdot_fill", S::headdot_fill);
        get_bool("headdot_outline", S::headdot_outline);
        get_float("headdot_thickness", S::headdot_thickness);
        get_bool("distance_enabled", S::distance_enabled);
        get_bool("distance_outline", S::distance_outline);
        get_float("visual_maxdist", S::visual_maxdist);
        get_bool("tool_enabled", S::tool_enabled);
        get_bool("tool_outline", S::tool_outline);
        get_bool("tool_distance_check", S::tool_distance_check);
        get_float("tool_distance_value", S::tool_distance_value);
        get_bool("flags_team", S::flags_team);
        get_bool("flags_global", S::flags_global);
        get_bool("flags_outline", S::flags_outline);
        get_bool("flags_team_outline", S::flags_team_outline);
        get_bool("flags_state", S::flags_state);
        get_bool("flags_state_outline", S::flags_state_outline);
        get_bool("flags_health", S::flags_health);
        get_bool("flags_health_outline", S::flags_health_outline);
        if (doc.find("flags_enabled") != nullptr) {
            get_bool("flags_enabled", S::flags_enabled);
        }
        else {
            S::flags_enabled = (S::flags_team || S::flags_state || S::flags_health);
        }
        get_bool("tracer_enabled", S::tracer_enabled);
        get_bool("tracer_outline", S::tracer_outline);
        get_int("tracer_origin", S::tracer_origin);
        get_float("tracer_thickness", S::tracer_thickness);
        get_bool("oof_enabled", S::oof_enabled);
        get_bool("oof_outline", S::oof_outline);
        get_float("oof_size", S::oof_size);
        get_float("oof_radius", S::oof_radius);
        get_int("oof_arrow_style", S::oof_arrow_style);
        get_bool("oof_names", S::oof_names);
        get_bool("oof_health", S::oof_health);
        get_bool("oof_distance", S::oof_distance);
        get_bool("oof_avatar", S::oof_avatar);
        get_bool("walkspeed_enabled", S::walkspeed_enabled);
        get_float("walkspeed_value", S::walkspeed_value);
        get_int("walkspeed_key", S::walkspeed_key);
        get_int("walkspeed_key_mode", S::walkspeed_key_mode);
        get_bool("jumppower_enabled", S::jumppower_enabled);
        get_float("jumppower_value", S::jumppower_value);
        get_int("jumppower_key", S::jumppower_key);
        get_int("jumppower_key_mode", S::jumppower_key_mode);
        get_bool("gravity_enabled", S::gravity_enabled);
        get_float("gravity_value", S::gravity_value);
        get_int("gravity_key", S::gravity_key);
        get_int("gravity_key_mode", S::gravity_key_mode);
        get_bool("nofall_enabled", S::nofall_enabled);
        get_float("nofall_value", S::nofall_value);
        get_int("nofall_key", S::nofall_key);
        get_int("nofall_key_mode", S::nofall_key_mode);
        get_bool("antiafk_enabled", S::antiafk_enabled);
        get_float("antiafk_interval", S::antiafk_interval);
        get_bool("fov_enabled", S::fov_enabled);
        get_float("fov_value", S::fov_value);
        get_int("fov_key", S::fov_key);
        get_int("fov_key_mode", S::fov_key_mode);
        get_bool("zoom_enabled", S::zoom_enabled);
        get_float("zoom_value", S::zoom_value);
        get_int("zoom_key", S::zoom_key);
        get_int("zoom_key_mode", S::zoom_key_mode);
        get_bool("noclip_enabled", S::noclip_enabled);
        get_int("noclip_key", S::noclip_key);
        get_int("noclip_key_mode", S::noclip_key_mode);
        get_bool("fly_enabled", S::fly_enabled);
        get_int("fly_key", S::fly_key);
        get_int("fly_key_mode", S::fly_key_mode);
        get_float("fly_speed", S::fly_speed);
        get_bool("freecam_enabled", S::freecam_enabled);
        get_int("freecam_key", S::freecam_key);
        get_int("freecam_key_mode", S::freecam_key_mode);
        get_float("freecam_speed", S::freecam_speed);
        get_float("freecam_sensitivity", S::freecam_sensitivity);
        get_bool("hipheight_enabled", S::hipheight_enabled);
        get_float("hipheight_value", S::hipheight_value);
        get_int("hipheight_key", S::hipheight_key);
        get_int("hipheight_key_mode", S::hipheight_key_mode);
        get_bool("infjump_enabled", S::infjump_enabled);
        get_int("infjump_key", S::infjump_key);
        get_int("infjump_key_mode", S::infjump_key_mode);
        get_bool("hitsound_enabled", S::hitsound_enabled);
        get_int("hitsound_selected", S::hitsound_selected);
        get_int("hitsound_mode", S::hitsound_mode);
        get_float("hitsound_volume", S::hitsound_volume);
        get_bool("time_enabled", S::time_enabled);
        get_float("time_value", S::time_value);
        get_int("time_key", S::time_key);
        get_int("time_key_mode", S::time_key_mode);
        get_bool("night_enabled", S::night_enabled);
        get_int("night_key", S::night_key);
        get_int("night_key_mode", S::night_key_mode);
        get_float("night_level", S::night_level);
        get_bool("world_fog_enabled", S::world_fog_enabled);
        get_float("world_fog_start", S::world_fog_start);
        get_float("world_fog_end", S::world_fog_end);
        get_int("world_fog_key", S::world_fog_key);
        get_int("world_fog_key_mode", S::world_fog_key_mode);
        get_bool("world_exposure_enabled", S::world_exposure_enabled);
        get_float("world_exposure_value", S::world_exposure_value);
        get_int("world_exposure_key", S::world_exposure_key);
        get_int("world_exposure_key_mode", S::world_exposure_key_mode);
        get_bool("fullbright_enabled", S::fullbright_enabled);
        get_float("fullbright_value", S::fullbright_value);
        get_int("fullbright_key", S::fullbright_key);
        get_int("fullbright_key_mode", S::fullbright_key_mode);
        get_bool("noshadow_enabled", S::noshadow_enabled);
        get_int("noshadow_key", S::noshadow_key);
        get_int("noshadow_key_mode", S::noshadow_key_mode);
        get_float("shadow_softness", S::shadow_softness);
        get_bool("nograss_enabled", S::nograss_enabled);
        get_int("nograss_key", S::nograss_key);
        get_int("nograss_key_mode", S::nograss_key_mode);
        get_float("grass_value", S::grass_value);
        get_bool("world_geo_enabled", S::world_geo_enabled);
        get_int("world_geo_key", S::world_geo_key);
        get_int("world_geo_key_mode", S::world_geo_key_mode);
        get_bool("ambient_enabled", S::ambient_enabled);
        get_int("ambient_key", S::ambient_key);
        get_int("ambient_key_mode", S::ambient_key_mode);
        get_bool("world_ore_enabled", S::world_ore_enabled);
        get_int("world_ore_key", S::world_ore_key);
        get_int("world_ore_key_mode", S::world_ore_key_mode);
        get_int("world_plant_key", S::world_plant_key);
        get_int("world_plant_key_mode", S::world_plant_key_mode);
        get_bool_arr("world_ore_name", S::world_ore_name, 3);
        get_bool_arr("world_ore_dist", S::world_ore_dist, 3);
        get_bool("world_ore_stone", S::world_ore_stone);
        get_bool("world_ore_phosphate", S::world_ore_phosphate);
        get_bool("world_ore_metal", S::world_ore_metal);
        get_bool("world_plant_enabled", S::world_plant_enabled);
        get_bool("world_bots_enabled", S::world_bots_enabled);
        get_int("world_bots_key", S::world_bots_key);
        get_int("world_bots_key_mode", S::world_bots_key_mode);
        get_bool("world_animals_enabled", S::world_animals_enabled);
        get_int("world_animals_key", S::world_animals_key);
        get_int("world_animals_key_mode", S::world_animals_key_mode);
        get_bool("world_tools_enabled", S::world_tools_enabled);
        get_int("world_tools_key", S::world_tools_key);
        get_int("world_tools_key_mode", S::world_tools_key_mode);
        get_bool("world_crates_enabled", S::world_crates_enabled);
        get_int("world_crates_key", S::world_crates_key);
        get_int("world_crates_key_mode", S::world_crates_key_mode);
        get_bool("world_keycards_enabled", S::world_keycards_enabled);
        get_int("world_keycards_key", S::world_keycards_key);
        get_int("world_keycards_key_mode", S::world_keycards_key_mode);
        get_bool_arr("world_animals_name", S::world_animals_name, 3);
        get_bool_arr("world_animals_dist", S::world_animals_dist, 3);
        get_bool_arr("world_animals_sel", S::world_animals_sel, 3);
        get_bool_arr("world_plant_sel", S::world_plant_sel, 7);
        get_bool_arr("world_plant_name", S::world_plant_name, 7);
        get_bool_arr("world_plant_dist", S::world_plant_dist, 7);
        auto get_col_arr = [&](const char* key, float arr[4]) {
            doc.getNumArr(key, arr, 4);
            };
        get_bool("role_only_priority", thenwefuckin::visual::players::role_style::only_priority);
        get_bool("role_only_whitelist", thenwefuckin::visual::players::role_style::only_whitelist);
        get_bool("playerlist_only_priority", g_playersOnlyPriority);
        get_bool("playerlist_only_whitelist", g_playersOnlyWhitelist);
        get_bool("role_team_color_enabled", thenwefuckin::visual::players::role_style::team_color_enabled);
        get_bool("role_show_team_text", thenwefuckin::visual::players::role_style::show_team_text);
        for (int k = 0;k < 4;++k) { get_float(("role_font_size_" + std::to_string(k)).c_str(), thenwefuckin::visual::players::role_style::font_size[k]); get_int(("role_text_position_" + std::to_string(k)).c_str(), thenwefuckin::visual::players::role_style::text_position[k]); thenwefuckin::visual::players::role_style::text_position[k] = std::clamp(thenwefuckin::visual::players::role_style::text_position[k], 0, 3); }
        get_col_arr("role_team_color", thenwefuckin::visual::players::role_style::team_color);
        get_bool("role_show_friend_text", thenwefuckin::visual::players::role_style::show_friend_text);
        thenwefuckin::visual::players::role_style::show_friend_text = false;
        get_col_arr("role_friend_color", thenwefuckin::visual::players::role_style::friend_color);
        get_bool("role_show_priority_text", thenwefuckin::visual::players::role_style::show_priority_text);
        get_bool("role_priority_override", thenwefuckin::visual::players::role_style::priority_override);
        get_col_arr("role_priority_color", thenwefuckin::visual::players::role_style::priority_color);
        get_bool("role_show_whitelist_text", thenwefuckin::visual::players::role_style::show_whitelist_text);
        get_bool("role_whitelist_override", thenwefuckin::visual::players::role_style::whitelist_override);
        get_col_arr("role_whitelist_color", thenwefuckin::visual::players::role_style::whitelist_color);
        get_col_arr("box_color", S::box_color);
        get_col_arr("box_outline_color", S::box_outline_color);
        get_col_arr("box_fill_color", S::box_fill_color);
        get_col_arr("box_fill_color2", S::box_fill_color2);
        get_col_arr("skeleton_color", S::skeleton_color);
        get_col_arr("skeleton_outline_color", S::skeleton_outline_color);
        get_col_arr("health_color", S::health_color);
        get_col_arr("health_outline_color", S::health_outline_color);
        get_col_arr("health_low_color", S::health_low_color);
        get_col_arr("health_high_color", S::health_high_color);
        get_col_arr("name_color", S::name_color);
        get_col_arr("name_outline_color", S::name_outline_color);
        get_col_arr("headdot_color", S::headdot_color);
        get_col_arr("headdot_outline_color", S::headdot_outline_color);
        get_col_arr("distance_color", S::distance_color);
        get_col_arr("distance_outline_color", S::distance_outline_color);
        get_col_arr("tool_color", S::tool_color);
        get_col_arr("tool_outline_color", S::tool_outline_color);
        get_col_arr("flags_color", S::flags_color);
        get_col_arr("flags_outline_color", S::flags_outline_color);
        get_col_arr("flags_team_color", S::flags_team_color);
        get_col_arr("flags_team_outline_color", S::flags_team_outline_color);
        get_col_arr("flags_state_color", S::flags_state_color);
        get_col_arr("flags_state_outline_color", S::flags_state_outline_color);
        get_col_arr("flags_health_color", S::flags_health_color);
        get_col_arr("flags_health_outline_color", S::flags_health_outline_color);
        get_col_arr("tracer_color", S::tracer_color);
        get_col_arr("tracer_outline_color", S::tracer_outline_color);
        get_col_arr("oof_color", S::oof_color);
        get_col_arr("oof_outline_color", S::oof_outline_color);
        get_col_arr("oof_name_color", S::oof_name_color);
        get_col_arr("oof_health_color", S::oof_health_color);
        get_col_arr("oof_distance_color", S::oof_distance_color);
        get_col_arr("aim_fov_color", S::aim_fov_color);
        get_col_arr("aim_fov_outline_color", S::aim_fov_outline_color);
        get_col_arr("aim_fov_fill_color", S::aim_fov_fill_color);
        get_col_arr("aim_tracer_color", S::aim_tracer_color);
        get_col_arr("aim_tracer_outline_color", S::aim_tracer_outline_color);
        get_col_arr("world_fog_color", S::world_fog_color);
        get_col_arr("ambient_color", S::ambient_color);
        get_col_arr("world_ore_stone_color", S::world_ore_stone_color);
        get_col_arr("world_ore_phosphate_color", S::world_ore_phosphate_color);
        get_col_arr("world_ore_metal_color", S::world_ore_metal_color);
        for (int i = 0; i < 7; ++i)
        {
            char k[48];
            snprintf(k, sizeof(k), "world_plant_color%d", i);
            get_col_arr(k, S::world_plant_color[i]);
        }
        get_bool_arr("world_bots_sel", S::world_bots_sel, 4);
        for (int i = 0; i < 4; ++i)
        {
            char k[48];
            snprintf(k, sizeof(k), "world_bots_color%d", i);
            get_col_arr(k, S::world_bots_color[i]);
        }
        for (int i = 0; i < 3; ++i)
        {
            char k[48];
            snprintf(k, sizeof(k), "world_animals_color%d", i);
            get_col_arr(k, S::world_animals_color[i]);
        }
        get_bool_arr("world_tools_sel", S::world_tools_sel, 7);
        get_bool_arr("world_tools_name", S::world_tools_name, 7);
        get_bool_arr("world_tools_dist", S::world_tools_dist, 7);
        for (int i = 0; i < 7; ++i)
        {
            char k[48];
            snprintf(k, sizeof(k), "world_tools_color%d", i);
            get_col_arr(k, S::world_tools_color[i]);
        }
        get_bool_arr("world_crates_sel", S::world_crates_sel, 8);
        get_bool_arr("world_crates_name", S::world_crates_name, 8);
        get_bool_arr("world_crates_dist", S::world_crates_dist, 8);
        for (int i = 0; i < 8; ++i)
        {
            char k[48];
            snprintf(k, sizeof(k), "world_crates_color%d", i);
            get_col_arr(k, S::world_crates_color[i]);
        }
        get_bool_arr("world_keycards_sel", S::world_keycards_sel, 5);
        get_bool_arr("world_keycards_name", S::world_keycards_name, 5);
        get_bool_arr("world_keycards_dist", S::world_keycards_dist, 5);
        for (int i = 0; i < 5; ++i)
        {
            char k[48];
            snprintf(k, sizeof(k), "world_keycards_color%d", i);
            get_col_arr(k, S::world_keycards_color[i]);
        }
        get_bool_arr("world_bots_box", S::world_bots_box, 4);
        get_bool_arr("world_bots_name", S::world_bots_name, 4);
        get_bool_arr("world_bots_dist", S::world_bots_dist, 4);
        get_str("user_name", g_textinput1, sizeof(g_textinput1));
        g_menuTransparency = false;
        get_bool("menu_transparency", g_menuTransparency);
        get_bool("menu_glow", g_menuGlow);
        get_float("glow_intensity", g_glowIntensity);
        g_glowIntensity = std::clamp(g_glowIntensity, 0.0f, 2.0f);
        get_bool("menu_gradient", g_menuGradient);
        get_bool("section_gradient", g_sectionGradient);
        get_float("gradient_strength", g_gradientStrength);
        get_bool("accent_gradient", g_accentGradient);
        get_bool("text_gradient", g_textGradient);
        get_col("text_gradient_end", g_textGradientSecond);
        get_col("accent_gradient_end", g_accentSecond);
        get_col("background_gradient_start", g_backgroundGradientTop);
        get_col("background_gradient_end", g_backgroundGradientBottom);
        get_col("section_gradient_start", g_sectionGradientTop);
        get_col("section_gradient_end", g_sectionGradientBottom);
        g_gradientStrength = std::clamp(g_gradientStrength, 0.0f, 1.0f);
        get_bool("hover_outline_glow", g_hoverOutlineGlow);
        get_float("hover_glow_intensity", g_hoverGlowIntensity);
        g_hoverGlowIntensity = std::clamp(g_hoverGlowIntensity, 0.0f, 2.5f);
        get_bool("overlay_blur", g_overlayBlur);
        get_float("overlay_dim_strength", g_overlayDimStrength);
        get_bool("menu_font_override", g_menuFontOverride);
        get_float("menu_font_extra_px", g_menuFontExtraPx);
        g_menuFontExtraPx = std::clamp(roundf(g_menuFontExtraPx), -2.0f, 5.0f);
        get_bool("crosshair_enabled", g_customCrosshair);
        get_bool("crosshair_follow_mouse", g_crosshairFollowMouse);
        get_int("crosshair_shape", g_crosshairShape);
        get_bool("crosshair_dot", g_crosshairDot);
        get_int("crosshair_dot_shape", g_crosshairDotShape);
        get_float("crosshair_dot_size", g_crosshairDotSize);
        if (g_crosshairShape == 3) { g_crosshairShape = 0; g_crosshairDot = true; }
        g_crosshairShape = std::clamp(g_crosshairShape, 0, 2);
        g_crosshairDotShape = std::clamp(g_crosshairDotShape, 0, 3);
        g_crosshairDotSize = std::clamp(g_crosshairDotSize, 1.0f, 6.0f);
        get_bool("crosshair_spin", g_crosshairSpin);
        get_float("crosshair_spin_speed", g_crosshairSpinSpeed);
        get_float("crosshair_gap", g_crosshairGap);
        get_float("crosshair_arm_length", g_crosshairLength);
        get_float("crosshair_thickness", g_crosshairThickness);
        get_bool("crosshair_glow", g_crosshairGlow);
        get_float("crosshair_glow_intensity", g_crosshairGlowIntensity);
        g_crosshairGlowIntensity = std::clamp(g_crosshairGlowIntensity, 0.0f, 2.5f);
        get_bool("crosshair_gradient", g_crosshairGradient);
        get_bool("crosshair_outline", g_crosshairOutline);
        get_col("crosshair_primary", g_crosshairColor);
        get_col("crosshair_secondary", g_crosshairSecondColor);
        get_bool("crosshair_target_info", g_crosshairShowTarget);
        get_bool("crosshair_custom_label", g_crosshairShowText);
        get_str("crosshair_text", g_crosshairText, sizeof(g_crosshairText));
        get_bool("crosshair_label_match_name", g_crosshairLabelMatchName);
        get_int("crosshair_label_font", g_crosshairLabelFont);
        get_float("crosshair_label_size", g_crosshairLabelFontSize);
        get_bool("crosshair_label_gradient", g_crosshairLabelGradient);
        get_col_arr("crosshair_label_gradient_end", g_crosshairLabelGradientEnd);
        get_int("menu_font_choice", g_menuFontChoice);
        int loadedScaleChoice = g_menuScaleChoice;
        get_int("menu_scale_choice", loadedScaleChoice);
        loadedScaleChoice = std::clamp(loadedScaleChoice, 0, 4);
        g_menuScaleChoice = loadedScaleChoice;
        g_menuScaleInitialized = true;
        g_espTextDefaultsPending = false;
        g_espOutlineDefaultsPending = false;
        g_menuFontChoice = std::clamp(g_menuFontChoice, 0, 44);
        get_bool("menu_text_outline", g_textOutline);
        get_bool("vsync", g_vsync);
        get_bool("stream_proof", g_streamProof);
        get_int("fps_cap", g_fpsCap);
        get_int("menu_toggle_key", S::menu_toggle_key);
        if (S::menu_toggle_key <= 0) S::menu_toggle_key = ImGuiKey_Insert;
        get_bool("watermark", g_watermark);
        get_bool("watermark_fps", g_watermarkFps);
        get_bool("watermark_players", g_watermarkPlayers);
        get_bool("watermark_date", g_watermarkDate);
        get_bool("keybinds", g_keybinds);
        get_bool("target_hud", S::target_hud_enabled);
        get_bool("target_hud_glow", S::target_hud_glow);
        get_bool("internal_debug", g_internalDebug);
        auto get_vec2 = [&](const char* key, ImVec2& out) {
            float v[2] = { out.x, out.y };
            if (doc.getNumArr(key, v, 2))
                out = ImVec2(v[0], v[1]);
            };
        get_vec2("binds_pos", g_bindsPos);
        get_vec2("target_hud_pos", g_targetHudPos);
        get_vec2("movement_pos", g_movementPos);
        get_vec2("debug_pos", g_debugPos);
        get_bool("movement", g_movement);
        get_bool("movement_vel", g_movementVelocityOpt);
        get_bool("movement_graph", g_movementGraphOpt);
        get_bool("movement_keys", g_movementKeysOpt);
        get_int("theme_mask", g_themeMask);
        g_preserveLoadedGradient = true;
        get_col("accent", g_accent1);
        get_col("col_frame", g_colFrame);
        get_col("col_group", g_colGroup);
        get_col("col_ctrl", g_colCtrl);
        get_col("col_ctrl_hov", g_colCtrlHov);
        get_col("col_border", g_colBorder);
        get_col("col_control_border", g_colControlBorder);
        get_col("col_chrome", g_colChrome);
        get_col("col_text", g_colText);
        get_col("col_text_dim", g_colTextDim);
        return true;
    }

    inline bool LoadConfig(const char* name)
    {
        char dir[MAX_PATH];
        GetDesktopConfigDir(dir, sizeof(dir));
        char file_name[128];
        if (!name || name[0] == '\0')
        {
            snprintf(file_name, sizeof(file_name), "default.json");
        }
        else
        {
            if (strstr(name, ".json"))
            {
                snprintf(file_name, sizeof(file_name), "%s", name);
            }
            else
            {
                snprintf(file_name, sizeof(file_name), "%s.json", name);
            }
        }
        char full_path[MAX_PATH];
        snprintf(full_path, sizeof(full_path), "%s\\%s", dir, file_name);
        FILE* fp = nullptr;
        if (fopen_s(&fp, full_path, "rb") != 0 || !fp)
        {
            return false;
        }
        fseek(fp, 0, SEEK_END);
        long sz = ftell(fp);
        fseek(fp, 0, SEEK_SET);
        if (sz <= 0 || sz > 1048576)
        {
            fclose(fp);
            return false;
        }
        std::string raw;
        raw.resize((size_t)sz);
        fread(&raw[0], 1, (size_t)sz, fp);
        fclose(fp);
        return ApplyConfigRaw(raw);
    }
    inline bool ImportConfig()
    {
        const char* clip = ImGui::GetClipboardText();
        if (!clip || clip[0] == '\0')
        {
            return false;
        }
        std::string raw = clip;
        if (raw.find("\"type\"") == std::string::npos || raw.find("SpitWare") == std::string::npos)
        {
            return false;
        }
        return ApplyConfigRaw(raw);
    }
    inline bool DrawConfigDropdown(const char* id, ImDrawList* dl, ImVec2 pos, float width, int* selected_idx, const std::vector<std::string>& items, const char* label = nullptr, ImFont* font = nullptr, float font_size = 13.0f)
    {
        ImGuiIO& io = ImGui::GetIO();
        ImVec2 m = io.MousePos;
        ImFont* f = font ? font : ImGui::GetFont();
        float fs = (font_size > 0.0f) ? font_size : 13.0f;
        float x0 = floorf(pos.x);
        float x1 = floorf(pos.x + width);
        bool has_label = (label && label[0] != '\0');
        float box_y0 = has_label ? floorf(pos.y + kLabelBandH) : floorf(pos.y);
        float box_h = 20.0f;
        float box_y1 = box_y0 + box_h;
        const char* popup_id = id;
        bool popup_open = ImGui::IsPopupOpen(popup_id);
        bool is_box_hov = (m.x >= x0 && m.x <= x1 && m.y >= box_y0 && m.y <= box_y1);
        bool dd_modal = IsModalActive();
        if (is_box_hov && !dd_modal)
        {
            ImGui::SetMouseCursor(ImGuiMouseCursor_Hand);
            if (ImGui::IsMouseClicked(0))
            {
                RefreshConfigList();
                ImGui::OpenPopup(popup_id);
                UiClick();
            }
        }
        const ImU32 border_dark = IM_COL32(0, 0, 0, 255);
        const ImU32 border_light = BorderU32();
        if (has_label)
        {
            float text_y = floorf(pos.y - kLabelTextRise);
            ImU32 col_lbl = popup_open ? TextU32() : TextDimU32();
            DrawOutlinedText(dl, f, fs, ImVec2(x0, text_y), col_lbl, border_dark, label);
        }
        dl->AddRectFilled(ImVec2(x0, box_y0), ImVec2(x1, box_y1), border_dark);
        dl->AddRectFilled(ImVec2(x0 + 1.0f, box_y0 + 1.0f), ImVec2(x1 - 1.0f, box_y1 - 1.0f), popup_open ? BorderHovU32() : border_light);
        dl->AddRectFilled(ImVec2(x0 + 2.0f, box_y0 + 2.0f), ImVec2(x1 - 2.0f, box_y1 - 2.0f), popup_open ? CtrlHovU32() : CtrlBgU32());
        const char* display_str = "-";
        if (!items.empty() && *selected_idx >= 0 && *selected_idx < (int)items.size())
        {
            display_str = items[*selected_idx].c_str();
        }
        ImVec2 text_sz = f->CalcTextSizeA(fs, FLT_MAX, 0.0f, display_str);
        float tx = x0 + 8.0f;
        float ty = floorf(box_y0 + (box_h - text_sz.y) * 0.5f);
        dl->PushClipRect(ImVec2(tx, box_y0 + 2.0f), ImVec2(x1 - 18.0f, box_y1 - 2.0f), true);
        DrawOutlinedText(dl, f, fs, ImVec2(tx, ty), popup_open ? TextU32() : TextDimU32(), border_dark, display_str);
        dl->PopClipRect();
        float ax = floorf(x1 - 10.0f);
        float ay = floorf(box_y0 + (box_h - 3.0f) * 0.5f);
        ImU32 arrow_col = popup_open ? TextU32() : TextDimU32();
        dl->AddTriangleFilled(ImVec2(ax - 5.0f, ay - 2.0f), ImVec2(ax + 5.0f, ay - 2.0f), ImVec2(ax, ay + 4.0f), arrow_col);
        float item_h = 18.0f;
        float pad_y = 2.0f;
        int show_count = (int)items.size();
        if (show_count < 1) show_count = 1;
        if (show_count > 6) show_count = 6;
        float popup_h = pad_y * 2.0f + (float)show_count * item_h;
        float popup_w = width;
        ImVec2 popup_pos(x0, floorf(box_y1 + 2.0f));
        ImGui::SetNextWindowPos(popup_pos, ImGuiCond_Appearing);
        ImGui::SetNextWindowSize(ImVec2(popup_w, popup_h), ImGuiCond_Always);
        ImGui::PushStyleColor(ImGuiCol_PopupBg, g_colCtrl);
        ImGui::PushStyleColor(ImGuiCol_Border, ImVec4(0.0f, 0.0f, 0.0f, 0.0f));
        ImGui::PushStyleVar(ImGuiStyleVar_WindowBorderSize, 0.0f);
        ImGui::PushStyleVar(ImGuiStyleVar_WindowRounding, 0.0f);
        ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(0.0f, 0.0f));
        if (ImGui::BeginPopup(popup_id, ImGuiWindowFlags_NoMove))
        {
            ImDrawList* pdl = ImGui::GetWindowDrawList();
            ImVec2 w_min = ImGui::GetWindowPos();
            w_min.x = floorf(w_min.x);
            w_min.y = floorf(w_min.y);
            ImVec2 w_max = ImVec2(w_min.x + popup_w, w_min.y + popup_h);
            DrawPixelBox(pdl, w_min, w_max, CtrlBgU32(), border_light, border_dark);
            ImGui::Dummy(ImVec2(popup_w, popup_h));
            for (int i = 0; i < (int)items.size(); i++)
            {
                float it_y0 = floorf(w_min.y + pad_y + (float)i * item_h);
                float it_y1 = it_y0 + item_h;
                float it_x0 = w_min.x + 2.0f;
                float it_x1 = w_max.x - 2.0f;
                bool is_selected = (*selected_idx == i);
                bool it_hov = (m.x >= it_x0 && m.x <= it_x1 && m.y >= it_y0 && m.y <= it_y1);
                if (it_hov)
                {
                    ImGui::SetMouseCursor(ImGuiMouseCursor_Hand);
                    pdl->AddRectFilled(ImVec2(it_x0, it_y0), ImVec2(it_x1, it_y1), is_selected ? CtrlHovU32() : CtrlBgU32());
                    if (ImGui::IsMouseClicked(0))
                    {
                        *selected_idx = i;
                        snprintf(g_configName, sizeof(g_configName), "%s", items[i].c_str());
                        UiClick();
                        ImGui::CloseCurrentPopup();
                    }
                }
                else if (is_selected)
                {
                    pdl->AddRectFilled(ImVec2(it_x0, it_y0), ImVec2(it_x1, it_y1), CtrlHovU32());
                }
                ImU32 it_text_col = (is_selected || it_hov) ? TextU32() : TextDimU32();
                ImVec2 it_sz = f->CalcTextSizeA(fs, FLT_MAX, 0.0f, items[i].c_str());
                float it_tx = it_x0 + 8.0f;
                float it_ty = floorf(it_y0 + (item_h - it_sz.y) * 0.5f);
                DrawOutlinedText(pdl, f, fs, ImVec2(it_tx, it_ty), it_text_col, border_dark, items[i].c_str());
            }
            ImGui::EndPopup();
        }
        ImGui::PopStyleVar(3);
        ImGui::PopStyleColor(2);
        popup_open = ImGui::IsPopupOpen(popup_id);
        float total_h = has_label ? kLabeledBoxH : 20.0f;
        bool is_total_hov = (m.x >= x0 && m.x <= x1 && m.y >= pos.y - kLabelTextRise && m.y <= pos.y + total_h);
        return popup_open || (!dd_modal && is_total_hov);
    }

    inline void DrawFloatingChrome(ImDrawList* dl, ImVec2 panelMin, ImVec2 panelMax,
        const char* title, float titleSize = 0.0f, bool useSharedGlow = true)
    {
        if (useSharedGlow && g_menuGlow) DrawSoftWindowGlow(dl, panelMin, panelMax, 10.0f);
        const ImU32 surface = ImGui::ColorConvertFloat4ToU32(ImVec4(g_colFrame.x, g_colFrame.y, g_colFrame.z,
            g_menuTransparency ? 0.84f : 0.98f));
        const ImU32 strip = ChromeU32();
        dl->AddRectFilled(panelMin, panelMax, surface, 9.0f);
        DrawSoftSurfaceGradient(dl, panelMin, panelMax, false, 9.0f);
        dl->AddRect(panelMin, panelMax, BorderU32(), 9.0f);
        DrawProximityEdgeGlow(dl, panelMin, panelMax, 9.0f);
        dl->AddRectFilled(panelMin + ImVec2(1.0f, 1.0f), ImVec2(panelMax.x - 1.0f, panelMin.y + 31.0f), strip, 9.0f, ImDrawFlags_RoundCornersTop);
        dl->AddLine(ImVec2(panelMin.x + 13.0f, panelMin.y + 31.0f), ImVec2(panelMax.x - 13.0f, panelMin.y + 31.0f), col::divider, 1.0f);
        dl->AddCircleFilled(panelMin + ImVec2(17.0f, 16.0f), 3.0f, AccentU32(), 16);
        ImFont* titleFont = SelectedMenuFont();
        if (!titleFont) titleFont = g_fontSmall ? g_fontSmall : ImGui::GetFont();
        const float fontPx = titleSize > 0.0f ? titleSize : OverlayFontPx();
        DrawThemedText(dl, titleFont, fontPx,
            panelMin + ImVec2(29.0f, floorf((31.0f - fontPx) * 0.5f)), TextU32(), title);
    }
    inline void RenderTargetHud(ImDrawList* dl, int width, int height)
    {
        (void)width;
        (void)height;
        ImGuiIO& io = ImGui::GetIO();
        if (!S::target_hud_enabled)
        {
            g_targetHudDragging = false;
            return;
        }
        dl = ImGui::GetForegroundDrawList();
        uintptr_t targetAddr = 0;
        const bool aiming = thenwefuckin::aim::debug_target_player(targetAddr);
        bool found = false;
        std::string name;
        std::string tool;
        int64_t userId = 0;
        float hp = 0.0f;
        float maxHp = 100.0f;
        float meters = 0.0f;
        if (aiming)
        {
            for (auto& e : V::wcache::entries)
            {
                if (e.playerAddr != targetAddr) continue;
                found = true;
                name = e.name;
                tool = e.tool;
                userId = e.userId;
                hp = e.hp;
                maxHp = e.maxHp;
                float studs = (e.root - thenwefuckin::g_ctx.local_pos).length();
                if (studs < 0.1f)
                    studs = (e.head - thenwefuckin::g_ctx.local_pos).length();
                meters = studs * 0.28f;
                break;
            }
        }
        if (!found && !g_menuOpen) return;
        const float textPx = TargetHudFontPx();
        const float titlePx = OverlayFontPx();
        const float rowStep = ImMax(18.0f, textPx + 5.0f);
        const float nameY = 29.0f;
        const float toolY = nameY + rowStep;
        const float healthY = toolY + rowStep;
        const float barY = healthY + textPx + 4.0f;
        const float distanceY = barY + 10.0f;
        g_targetHudSize.y = ImMax(124.0f, distanceY + textPx + 12.0f);
        const ImVec2 size = g_targetHudSize;
        if (g_targetHudPos.x < 0.0f)
            g_targetHudPos = ImVec2(20.0f, 420.0f);
        ClampPanelOnScreen(g_targetHudPos, size, io.DisplaySize);
        const ImVec2 pos = g_targetHudPos;
        const ImVec2 maxPos = pos + size;
        if (g_menuOpen)
        {
            const ImVec2 mouse = io.MousePos;
            const bool hovered = mouse.x >= pos.x && mouse.x <= maxPos.x &&
                mouse.y >= pos.y && mouse.y <= maxPos.y;
            if (!g_targetHudDragging && ImGui::IsMouseClicked(0) && hovered && !IsModalActive())
            {
                g_targetHudDragging = true;
                g_targetHudDragOff = mouse - pos;
            }
            if (g_targetHudDragging)
            {
                if (ImGui::IsMouseDown(0) && !IsModalActive())
                    g_targetHudPos = mouse - g_targetHudDragOff;
                else g_targetHudDragging = false;
            }
        }
        else g_targetHudDragging = false;
        const float rounding = 9.0f;
        if (S::target_hud_glow || g_menuGlow)
        {
            ImVec4 tint(S::target_hud_glow_color[0],
                S::target_hud_glow_color[1], S::target_hud_glow_color[2], 1.0f);
            DrawSoftWindowGlow(dl, pos, maxPos, rounding,
                S::target_hud_glow ? &tint : nullptr, 0.66f);
        }
        dl->AddRectFilled(pos, maxPos, SurfaceU32(), rounding);
        DrawSoftSurfaceGradient(dl, pos, maxPos, false, rounding);
        dl->AddRect(pos, maxPos, BorderU32(), rounding);
        const float titleH = 22.0f;
        dl->AddRectFilled(pos + ImVec2(1.0f, 1.0f),
            ImVec2(maxPos.x - 1.0f, pos.y + titleH), ChromeU32(),
            rounding, ImDrawFlags_RoundCornersTop);
        dl->AddLine(ImVec2(pos.x + 9.0f, pos.y + titleH),
            ImVec2(maxPos.x - 9.0f, pos.y + titleH), BorderU32(), 1.0f);
        ImFont* f = SelectedMenuFont();
        if (!f) f = g_fontSmall ? g_fontSmall : ImGui::GetFont();
        dl->AddCircleFilled(pos + ImVec2(12.0f, 11.0f), 2.3f,
            found ? AccentU32() : TextDimU32(), 16);
        DrawThemedText(dl, f, titlePx,
            pos + ImVec2(20.0f, floorf((titleH - titlePx) * 0.5f)),
            TextU32(), "Target HUD");
        const float avatarSide = ImMin(88.0f, size.y - titleH - 18.0f);
        const ImVec2 portraitMin(pos.x + 10.0f, pos.y + titleH + 7.0f);
        const ImVec2 portraitMax = portraitMin + ImVec2(avatarSide, avatarSide);
        dl->AddRectFilled(portraitMin, portraitMax, CtrlBgU32(), 7.0f);
        DrawRoundedGradient(dl, portraitMin, portraitMax,
            g_sectionGradientTop, g_sectionGradientBottom, 7.0f, 0.42f);
        bool portraitLoaded = false;
        if (found && userId > 0)
        {
            if (ID3D11ShaderResourceView* srv = V::players::avatars::avatar_for(userId))
            {
                dl->AddImageRounded((ImTextureID)srv,
                    portraitMin + ImVec2(1.0f, 1.0f),
                    portraitMax - ImVec2(1.0f, 1.0f),
                    ImVec2(0, 0), ImVec2(1, 1),
                    IM_COL32(255, 255, 255, 255), 6.0f, 0);
                portraitLoaded = true;
            }
        }
        if (!portraitLoaded)
        {
            const char* placeholder = "?";
            const float placeholderPx = textPx + 6.0f;
            const ImVec2 labelSize = f->CalcTextSizeA(placeholderPx, FLT_MAX, 0.0f, placeholder);
            DrawThemedText(dl, f, placeholderPx,
                portraitMin + (ImVec2(avatarSide, avatarSide) - labelSize) * 0.5f,
                TextDimU32(), placeholder);
        }
        dl->AddRect(portraitMin, portraitMax, BorderU32(), 7.0f);
        const float tx = portraitMax.x + 12.0f;
        const float tr = maxPos.x - 10.0f;
        const auto infoLine = [&](float y, ImU32 color, const char* value)
            {
                dl->PushClipRect(ImVec2(tx, pos.y + y - 1.0f),
                    ImVec2(tr, pos.y + y + textPx + 2.0f), true);
                DrawThemedText(dl, f, textPx, ImVec2(floorf(tx), floorf(pos.y + y)),
                    color, value);
                dl->PopClipRect();
            };
        infoLine(nameY, TextU32(),
            found ? (name.empty() ? "Unknown" : name.c_str()) : "No target");
        char toolBuf[144];
        snprintf(toolBuf, sizeof(toolBuf), "Tool: %s",
            found ? (tool.empty() ? "None" : tool.c_str()) : "--");
        infoLine(toolY, TextDimU32(), toolBuf);
        const float frac = (found && maxHp > 0.0f) ?
            std::clamp(hp / maxHp, 0.0f, 1.0f) : 0.0f;
        char hpBuf[64];
        if (found) snprintf(hpBuf, sizeof(hpBuf), "Health: %.0f / %.0f", hp, maxHp);
        else snprintf(hpBuf, sizeof(hpBuf), "Health: --");
        infoLine(healthY, TextU32(), hpBuf);
        const ImVec2 barMin(tx, pos.y + barY);
        const ImVec2 barMax(tr, pos.y + barY + 5.0f);
        dl->AddRectFilled(barMin, barMax, CtrlBgU32(), 2.5f);
        if (frac > 0.0f)
        {
            const float* lo = S::health_low_color;
            const float* hi = S::health_high_color;
            const ImVec4 hc(lo[0] + (hi[0] - lo[0]) * frac,
                lo[1] + (hi[1] - lo[1]) * frac,
                lo[2] + (hi[2] - lo[2]) * frac, 1.0f);
            const float fillW = (barMax.x - barMin.x) * frac;
            if (fillW >= 0.75f)
                dl->AddRectFilled(barMin,
                    ImVec2(barMin.x + fillW, barMax.y),
                    ImGui::ColorConvertFloat4ToU32(hc),
                    ImMin(2.5f, fillW * 0.5f));
        }
        dl->AddRect(barMin, barMax, BorderU32(), 2.5f);
        char distBuf[48];
        if (found) snprintf(distBuf, sizeof(distBuf), "Distance: %.0fm", meters);
        else snprintf(distBuf, sizeof(distBuf), "Distance: --");
        infoLine(distanceY, TextDimU32(), distBuf);
    }
    inline void RenderSettingsPanel() { g_settingsOpen = false; }
    inline float g_lastFloatingScale = 1.0f;
    inline void UpdateFloatingWindowSizes()
    {
        const float next = MenuScale();
        if (fabsf(next - g_lastFloatingScale) < 0.001f) return;
        const float ratio = next / g_lastFloatingScale;
        for (ImVec2* size : { &g_themeSize, &g_explorerSize, &g_playerPreviewSize, &g_playersSize, &g_luaSize }) {
            size->x *= ratio; size->y *= ratio;
        }
        g_lastFloatingScale = next;
    }
    inline void RenderThemePanel()
    {
        UpdateFloatingWindowSizes();
        if (!g_themeOpen) { g_themeDragging = false; return; }
        ImGuiIO& io = ImGui::GetIO();
        g_themeSize.x = ImMax(380.0f * MenuScale(), g_themeSize.x);
        g_themeSize.y = ImMax(490.0f * MenuScale(), g_themeSize.y);
        if (g_themePos.x < 0.0f)
            g_themePos = ImVec2((io.DisplaySize.x - g_themeSize.x) * 0.5f,
                (io.DisplaySize.y - g_themeSize.y) * 0.5f);
        ClampPanelOnScreen(g_themePos, g_themeSize, io.DisplaySize);
        ImGui::SetNextWindowPos(g_themePos, ImGuiCond_Always);
        ImGui::SetNextWindowSize(g_themeSize, ImGuiCond_Always);
        ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(0, 0));
        ImGui::PushStyleVar(ImGuiStyleVar_WindowRounding, 9.0f);
        ImGui::PushStyleVar(ImGuiStyleVar_WindowBorderSize, 0.0f);
        ImGui::PushStyleColor(ImGuiCol_WindowBg, ImVec4(0, 0, 0, 0));
        if (ImGui::Begin("##uitheme", nullptr, ImGuiWindowFlags_NoDecoration |
            ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoSavedSettings))
        {
            ImFont* auxFont = SelectedMenuFont();
            if (!auxFont) auxFont = ImGui::GetFont();
            ImGui::PushFont(auxFont);
            const float nativeFontPx = ImMax(1.0f,
                ImGui::GetFontSize() / ImMax(0.01f, ImGui::GetCurrentWindow()->FontWindowScale));
            ImGui::SetWindowFontScale(OverlayFontPx() / nativeFontPx);
            ImDrawList* dl = ImGui::GetWindowDrawList();
            const ImVec2 pos = ImGui::GetWindowPos();
            const ImVec2 maxPos = pos + ImGui::GetWindowSize();
            DrawFloatingChrome(dl, pos, maxPos, "Theme  /  Appearance");
            const ImVec2 mouse = io.MousePos;
            const bool titleHover = mouse.x >= pos.x && mouse.x <= maxPos.x &&
                mouse.y >= pos.y && mouse.y < pos.y + 31.0f;
            if (!g_themeDragging && titleHover && ImGui::IsMouseClicked(0) && !IsModalActive())
            {
                g_themeDragging = true;
                g_themeDragOff = mouse - g_themePos;
            }
            if (g_themeDragging)
            {
                if (ImGui::IsMouseDown(0) && !IsModalActive())
                {
                    g_themePos = mouse - g_themeDragOff;
                    ClampPanelOnScreen(g_themePos, g_themeSize, io.DisplaySize);
                }
                else g_themeDragging = false;
            }
            ImGui::SetCursorPos(ImVec2(15.0f, 44.0f));
            ImGui::PushStyleColor(ImGuiCol_ChildBg, g_colGroup);
            ImGui::PushStyleColor(ImGuiCol_Border, SectionOutlineColor());
            ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(13.0f, 11.0f));
            ImGui::PushStyleVar(ImGuiStyleVar_ChildRounding, 7.0f);
            ImGui::BeginChild("##theme_controls", ImVec2(g_themeSize.x - 30.0f, g_themeSize.y - 60.0f),
                ImGuiChildFlags_Borders);
            ImGui::TextColored(g_accent1, "Appearance");
            ImGui::Separator();
            const char* names[] = { "Rose Noir","Cyan","Purple","Mint","Red","Amber","Halloween" };
            int preset = 0;
            for (int i = 0;i < 7;++i) if (g_themeMask & (1 << i)) { preset = i;break; }
            ImGui::SetNextItemWidth(-FLT_MIN);
            if (ImGui::Combo("##theme_preset", &preset, names, 7))
            {
                ApplyThemePalette(preset); g_themeMask = 1 << preset;
            }
            ImGui::Spacing();
            struct ColorRow { const char* title; ImVec4* value; };
            ColorRow rows[] = {
                {"Accent", &g_accent1}, {"Window", &g_colFrame}, {"Panels", &g_colGroup},
                {"Controls", &g_colCtrl}, {"Control outline", &g_colControlBorder},
                {"Hover", &g_colCtrlHov}, {"Window border", &g_colBorder},
                {"Top / bottom bar", &g_colChrome},
                {"Text", &g_colText}, {"Secondary text", &g_colTextDim}
            };
            for (int i = 0;i < 10;++i)
            {
                ImGui::PushID(i);
                ImGui::TextUnformatted(rows[i].title);


                ImGui::SameLine(0.0f, 8.0f);
                ImGui::SetCursorPosX(ImMax(ImGui::GetCursorPosX(), ImGui::GetWindowContentRegionMax().x - 44.0f));
                ImGui::ColorEdit4("##swatch", &rows[i].value->x,
                    ImGuiColorEditFlags_NoInputs | ImGuiColorEditFlags_NoLabel | ImGuiColorEditFlags_AlphaPreviewHalf);
                ImGui::PopID();
            }
            ImGui::Spacing();
            ui::checkbox("Black text outline", &g_textOutline);
            ImGui::Spacing();
            if (ImGui::Button("Restore Rose Noir", ImVec2(-FLT_MIN, 27.0f)))
            {
                ApplyThemePalette(0); g_themeMask = 1;
            }
            ImGui::EndChild();
            ImGui::PopStyleVar(2);
            ImGui::PopStyleColor(2);
            ResizeFloatingPanel("##theme_grip", g_themeSize, ImVec2(380.0f, 490.0f) * MenuScale());
            ImGui::PopFont();
        }
        ImGui::End();
        ImGui::PopStyleColor();
        ImGui::PopStyleVar(3);
    }
    inline void RenderExplorerPanel()
    {
        UpdateFloatingWindowSizes();
        static bool s_wasOpen = false;
        if (!g_explorerOpen)
        {
            if (s_wasOpen)
            {
                thenwefuckin::explorer::on_close();
                s_wasOpen = false;
            }
            g_explorerDragging = false;
            return;
        }
        s_wasOpen = true;
        ImGuiIO& io = ImGui::GetIO();
        if (g_explorerPos.x < 0.0f)
        {
            ImVec2 center = ImVec2(io.DisplaySize.x * 0.5f, io.DisplaySize.y * 0.5f);
            g_explorerPos = ImVec2(center.x - g_menuSize.x * 0.5f - g_explorerSize.x - 20.0f, center.y - g_explorerSize.y * 0.5f);
        }
        ClampPanelOnScreen(g_explorerPos, g_explorerSize, io.DisplaySize);
        ImGui::SetNextWindowSize(g_explorerSize, ImGuiCond_Always);
        ImGui::SetNextWindowPos(g_explorerPos, ImGuiCond_Always);
        ImGui::PushStyleVar(ImGuiStyleVar_WindowRounding, 8.0f);
        ImGui::PushStyleVar(ImGuiStyleVar_WindowBorderSize, 0.0f);
        ImGui::PushStyleVar(ImGuiStyleVar_ChildBorderSize, 0.0f);
        ImGui::PushStyleVar(ImGuiStyleVar_FrameBorderSize, 0.0f);
        ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(0.0f, 0.0f));
        ImGui::PushStyleColor(ImGuiCol_WindowBg, ImVec4(0, 0, 0, 0));
        ImGuiWindowFlags flags = ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_NoMove;
        if (ImGui::Begin("##uiexplorer", nullptr, flags))
        {
            ImFont* auxFont = SelectedMenuFont();
            if (!auxFont) auxFont = ImGui::GetFont();
            ImGui::PushFont(auxFont);
            const float nativeFontPx = ImMax(1.0f,
                ImGui::GetFontSize() / ImMax(0.01f, ImGui::GetCurrentWindow()->FontWindowScale));
            ImGui::SetWindowFontScale(OverlayFontPx() / nativeFontPx);
            ImDrawList* dl = ImGui::GetWindowDrawList();
            ImVec2 pos = ImGui::GetWindowPos();
            ImVec2 size = ImGui::GetWindowSize();
            pos.x = floorf(pos.x);
            pos.y = floorf(pos.y);
            ImVec2 max = ImVec2(floorf(pos.x + size.x), floorf(pos.y + size.y));
            const ImU32 col_outline = IM_COL32(0, 0, 0, 255);
            ImFont* f = SelectedMenuFont();
            if (!f) f = g_fontSmall ? g_fontSmall : ImGui::GetFont();
            (void)f;
            thenwefuckin::explorer::render(dl, pos, max);


            DrawFloatingChrome(dl, pos, max, "[+] Explorer");
            ImVec2 m = io.MousePos;
            bool titleHover = (m.x >= pos.x && m.x <= max.x && m.y >= pos.y && m.y <= pos.y + 22.0f);
            if (!g_explorerDragging && ImGui::IsMouseClicked(0) && titleHover &&
                !IsModalActive() && !g_navBarHov)
            {
                g_explorerDragging = true;
                g_explorerDragOff = ImVec2(m.x - g_explorerPos.x, m.y - g_explorerPos.y);
            }
            if (g_explorerDragging)
            {
                if (ImGui::IsMouseDown(0))
                {
                    g_explorerPos.x = m.x - g_explorerDragOff.x;
                    g_explorerPos.y = m.y - g_explorerDragOff.y;
                }
                else
                {
                    g_explorerDragging = false;
                }
            }
            ResizeFloatingPanel("##corner_grip", g_explorerSize, ImVec2(540.0f, 400.0f) * MenuScale());
            ImGui::PopFont();
        }
        ImGui::End();
        ImGui::PopStyleColor(1);
        ImGui::PopStyleVar(5);
    }
    inline void RenderPlayerPreviewPanel()
    {
        UpdateFloatingWindowSizes();
        if (!g_playerPreviewOpen)
        {
            return;
        }
        ImGuiIO& io = ImGui::GetIO();
        if (g_playerPreviewPos.x < 0.0f)
        {
            ImVec2 center = ImVec2(io.DisplaySize.x * 0.5f, io.DisplaySize.y * 0.5f);
            g_playerPreviewPos = ImVec2(center.x + g_menuSize.x * 0.5f + 20.0f, center.y - g_playerPreviewSize.y * 0.5f);
        }
        ClampPanelOnScreen(g_playerPreviewPos, g_playerPreviewSize, io.DisplaySize);
        ImGui::SetNextWindowSize(g_playerPreviewSize, ImGuiCond_Always);
        ImGui::SetNextWindowPos(g_playerPreviewPos, ImGuiCond_Always);
        ImGui::PushStyleVar(ImGuiStyleVar_WindowRounding, 8.0f);
        ImGui::PushStyleVar(ImGuiStyleVar_WindowBorderSize, 0.0f);
        ImGui::PushStyleVar(ImGuiStyleVar_ChildBorderSize, 0.0f);
        ImGui::PushStyleVar(ImGuiStyleVar_FrameBorderSize, 0.0f);
        ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(0.0f, 0.0f));
        ImGui::PushStyleColor(ImGuiCol_WindowBg, ImVec4(0, 0, 0, 0));
        ImGuiWindowFlags flags = ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_NoMove;
        if (ImGui::Begin("##uiplayerpreview", nullptr, flags))
        {
            ImFont* auxFont = SelectedMenuFont();
            if (!auxFont) auxFont = ImGui::GetFont();
            ImGui::PushFont(auxFont);
            const float nativeFontPx = ImMax(1.0f,
                ImGui::GetFontSize() / ImMax(0.01f, ImGui::GetCurrentWindow()->FontWindowScale));
            ImGui::SetWindowFontScale(OverlayFontPx() / nativeFontPx);
            ImDrawList* dl = ImGui::GetWindowDrawList();
            ImVec2 pos = ImGui::GetWindowPos();
            ImVec2 size = ImGui::GetWindowSize();
            pos.x = floorf(pos.x);
            pos.y = floorf(pos.y);
            ImVec2 max = ImVec2(floorf(pos.x + size.x), floorf(pos.y + size.y));
            const ImU32 col_outline = IM_COL32(0, 0, 0, 255);
            DrawFloatingChrome(dl, pos, max, "ESP Preview");
            {
                ImVec2 m = io.MousePos;
                bool onBar = (m.x >= pos.x && m.x <= max.x && m.y >= pos.y && m.y <= pos.y + 20.0f);
                if (!g_playerPreviewDragging && onBar && !IsModalActive() && g_activeBindId == nullptr && ImGui::IsMouseClicked(0))
                {
                    g_playerPreviewDragging = true;
                    g_playerPreviewDragOff = ImVec2(m.x - g_playerPreviewPos.x, m.y - g_playerPreviewPos.y);
                }
                if (g_playerPreviewDragging)
                {
                    if (ImGui::IsMouseDown(0) && !IsModalActive())
                    {
                        g_playerPreviewPos.x = floorf(m.x - g_playerPreviewDragOff.x);
                        g_playerPreviewPos.y = floorf(m.y - g_playerPreviewDragOff.y);
                    }
                    else
                    {
                        g_playerPreviewDragging = false;
                    }
                }
            }
            ImFont* f = SelectedMenuFont();
            if (!f) f = g_fontSmall ? g_fontSmall : ImGui::GetFont();
            const float optH = 66.0f;
            ImVec2 omin = ImVec2(pos.x + 14.0f, max.y - 10.0f - optH);
            ImVec2 omax = ImVec2(max.x - 14.0f, max.y - 10.0f);
            ImVec2 gmin = ImVec2(pos.x + 14.0f, pos.y + 38.0f);
            ImVec2 gmax = ImVec2(max.x - 14.0f, omin.y - 8.0f);
            DrawGroupBox(dl, gmin, gmax, "player", f, OverlayFontPx(), GroupU32(), BorderU32(), col_outline);
            thenwefuckin::visual::preview::render(dl, ImVec2(gmin.x + 6.0f, gmin.y + 8.0f), ImVec2(gmax.x - 6.0f, gmax.y - 6.0f));
            DrawGroupBox(dl, omin, omax, "options", f, OverlayFontPx(), GroupU32(), BorderU32(), col_outline);
            DrawCheckbox(dl, ImVec2(omin.x + 12.0f, omin.y + 18.0f), &g_previewSpin, "Spin", f, OverlayFontPx());
            DrawCheckbox(dl, ImVec2(omin.x + 12.0f, omin.y + 38.0f), &g_previewAnimateHp, "Animate HP", f, OverlayFontPx());
            ResizeFloatingPanel("##corner_grip", g_playerPreviewSize, ImVec2(280.0f, 380.0f) * MenuScale());
            ImGui::PopFont();
        }
        ImGui::End();
        ImGui::PopStyleColor(1);
        ImGui::PopStyleVar(5);
    }
    inline void RenderPlayersPanel()
    {
        UpdateFloatingWindowSizes();
        if (!g_playersOpen) { g_playersDragging = false; return; }
        ImGuiIO& io = ImGui::GetIO();
        const ImVec2 display = io.DisplaySize;

        const ImVec2 maxPanel(ImMax(420.0f, display.x - 20.0f), ImMax(340.0f, display.y - 20.0f));
        const ImVec2 minPanel(ImMin(790.0f * MenuScale(), maxPanel.x),
            ImMin(560.0f * MenuScale(), maxPanel.y));
        g_playersSize.x = std::clamp(g_playersSize.x, minPanel.x, maxPanel.x);
        g_playersSize.y = std::clamp(g_playersSize.y, minPanel.y, maxPanel.y);
        if (g_playersPos.x < 0.0f)
            g_playersPos = ImVec2((display.x - g_playersSize.x) * 0.5f, (display.y - g_playersSize.y) * 0.5f);
        ClampPanelOnScreen(g_playersPos, g_playersSize, display);
        ImGui::SetNextWindowPos(g_playersPos, ImGuiCond_Always);
        ImGui::SetNextWindowSize(g_playersSize, ImGuiCond_Always);
        ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(0, 0));
        ImGui::PushStyleVar(ImGuiStyleVar_WindowRounding, 9.0f);
        ImGui::PushStyleVar(ImGuiStyleVar_WindowBorderSize, 0.0f);
        ImGui::PushStyleColor(ImGuiCol_WindowBg, ImVec4(0, 0, 0, 0));
        if (ImGui::Begin("##uiplayers", nullptr, ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_NoMove |
            ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoSavedSettings))
        {
            ImFont* auxFont = SelectedMenuFont();
            if (!auxFont) auxFont = ImGui::GetFont();
            ImGui::PushFont(auxFont);
            const float nativeFontPx = ImMax(1.0f,
                ImGui::GetFontSize() / ImMax(0.01f, ImGui::GetCurrentWindow()->FontWindowScale));
            ImGui::SetWindowFontScale(OverlayFontPx() / nativeFontPx);
            const ImVec2 pos = ImGui::GetWindowPos();
            const ImVec2 size = ImGui::GetWindowSize();
            const ImVec2 max = pos + size;
            ImDrawList* dl = ImGui::GetWindowDrawList();
            DrawFloatingChrome(dl, pos, max, "Player List");

            const ImVec2 mouse = io.MousePos;
            const bool titleHover = mouse.x >= pos.x && mouse.x <= max.x && mouse.y >= pos.y && mouse.y < pos.y + 31.0f;
            if (!g_playersDragging && titleHover && ImGui::IsMouseClicked(0) && !IsModalActive())
            {
                g_playersDragging = true;g_playersDragOff = mouse - g_playersPos;
            }
            if (g_playersDragging)
            {
                if (ImGui::IsMouseDown(0))
                {
                    g_playersPos = mouse - g_playersDragOff;ClampPanelOnScreen(g_playersPos, g_playersSize, display);
                }
                else g_playersDragging = false;
            }

            struct PlayerRow { std::string name; long long uid = 0; uintptr_t address = 0; bool local = false; };
            using PlayerRole = thenwefuckin::visual::players::friends::PlayerRole;
            auto getPlayerRole = [](const PlayerRow& p) -> PlayerRole {
                if (thenwefuckin::settings::is_priority_uid(p.uid))
                    return PlayerRole::Priority;
                return thenwefuckin::visual::players::friends::get_role(
                    p.address, (std::uint64_t)p.uid);
                };
            auto roleRowColor = [](PlayerRole role, bool active, bool hovered) -> ImU32 {
                namespace rs = thenwefuckin::visual::players::role_style;
                const float* roleColor = role == PlayerRole::Priority ? rs::priority_color :
                    role == PlayerRole::Whitelist ? rs::whitelist_color : nullptr;
                const ImVec4 base = active ? ImVec4(g_colCtrlHov.x, g_colCtrlHov.y, g_colCtrlHov.z, 1.f) :
                    hovered ? ImVec4(g_colCtrlHov.x, g_colCtrlHov.y, g_colCtrlHov.z, 1.f) :
                    ImVec4(g_colCtrl.x, g_colCtrl.y, g_colCtrl.z, 1.f);
                if (!roleColor) return ImGui::ColorConvertFloat4ToU32(base);
                const float blend = active ? 0.56f : hovered ? 0.46f : 0.36f;
                const ImVec4 tint(roleColor[0], roleColor[1], roleColor[2], 1.0f);
                return ImGui::ColorConvertFloat4ToU32(ImLerp(base, tint, blend));
                };
            auto roleBorderColor = [](PlayerRole role) -> ImU32 {
                namespace rs = thenwefuckin::visual::players::role_style;
                const float* c = role == PlayerRole::Priority ? rs::priority_color :
                    role == PlayerRole::Whitelist ? rs::whitelist_color : nullptr;
                return c ? ImGui::ColorConvertFloat4ToU32(ImVec4(c[0], c[1], c[2], 0.9f)) : AccentAlphaU32(130);
                };
            auto setPlayerRole = [](const PlayerRow& p, PlayerRole role, uintptr_t modelAddr = 0) {
                const bool wasPriority = thenwefuckin::settings::is_priority_uid(p.uid);
                const bool wantsPriority = role == PlayerRole::Priority;
                if (wasPriority != wantsPriority)
                    thenwefuckin::settings::toggle_priority_uid(p.uid);
                thenwefuckin::visual::players::friends::set_role(
                    p.address, modelAddr, (std::uint64_t)p.uid, role);
                };
            std::vector<PlayerRow> players;
            if (thenwefuckin::g_proc && thenwefuckin::g_proc->connected())
            {
                for (auto& pl : thenwefuckin::g_ctx.player_list())
                {
                    if (!pl.addr)continue;
                    std::string name = pl.name();
                    if (name.empty())continue;
                    PlayerRow p;
                    p.name = name;
                    p.uid = thenwefuckin::g_proc->read<long long>(pl.addr + Offsets::Player::UserId);
                    p.address = pl.addr;
                    p.local = thenwefuckin::g_ctx.local_player.addr && pl.addr == thenwefuckin::g_ctx.local_player.addr;
                    players.push_back(p);
                }
            }
            static uintptr_t selected = 0;
            bool selectedExists = false;
            for (const PlayerRow& p : players)if (p.address == selected)selectedExists = true;
            if (!selectedExists)
            {
                selected = players.empty() ? 0 : players[0].address;
                for (const PlayerRow& p : players)if (p.local) { selected = p.address;break; }
            }


            char countText[24];snprintf(countText, sizeof(countText), "%u", (unsigned)players.size());
            const float countX = pos.x + 37.0f + ImGui::CalcTextSize("Player List").x;
            const float countW = ImGui::CalcTextSize(countText).x + 13.0f;
            dl->AddRectFilled(ImVec2(countX, pos.y + 7.0f), ImVec2(countX + countW, pos.y + 25.0f),
                AccentAlphaU32(32), 9.0f);
            DrawThemedText(dl, ImVec2(countX + 6.5f, pos.y + 9.0f), AccentU32(), countText);

            const float margin = 12.0f;
            const float gap = 11.0f;
            const float usableW = size.x - 2.0f * margin - gap;
            const float leftW = ImMax(200.0f, ImMin(floorf(usableW * 0.55f), usableW - 175.0f));
            const float rightW = usableW - leftW;
            const float y = pos.y + 45.0f;
            const float panelH = ImMax(150.0f, max.y - y - 12.0f);
            const float innerPad = 10.0f;
            const float searchH = 34.0f;
            const ImVec2 leftPos(pos.x + margin, y);
            const ImVec2 rightPos(leftPos.x + leftW + gap, y);


            ImGui::SetCursorScreenPos(leftPos);
            ImGui::PushStyleColor(ImGuiCol_ChildBg, g_colGroup);
            ImGui::PushStyleColor(ImGuiCol_Border, SectionOutlineColor());
            ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(0, 0));
            ImGui::PushStyleVar(ImGuiStyleVar_ChildRounding, 8.0f);
            ImGui::BeginChild("##player_list_panel", ImVec2(leftW, panelH), ImGuiChildFlags_Borders,
                ImGuiWindowFlags_NoScrollbar | ImGuiWindowFlags_NoScrollWithMouse);
            ImGui::SetCursorScreenPos(leftPos + ImVec2(innerPad, innerPad));
            const float switchW = 48.0f;
            const float searchW = ImMax(64.0f, leftW - 2.0f * innerPad - 2.0f * switchW - 11.0f);
            ImGui::PushStyleVar(ImGuiStyleVar_FramePadding, ImVec2(10.0f,
                ImMax(2.0f, (searchH - ImGui::GetFontSize()) * 0.5f)));
            ImGui::PushStyleVar(ImGuiStyleVar_FrameRounding, 6.0f);
            ImGui::SetNextItemWidth(searchW);
            ImGui::InputTextWithHint("##player_search", "Search players...", g_playersSearch, sizeof(g_playersSearch));
            ImGui::PopStyleVar(2);
            ImGui::SameLine(0, 7.0f);
            ImGui::PushStyleColor(ImGuiCol_Button, !g_playersGrid ? ImVec4(g_accent1.x, g_accent1.y, g_accent1.z, 0.25f) : g_colCtrl);
            ImGui::PushStyleColor(ImGuiCol_Border, !g_playersGrid ? SectionOutlineColor() : g_colControlBorder);
            if (ImGui::Button("List##players", ImVec2(switchW, searchH)))g_playersGrid = false;
            ImGui::PopStyleColor(2);
            ImGui::SameLine(0, 4.0f);
            ImGui::PushStyleColor(ImGuiCol_Button, g_playersGrid ? ImVec4(g_accent1.x, g_accent1.y, g_accent1.z, 0.25f) : g_colCtrl);
            ImGui::PushStyleColor(ImGuiCol_Border, g_playersGrid ? SectionOutlineColor() : g_colControlBorder);
            if (ImGui::Button("Grid##players", ImVec2(switchW, searchH)))g_playersGrid = true;
            ImGui::PopStyleColor(2);
            ImGui::SetCursorScreenPos(leftPos + ImVec2(innerPad, innerPad + searchH + 8.0f));
            ImGui::Checkbox("Priority##players_filter_priority", &g_playersOnlyPriority);
            ImGui::SameLine(0, 14.0f);
            ImGui::Checkbox("Whitelist##players_filter_whitelist", &g_playersOnlyWhitelist);

            std::string filter(g_playersSearch);
            std::transform(filter.begin(), filter.end(), filter.begin(), [](unsigned char c) {return(char)std::tolower(c);});
            std::vector<size_t> visible;
            for (size_t i = 0;i < players.size();++i)
            {
                std::string name = players[i].name;
                std::transform(name.begin(), name.end(), name.begin(), [](unsigned char c) {return(char)std::tolower(c);});
                const PlayerRole role = getPlayerRole(players[i]);
                const bool roleMatches = (!g_playersOnlyPriority && !g_playersOnlyWhitelist) ||
                    (g_playersOnlyPriority && role == PlayerRole::Priority) ||
                    (g_playersOnlyWhitelist && role == PlayerRole::Whitelist);
                if (roleMatches && (filter.empty() || name.find(filter) != std::string::npos ||
                    std::to_string(players[i].uid).find(filter) != std::string::npos)) visible.push_back(i);
            }


            if (!visible.empty() && std::none_of(visible.begin(), visible.end(), [&](size_t i) { return players[i].address == selected; }))
                selected = players[visible.front()].address;
            const float resultsTop = innerPad + searchH + 37.0f;
            ImGui::SetCursorScreenPos(leftPos + ImVec2(innerPad, resultsTop));
            ImGui::PushStyleColor(ImGuiCol_ChildBg, ImVec4(0, 0, 0, 0));
            ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(0, 0));
            ImGui::PushStyleVar(ImGuiStyleVar_ItemSpacing, ImVec2(0, 2.0f));
            ImGui::BeginChild("##player_list_results",
                ImVec2(leftW - 2.0f * innerPad, ImMax(35.0f, panelH - resultsTop - innerPad)),
                ImGuiChildFlags_None, ImGuiWindowFlags_None);
            if (visible.empty())
            {
                ImGui::Dummy(ImVec2(1.0f, 12.0f));ImGui::TextDisabled("No players found");
            }
            else if (!g_playersGrid)
            {
                const float rowH = 54.0f;
                const float rowW = ImGui::GetContentRegionAvail().x;
                for (size_t idx : visible)
                {
                    const PlayerRow& p = players[idx];
                    ImGui::PushID((int)idx);
                    const ImVec2 rp = ImGui::GetCursorScreenPos();
                    ImGui::InvisibleButton("##player_row", ImVec2(rowW, rowH));
                    const bool hovered = ImGui::IsItemHovered();
                    if (hovered && ImGui::IsItemClicked()) { selected = p.address;UiClick(); }
                    const bool active = (selected == p.address);
                    const PlayerRole rowRole = getPlayerRole(p);
                    ImDrawList* rdl = ImGui::GetWindowDrawList();
                    const ImVec2 rr = rp + ImVec2(rowW, rowH);
                    rdl->AddRectFilled(rp, rr, roleRowColor(rowRole, active, hovered), 8.0f);
                    if (active) rdl->AddRect(rp, rr, roleBorderColor(rowRole), 8.0f, 0, 1.3f);
                    const ImVec2 avatar0 = rp + ImVec2(7.0f, 7.0f);
                    ID3D11ShaderResourceView* avatar = thenwefuckin::visual::players::avatars::avatar_for(p.uid);
                    if (avatar) rdl->AddImage((ImTextureID)avatar, avatar0, avatar0 + ImVec2(40.0f, 40.0f));
                    else rdl->AddCircleFilled(avatar0 + ImVec2(20, 20), 19.0f, CtrlHovU32());
                    const char* badge = p.local ? "You" : rowRole == PlayerRole::Priority ? "Priority" :
                        rowRole == PlayerRole::Whitelist ? "Whitelist" : "Neutral";
                    const float badgeWidth = ImGui::CalcTextSize(badge).x + 13.0f;
                    const float badgeX = rr.x - badgeWidth - 8.0f;
                    rdl->AddRectFilled(ImVec2(badgeX, rp.y + 17.0f), ImVec2(rr.x - 8.0f, rp.y + 37.0f),
                        p.local ? AccentAlphaU32(35) : CtrlHovU32(), 9.0f);
                    rdl->PushClipRect(rp + ImVec2(54, 0), ImVec2(ImMax(rp.x + 54.f, badgeX - 6.0f), rr.y), true);
                    DrawThemedText(rdl, rp + ImVec2(54.0f, 11.0f), TextU32(), p.name.c_str());
                    char id[48];snprintf(id, sizeof(id), "ID: %lld", p.uid);
                    DrawThemedText(rdl, rp + ImVec2(54.0f, 30.0f), TextDimU32(), id);
                    rdl->PopClipRect();
                    DrawThemedText(rdl, ImVec2(badgeX + 6.5f, rp.y + 19.0f), p.local ? AccentU32() : TextU32(), badge);
                    ImGui::PopID();
                }
            }
            else
            {
                const float cardGap = 5.0f;
                const float regionW = ImGui::GetContentRegionAvail().x;
                const int columns = ImMax(1, ImMin(4, (int)((regionW + cardGap) / 152.0f)));
                const float cardW = (regionW - cardGap * (columns - 1)) / columns;
                for (size_t n = 0;n < visible.size();++n)
                {
                    const size_t idx = visible[n];
                    const PlayerRow& p = players[idx];
                    if (n % (size_t)columns != 0)ImGui::SameLine(0, cardGap);
                    ImGui::PushID((int)idx);
                    const ImVec2 cp = ImGui::GetCursorScreenPos();
                    ImGui::InvisibleButton("##player_card", ImVec2(cardW, 180.0f));
                    if (ImGui::IsItemClicked()) { selected = p.address;UiClick(); }
                    const bool active = selected == p.address;
                    const bool hovered = ImGui::IsItemHovered();
                    const PlayerRole cardRole = getPlayerRole(p);
                    ImDrawList* cdl = ImGui::GetWindowDrawList();
                    cdl->AddRectFilled(cp, cp + ImVec2(cardW, 180), roleRowColor(cardRole, active, hovered), 8.0f);
                    if (active) cdl->AddRect(cp, cp + ImVec2(cardW, 180), roleBorderColor(cardRole), 8.0f, 0, 1.3f);
                    const ImVec2 im = cp + ImVec2(7, 7);
                    const float iw = cardW - 14.0f;
                    cdl->AddRectFilled(im, im + ImVec2(iw, 118),
                        roleRowColor(cardRole, active, hovered), 5.0f);
                    ID3D11ShaderResourceView* avatar = thenwefuckin::visual::players::avatars::avatar_for(p.uid);
                    if (avatar)
                    {
                        const float aw = ImMin(iw - 7.0f, 108.0f);
                        const ImVec2 ap(im.x + (iw - aw) * 0.5f, im.y + (118.0f - aw) * 0.5f);
                        cdl->AddImage((ImTextureID)avatar, ap, ap + ImVec2(aw, aw));
                    }
                    const char* badge = p.local ? "You" : cardRole == PlayerRole::Priority ? "Priority" :
                        cardRole == PlayerRole::Whitelist ? "Whitelist" : "Neutral";
                    const float tw = ImGui::CalcTextSize(badge).x;
                    cdl->AddRectFilled(ImVec2(im.x + iw - tw - 14, im.y + 5), ImVec2(im.x + iw - 4, im.y + 23), CtrlHovU32(), 9);
                    DrawThemedText(cdl, ImVec2(im.x + iw - tw - 9, im.y + 7), p.local ? AccentU32() : TextDimU32(), badge);
                    cdl->PushClipRect(cp + ImVec2(7, 124), cp + ImVec2(cardW - 7, 180), true);
                    DrawThemedText(cdl, cp + ImVec2(8, 132), active ? AccentU32() : TextU32(), p.name.c_str());
                    char id[48];snprintf(id, sizeof(id), "ID: %lld", p.uid);
                    DrawThemedText(cdl, cp + ImVec2(8, 151), TextDimU32(), id);
                    cdl->PopClipRect();
                    ImGui::PopID();
                }
            }
            ImGui::EndChild();
            ImGui::PopStyleVar(2);
            ImGui::PopStyleColor();
            ImGui::EndChild();
            ImGui::PopStyleVar(2);
            ImGui::PopStyleColor(2);


            ImGui::SetCursorScreenPos(rightPos);
            ImGui::PushStyleColor(ImGuiCol_ChildBg, g_colGroup);
            ImGui::PushStyleColor(ImGuiCol_Border, SectionOutlineColor());
            ImGui::PushStyleVar(ImGuiStyleVar_ChildRounding, 8.0f);
            ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(12, 12));
            ImGui::PushStyleVar(ImGuiStyleVar_ItemSpacing, ImVec2(7, 6));
            ImGui::BeginChild("##player_profile", ImVec2(rightW, panelH), ImGuiChildFlags_Borders,
                ImGuiWindowFlags_AlwaysVerticalScrollbar);
            const PlayerRow* sel = nullptr;
            for (const PlayerRow& p : players)if (p.address == selected) { sel = &p;break; }
            if (!sel)
                ImGui::TextDisabled("Select a player to see details");
            else
            {
                ImGui::PushID((void*)sel->address);
                const float heroSize = ImMin(108.0f * MenuScale(), ImMax(64.0f, ImGui::GetContentRegionAvail().x - 20.0f));
                const float heroX = ImMax(0.0f, (ImGui::GetContentRegionAvail().x - heroSize) * 0.5f);
                ImGui::SetCursorPosX(ImGui::GetCursorPosX() + heroX);
                const ImVec2 ap = ImGui::GetCursorScreenPos();
                ImGui::Dummy(ImVec2(heroSize, heroSize));
                ImDrawList* portraitDl = ImGui::GetWindowDrawList();
                const PlayerRole heroRole = getPlayerRole(*sel);
                portraitDl->AddRectFilled(ap, ap + ImVec2(heroSize, heroSize),
                    roleRowColor(heroRole, true, false), 12.0f);
                ID3D11ShaderResourceView* avatar = thenwefuckin::visual::players::avatars::avatar_for(sel->uid);
                if (avatar)
                    portraitDl->AddImageRounded((ImTextureID)avatar,
                        ap + ImVec2(4, 4), ap + ImVec2(heroSize - 4, heroSize - 4),
                        ImVec2(0, 0), ImVec2(1, 1), IM_COL32(255, 255, 255, 255),
                        9.0f, 0);
                else
                    portraitDl->AddCircleFilled(ap + ImVec2(heroSize * 0.5f, heroSize * 0.5f),
                        heroSize * 0.37f, CtrlHovU32());
                portraitDl->AddRect(ap, ap + ImVec2(heroSize, heroSize),
                    roleBorderColor(heroRole), 12.0f, 0, 2.0f);
                ImGui::Spacing();
                std::string profileName = sel->name;
                const float maxNameWidth = ImMax(70.0f, ImGui::GetContentRegionAvail().x - 6.0f);
                while (profileName.size() > 2 &&
                    ImGui::CalcTextSize((profileName + "...").c_str()).x > maxNameWidth)
                    profileName.pop_back();
                if (profileName != sel->name) profileName += "...";
                const float nameWidth = ImGui::CalcTextSize(profileName.c_str()).x;
                ImGui::SetCursorPosX(ImGui::GetCursorPosX() + ImMax(0.0f, (ImGui::GetContentRegionAvail().x - nameWidth) * 0.5f));
                ImGui::TextColored(g_colText, "%s", profileName.c_str());
                if (ImGui::IsItemHovered()) ImGui::SetTooltip("%s", sel->name.c_str());
                char profileUid[48]; snprintf(profileUid, sizeof(profileUid), "ID: %lld", sel->uid);
                const float uidWidth = ImGui::CalcTextSize(profileUid).x;
                ImGui::SetCursorPosX(ImGui::GetCursorPosX() + ImMax(0.0f, (ImGui::GetContentRegionAvail().x - uidWidth) * 0.5f));
                ImGui::TextColored(g_colTextDim, "%s", profileUid);
                ImGui::Spacing();ImGui::Separator();ImGui::Spacing();

                std::string team = "None", state = "Unknown", tool = "None";
                float health = -1.0f, maxHealth = 100.0f;
                if (thenwefuckin::g_proc && thenwefuckin::g_proc->connected() && sel->address)
                {
                    const uintptr_t teamAddress = thenwefuckin::g_proc->read<uintptr_t>(sel->address + Offsets::Player::Team);
                    if (teamAddress)
                    {
                        const std::string value = thenwefuckin::node{ teamAddress }.name();
                        if (!value.empty())team = value;
                    }
                    thenwefuckin::node character = thenwefuckin::g_ctx.get_character(thenwefuckin::node{ sel->address });
                    if (character)
                    {
                        float actualMax = 0.0f;
                        thenwefuckin::node humanoid = thenwefuckin::find_live_humanoid(character, &health, &actualMax);
                        if (actualMax > 0.0f)maxHealth = actualMax;
                        state = (health <= 0 && humanoid) ? "Dead" : humanoid ? "Alive" : "Unknown";
                        thenwefuckin::node held = character.find_child_of_class("Tool");
                        if (held && !held.name().empty())tool = held.name();
                    }
                }
                auto detailRow = [&](const char* label, const std::string& value)
                    {
                        ImGui::TextColored(g_colTextDim, "%s", label);
                        ImGui::SameLine();
                        const float rightEdge = ImGui::GetWindowContentRegionMax().x;
                        const float valueWidth = ImGui::CalcTextSize(value.c_str()).x;
                        ImGui::SetCursorPosX(ImMax(ImGui::GetCursorPosX(), rightEdge - valueWidth));
                        ImGui::TextUnformatted(value.c_str());
                        if (ImGui::IsItemHovered())ImGui::SetTooltip("%s", value.c_str());
                    };
                char uid[48];snprintf(uid, sizeof(uid), "%lld", sel->uid);
                detailRow("USER ID", uid);
                detailRow("TEAM", team);
                ImGui::Spacing();ImGui::Separator();ImGui::Spacing();
                ImGui::TextColored(g_colTextDim, "STATUS");
                ImGui::SetNextItemWidth(-FLT_MIN);
                if (sel->local)
                {
                    ImGui::PushStyleColor(ImGuiCol_FrameBg, g_colCtrl);
                    ImGui::BeginDisabled();
                    const char* selfOptions[] = { "You" };int selfStatus = 0;
                    ImGui::Combo("##player_status", &selfStatus, selfOptions, 1);
                    ImGui::EndDisabled();
                    ImGui::PopStyleColor();
                }
                else
                {
                    const PlayerRole existingRole = getPlayerRole(*sel);
                    int current = existingRole == PlayerRole::Priority ? 1 :
                        existingRole == PlayerRole::Whitelist ? 2 : 0;
                    const char* relationOptions[] = { "Neutral", "Priority", "Whitelist" };
                    if (ImGui::Combo("##player_status", &current, relationOptions, 3))
                    {
                        uintptr_t model = 0;
                        thenwefuckin::node ch = thenwefuckin::g_ctx.get_character(thenwefuckin::node{ sel->address });
                        if (ch) model = ch.addr;
                        current = (std::clamp)(current, 0, 2);
                        const PlayerRole selectedRole = current == 1 ? PlayerRole::Priority :
                            current == 2 ? PlayerRole::Whitelist : PlayerRole::Neutral;
                        setPlayerRole(*sel, selectedRole, model);
                    }
                }
                ImGui::Spacing();
                const float bWidth = ImMax(75.0f, (ImGui::GetContentRegionAvail().x - 7.0f) * 0.5f);
                const bool watching = thenwefuckin::misc::spectate::is_spectating(sel->address);
                if (ImGui::Button("Teleport", ImVec2(bWidth, 30.0f)))
                    thenwefuckin::misc::spectate::teleport_to(sel->address);
                ImGui::SameLine(0, 7.0f);
                if (ImGui::Button("Spectate", ImVec2(bWidth, 30.0f)))
                {
                    if (!watching)thenwefuckin::misc::spectate::toggle(sel->address);
                }
                ImGui::BeginDisabled(!watching);
                if (ImGui::Button("Unspectate", ImVec2(bWidth, 30.0f)))
                    thenwefuckin::misc::spectate::toggle(sel->address);
                ImGui::EndDisabled();
                ImGui::SameLine(0, 7.0f);
                if (ImGui::Button("Copy ID", ImVec2(bWidth, 30.0f)))ImGui::SetClipboardText(uid);


                ImGui::Spacing();ImGui::Separator();
                detailRow("STATE", state);
                detailRow("EQUIPPED", tool);
                if (health >= 0.0f)
                {
                    ImGui::TextColored(g_colTextDim, "HEALTH  %.0f / %.0f", health, maxHealth);
                    ImGui::PushStyleColor(ImGuiCol_PlotHistogram, g_accent1);
                    ImGui::ProgressBar(std::clamp(health / ImMax(1.0f, maxHealth), 0.0f, 1.0f), ImVec2(-FLT_MIN, 5), "");
                    ImGui::PopStyleColor();
                }
                ImGui::Spacing();
                if (ImGui::Button("Refresh Preview", ImVec2(-FLT_MIN, 27.0f)))
                    thenwefuckin::visual::preview::refresh();
                ImGui::PopID();
            }
            ImGui::EndChild();
            ImGui::PopStyleVar(3);
            ImGui::PopStyleColor(2);
            ResizeFloatingPanel("##corner_grip", g_playersSize, minPanel);
            ImGui::PopFont();
        }
        ImGui::End();
        ImGui::PopStyleColor();
        ImGui::PopStyleVar(3);
    }

    inline void RenderLuaPanel()
    {
        UpdateFloatingWindowSizes();
        if (!g_luaOpen)
        {
            g_luaDragging = false;
            return;
        }
        ImGuiIO& io = ImGui::GetIO();
        if (g_luaPos.x < 0.0f)
        {
            ImVec2 center = ImVec2(io.DisplaySize.x * 0.5f, io.DisplaySize.y * 0.5f);
            g_luaPos = ImVec2(center.x - g_menuSize.x * 0.5f - g_luaSize.x - 20.0f, center.y - g_luaSize.y * 0.5f + 40.0f);
        }
        ClampPanelOnScreen(g_luaPos, g_luaSize, io.DisplaySize);
        ImGui::SetNextWindowSize(g_luaSize, ImGuiCond_Always);
        ImGui::SetNextWindowPos(g_luaPos, ImGuiCond_Always);
        ImGui::PushStyleVar(ImGuiStyleVar_WindowRounding, 8.0f);
        ImGui::PushStyleVar(ImGuiStyleVar_WindowBorderSize, 0.0f);
        ImGui::PushStyleVar(ImGuiStyleVar_ChildBorderSize, 0.0f);
        ImGui::PushStyleVar(ImGuiStyleVar_FrameBorderSize, 0.0f);
        ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(0.0f, 0.0f));
        ImGui::PushStyleColor(ImGuiCol_WindowBg, ImVec4(0, 0, 0, 0));
        ImGuiWindowFlags flags = ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_NoMove;
        if (ImGui::Begin("##uilua", nullptr, flags))
        {
            ImFont* auxFont = SelectedMenuFont();
            if (!auxFont) auxFont = ImGui::GetFont();
            ImGui::PushFont(auxFont);
            const float nativeFontPx = ImMax(1.0f,
                ImGui::GetFontSize() / ImMax(0.01f, ImGui::GetCurrentWindow()->FontWindowScale));
            ImGui::SetWindowFontScale(OverlayFontPx() / nativeFontPx);
            ImDrawList* dl = ImGui::GetWindowDrawList();
            ImVec2 pos = ImGui::GetWindowPos();
            ImVec2 size = ImGui::GetWindowSize();
            pos.x = floorf(pos.x);
            pos.y = floorf(pos.y);
            ImVec2 max = ImVec2(floorf(pos.x + size.x), floorf(pos.y + size.y));
            const ImU32 col_outline = IM_COL32(0, 0, 0, 255);
            DrawFloatingChrome(dl, pos, max, "Lua Editor");
            ImVec2 m = io.MousePos;
            bool titleHover = (m.x >= pos.x && m.x <= max.x && m.y >= pos.y && m.y <= pos.y + 22.0f);
            if (!g_luaDragging && ImGui::IsMouseClicked(0) && titleHover &&
                !IsModalActive() && !g_navBarHov && g_activeBindId == nullptr)
            {
                g_luaDragging = true;
                g_luaDragOff = ImVec2(m.x - g_luaPos.x, m.y - g_luaPos.y);
            }
            if (g_luaDragging)
            {
                if (ImGui::IsMouseDown(0) && !IsModalActive())
                {
                    g_luaPos.x = floorf(m.x - g_luaDragOff.x);
                    g_luaPos.y = floorf(m.y - g_luaDragOff.y);
                }
                else
                {
                    g_luaDragging = false;
                }
            }
            ImFont* f = SelectedMenuFont();
            if (!f) f = g_fontSmall ? g_fontSmall : ImGui::GetFont();
            ImVec2 gmin = ImVec2(pos.x + 14.0f, pos.y + 38.0f);
            ImVec2 gmax = ImVec2(max.x - 14.0f, max.y - 10.0f);
            const std::string& src = thenwefuckin::lua_editor::source();
            size_t nlines = 1;
            for (char c : src) if (c == '\n') ++nlines;
            char gtitle[64];
            snprintf(gtitle, sizeof(gtitle), "lua (%d lines)", (int)nlines);
            DrawGroupBox(dl, gmin, gmax, gtitle, f, OverlayFontPx(), GroupU32(), BorderU32(), col_outline);
            float cw = (gmax.x - 14.0f) - (gmin.x + 14.0f);
            float exec_h = 20.0f;
            float row_h = 18.0f;
            float gap = 6.0f;
            float out_h = 104.0f;
            float by_exec = gmax.y - 10.0f - exec_h;
            float by_row = by_exec - gap - row_h;
            float out_y1 = by_row - gap;
            float out_y0 = out_y1 - out_h;
            float ed_y0 = gmin.y + 18.0f;
            float ed_y1 = out_y0 - gap;
            ImGui::SetCursorScreenPos(ImVec2(floorf(gmin.x + 14.0f), floorf(ed_y0)));
            ImVec2 avail(floorf(cw), floorf(ed_y1 - ed_y0));
            bool can_edit = !IsModalActive() && g_activeBindId == nullptr;
            thenwefuckin::lua_editor::EditorColors ec;
            ec.bg = CtrlBgU32();
            ec.gutter_bg = GroupU32();
            ec.line_num = TextDimU32();
            ec.line_num_active = AccentU32();
            ec.cur_line = CtrlHovU32();
            ec.sel = AccentDimU32();
            ec.cursor = TextU32();
            ec.text = IM_COL32(212, 212, 212, 255);
            ec.keyword = IM_COL32(86, 156, 214, 255);
            ec.func = IM_COL32(220, 220, 170, 255);
            ec.str = IM_COL32(206, 145, 120, 255);
            ec.comment = IM_COL32(106, 153, 85, 255);
            ec.number = IM_COL32(181, 206, 168, 255);
            ec.outline = col_outline;
            ec.frame_border = BorderU32();
            thenwefuckin::lua_editor::render_editor_child(avail, f, 12.0f, can_edit, ec);

            ImVec2 omin = ImVec2(gmin.x + 14.0f, floorf(out_y0));
            ImVec2 omax = ImVec2(gmax.x - 14.0f, floorf(out_y1));
            DrawGroupBox(dl, omin, omax, "output", f, OverlayFontPx(), GroupU32(), BorderU32(), col_outline);
            ImVec2 out_pos = ImVec2(floorf(omin.x + 6.0f), floorf(omin.y + 16.0f));
            ImVec2 out_sz = ImVec2(floorf(omax.x - 6.0f - out_pos.x), floorf(omax.y - 4.0f - out_pos.y));
            ImGui::SetCursorScreenPos(out_pos);
            ImGui::BeginChild("##lua_out", out_sz, false, ImGuiWindowFlags_NoMove);
            {
                std::vector<thenwefuckin::lua::OutLine> lines = thenwefuckin::lua::output_snapshot();
                ImGui::PushTextWrapPos(ImGui::GetCursorPos().x + out_sz.x - 4.0f);
                for (auto& ln : lines)
                {
                    ImU32 col = TextDimU32();
                    if (ln.level == thenwefuckin::lua::OutLevel::Print) col = TextU32();
                    else if (ln.level == thenwefuckin::lua::OutLevel::Warn) col = IM_COL32(240, 200, 80, 255);
                    else if (ln.level == thenwefuckin::lua::OutLevel::Error) col = IM_COL32(235, 90, 90, 255);
                    else if (ln.level == thenwefuckin::lua::OutLevel::Ok) col = IM_COL32(90, 220, 120, 255);
                    ImGui::PushStyleColor(ImGuiCol_Text, ImGui::ColorConvertU32ToFloat4(col));
                    ImGui::TextUnformatted(ln.text.c_str());
                    ImGui::PopStyleColor();
                }
                ImGui::PopTextWrapPos();
                static size_t s_out_n = 0;
                if (lines.size() != s_out_n)
                {
                    s_out_n = lines.size();
                    ImGui::SetScrollHereY(1.0f);
                }
            }
            ImGui::EndChild();

            float bw = floorf((cw - 16.0f) / 5.0f);
            float bx = gmin.x + 14.0f;
            bool h1 = false, h2 = false, h3 = false, h4 = false, h5 = false, h6 = false;
            if (DrawButton(dl, ImVec2(bx, by_row), bw, row_h, "copy", f, 12.0f, &h1))
            {
                ImGui::SetClipboardText(thenwefuckin::lua_editor::source().c_str());
            }
            if (DrawButton(dl, ImVec2(bx + (bw + 4.0f), by_row), bw, row_h, "paste", f, 12.0f, &h2))
            {
                const char* clip = ImGui::GetClipboardText();
                if (clip && clip[0])
                {
                    thenwefuckin::lua_editor::focus_request() = true;
                    thenwefuckin::lua_editor::insert_text(clip);
                }
            }
            if (DrawButton(dl, ImVec2(bx + (bw + 4.0f) * 2.0f, by_row), bw, row_h, "clear", f, 12.0f, &h3))
            {
                thenwefuckin::lua_editor::clear_all();
                thenwefuckin::lua_editor::focus_request() = true;
            }
            if (DrawButton(dl, ImVec2(bx + (bw + 4.0f) * 3.0f, by_row), bw, row_h, "sample", f, 12.0f, &h4))
            {
                thenwefuckin::lua_editor::load_sample();
                thenwefuckin::lua_editor::focus_request() = true;
            }
            if (DrawButton(dl, ImVec2(bx + (bw + 4.0f) * 4.0f, by_row), bw, row_h, "out", f, 12.0f, &h6))
            {
                std::string txt;
                for (auto& ln : thenwefuckin::lua::output_snapshot())
                {
                    txt += ln.text;
                    txt += "\r\n";
                }
                if (!txt.empty())
                    ImGui::SetClipboardText(txt.c_str());
            }
            if (DrawButton(dl, ImVec2(bx, by_exec), cw, exec_h, "execute", f, OverlayFontPx(), &h5))
            {
                const std::string src_now = thenwefuckin::lua_editor::source();
                if (thenwefuckin::lua::ready() && thenwefuckin::lua::execute(src_now))
                {
                    char eb[128];
                    snprintf(eb, sizeof(eb), "lua executed: %d chars, %d lines",
                        (int)src_now.size(), (int)nlines);
                    LOG("lua", eb);
                }
                else
                {
                    thenwefuckin::lua::log(thenwefuckin::lua::OutLevel::Error, "vm not ready");
                    LOG("error", "lua execute failed: vm not ready");
                }
            }
            (void)h1; (void)h2; (void)h3; (void)h4; (void)h5; (void)h6;
            ResizeFloatingPanel("##corner_grip", g_luaSize, ImVec2(490.0f, 440.0f) * MenuScale());
            ImGui::PopFont();
        }
        ImGui::End();
        ImGui::PopStyleColor(1);
        ImGui::PopStyleVar(5);
    }
}
