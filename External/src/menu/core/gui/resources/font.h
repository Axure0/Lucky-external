#pragma once
#include <stddef.h>
#include "../../../imgui/imgui.h"
#include "../../../resources/font.h"
#include <array>

namespace MatchaMenuFonts {
    inline std::array<ImFont*, 5> choices{};
    inline const char* const labels[5] = { "ImGui Default", "Segoe UI", "Tahoma", "Verdana", "Consolas" };
    inline void LoadMenuFontChoices(ImGuiIO& io) {
        choices[0] = io.FontDefault ? io.FontDefault : io.Fonts->Fonts[0];
        const char* paths[] = {
            "C:/Windows/Fonts/segoeui.ttf", "C:/Windows/Fonts/tahoma.ttf",
            "C:/Windows/Fonts/verdana.ttf", "C:/Windows/Fonts/consola.ttf"
        };
        for (int i = 1; i < 5; ++i) {
            choices[i] = io.Fonts->AddFontFromFileTTF(paths[i - 1], 14.0f);
            if (!choices[i]) choices[i] = choices[0];
        }
    }
    inline ImFont* Get(int index) {
        if (index < 0 || index >= 5) index = 0;
        return choices[index] ? choices[index] : ImGui::GetFont();
    }
}

static inline void LoadFonts()
{
    ImGuiIO& io = ImGui::GetIO();
    io.Fonts->Clear();
    ImFont* font = io.Fonts->AddFontDefault();
    io.FontDefault = font;
    g_fontSmall = font;
    g_verdanaFont = font;
    g_tahomaFont = font;
    g_verdanaSmallFont = font;
    LoadMatchaEspFonts(io, font);
    MatchaMenuFonts::LoadMenuFontChoices(io);
    // Recreate the renderer's font texture after this initialization.
}
