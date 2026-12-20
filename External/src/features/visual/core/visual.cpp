#include "visual.h"
#include "../../../menu/core/overlay/overlay.h"
namespace thenwefuckin::visual::players::avatars
{
	ID3D11ShaderResourceView* avatar_for(long long userId)
	{
		if (userId <= 0) return nullptr;
		ID3D11Device* dev = Overlay::GetDeviceStatic();
		if (!dev) return nullptr;
		AvatarLoader::RequestAvatar((uint64_t)userId, dev);
		return AvatarLoader::GetAvatar((uint64_t)userId);
	}
	void clear()
	{
	}
}

#include <unordered_map>
#include <algorithm>
#include <cstdlib>
#include <vector>

namespace thenwefuckin::visual::players::friends
{
    namespace
    {
        std::unordered_map<std::uintptr_t, PlayerRole> g_addressRoles;
        std::unordered_map<std::uint64_t, PlayerRole> g_userRoles;

        void set_address_role(std::uintptr_t address, PlayerRole role)
        {
            if (!address) return;
            if (role == PlayerRole::Neutral) g_addressRoles.erase(address);
            else g_addressRoles[address] = role;
        }
    }

    void set_role(std::uintptr_t playerAddr, std::uintptr_t modelAddr,
        std::uint64_t userId, PlayerRole role)
    {
        set_address_role(playerAddr, role);
        set_address_role(modelAddr, role);
        if (userId)
        {
            if (role == PlayerRole::Neutral) g_userRoles.erase(userId);
            else g_userRoles[userId] = role;
        }
    }

    PlayerRole get_role(std::uintptr_t playerAddr, std::uint64_t userId)
    {
        if (userId)
        {
            const auto it = g_userRoles.find(userId);
            if (it != g_userRoles.end()) return it->second;
        }
        if (playerAddr)
        {
            const auto it = g_addressRoles.find(playerAddr);
            if (it != g_addressRoles.end()) return it->second;
        }
        return PlayerRole::Neutral;
    }

    void set_friend(std::uintptr_t playerAddr, std::uintptr_t modelAddr, bool friended)
    {
        set_role(playerAddr, modelAddr, 0, friended ? PlayerRole::Friend : PlayerRole::Neutral);
    }

    bool is_friend(std::uintptr_t addr)
    {
        return get_role(addr, 0) == PlayerRole::Friend;
    }

    void set_whitelist(std::uintptr_t playerAddr, std::uintptr_t modelAddr,
        std::uint64_t userId, bool whitelisted)
    {
        set_role(playerAddr, modelAddr, userId,
            whitelisted ? PlayerRole::Whitelist : PlayerRole::Neutral);
    }

    bool is_whitelisted(std::uintptr_t addr)
    {
        return get_role(addr, 0) == PlayerRole::Whitelist;
    }

    void clear_session()
    {
        g_addressRoles.clear();
    }

    void clear()
    {
        g_addressRoles.clear();
        g_userRoles.clear();
    }

    std::string serialize_user_roles()
    {
        std::vector<std::pair<std::uint64_t, PlayerRole>> ordered;
        ordered.reserve(g_userRoles.size());
        for (const auto& entry : g_userRoles)
            ordered.push_back(entry);
        std::sort(ordered.begin(), ordered.end(), [](const auto& a, const auto& b) {
            return a.first < b.first;
            });
        std::string out;
        for (const auto& entry : ordered)
        {
            if (!entry.first || entry.second == PlayerRole::Neutral) continue;
            out += std::to_string(entry.first);
            out += ':';
            out += std::to_string((unsigned)entry.second);
            out += ';';
        }
        return out;
    }

    void deserialize_user_roles(const std::string& data)
    {
        g_userRoles.clear();
        std::size_t start = 0;
        while (start < data.size())
        {
            const std::size_t end = data.find(';', start);
            const std::size_t stop = (end == std::string::npos) ? data.size() : end;
            const std::size_t sep = data.find(':', start);
            if (sep != std::string::npos && sep < stop)
            {
                const std::string uidText = data.substr(start, sep - start);
                const std::string roleText = data.substr(sep + 1, stop - sep - 1);
                char* uidEnd = nullptr;
                char* roleEnd = nullptr;
                const unsigned long long uid = std::strtoull(uidText.c_str(), &uidEnd, 10);
                const long roleValue = std::strtol(roleText.c_str(), &roleEnd, 10);
                if (uidEnd && *uidEnd == '\0' && roleEnd && *roleEnd == '\0' &&
                    uid != 0 && roleValue >= (long)PlayerRole::Friend &&
                    roleValue <= (long)PlayerRole::Whitelist)
                    g_userRoles[(std::uint64_t)uid] = (PlayerRole)roleValue;
            }
            if (end == std::string::npos) break;
            start = end + 1;
        }
    }
}

#define NOMINMAX
#include "../preview/EspPreviewPng.h"
#include "../../../utility/cache/cache.h"
#include "../../../utility/stb/stb_image.h"
#include "../../../menu/core/gui/menu.h"
#include "../../../menu/core/overlay/overlay.h"
#include "../../../menu/overlay/settings.h"
#include "../../../menu/resources/font.h"
#include "../../../utility/cache/cache.h"
#include <windows.h>
#include <d3d11.h>
#include <d3dcompiler.h>
#include <DirectXMath.h>
#include <algorithm>
#include <atomic>
#include <cmath>
#include <cstdlib>
#include <cctype>
#include <map>
#include <mutex>
#include <sstream>
#include <string>
#include <thread>
#include <unordered_map>
#include <vector>
namespace thenwefuckin::visual::preview
{
    namespace
    {
        constexpr int64_t kPreviewUid = 7846506923LL;
        // A single D3D11 texture for the transparent anime figure, uploaded on
        // first use. The SRV is refreshed if the D3D device is recreated.
        static ID3D11ShaderResourceView* g_characterTexture = nullptr;
        static ID3D11Device* g_characterDevice = nullptr;
        static bool g_characterUploadAttempted = false;
        static ID3D11ShaderResourceView* CharacterTexture()
        {
            ID3D11Device* dev = Overlay::GetDeviceStatic();
            if (!dev) return nullptr;
            if (dev != g_characterDevice) {
                if (g_characterTexture) { g_characterTexture->Release(); g_characterTexture = nullptr; }
                g_characterDevice = dev;
                g_characterUploadAttempted = false;
            }
            if (g_characterTexture || g_characterUploadAttempted) return g_characterTexture;
            g_characterUploadAttempted = true;
            int w = 0, h = 0, channels = 0;
            unsigned char* pixels = stbi_load_from_memory(
                assets::kPreviewCharacterPng,
                static_cast<int>(sizeof(assets::kPreviewCharacterPng)),
                &w, &h, &channels, 4);
            if (!pixels || w <= 0 || h <= 0) {
                if (pixels) stbi_image_free(pixels);
                return nullptr;
            }
            D3D11_TEXTURE2D_DESC desc{};
            desc.Width = static_cast<UINT>(w);
            desc.Height = static_cast<UINT>(h);
            desc.MipLevels = 1;
            desc.ArraySize = 1;
            desc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
            desc.SampleDesc.Count = 1;
            desc.Usage = D3D11_USAGE_IMMUTABLE;
            desc.BindFlags = D3D11_BIND_SHADER_RESOURCE;
            D3D11_SUBRESOURCE_DATA init{};
            init.pSysMem = pixels;
            init.SysMemPitch = static_cast<UINT>(w * 4);
            ID3D11Texture2D* tex = nullptr;
            if (SUCCEEDED(dev->CreateTexture2D(&desc, &init, &tex)) && tex) {
                dev->CreateShaderResourceView(tex, nullptr, &g_characterTexture);
                tex->Release();
            }
            stbi_image_free(pixels);
            return g_characterTexture;
        }

        static inline void DrawPreviewText(ImDrawList* dl, ImFont* font, float fontSize, float x, float y, ImU32 col, bool outline, ImU32 outlineCol, const char* text, int element = -1, bool forceBackground = false, float trailingBackground = 0.0f)
        {
            if (!dl || !text || !text[0]) return;
            if (!font) font = g_verdanaFont ? g_verdanaFont : ImGui::GetFont();
            float ix = std::floor(x);
            float iy = std::floor(y);
            const auto& style = thenwefuckin::visual::esp_style;
            if (element >= 0 && element < 5 && (style.text_el[element].background || forceBackground)) {
                const auto& st = style.text_el[element];
                const ImVec2 dim = font->CalcTextSizeA(fontSize, FLT_MAX, 0.f, text);
                const ImVec2 a(ix - 3.f, iy - 3.f), b(ix + dim.x + 3.f + trailingBackground, iy + dim.y + 3.f);
                if (st.background_glow) {
                    for (int i = 4;i >= 1;--i) {
                        const float ex = std::clamp(st.background_glow_size, 1.f, 14.f) * i * .65f;
                        const ImVec4 gc(st.background_glow_color[0], st.background_glow_color[1], st.background_glow_color[2], st.background_glow_color[3] * (5 - i) * .06f);
                        dl->AddRectFilled(ImVec2(a.x - ex, a.y - ex), ImVec2(b.x + ex, b.y + ex), ImGui::ColorConvertFloat4ToU32(gc), 4.f + ex);
                    }
                }
                dl->AddRectFilled(a, b, ImGui::ColorConvertFloat4ToU32(ImVec4(st.background_color[0], st.background_color[1], st.background_color[2], st.background_color[3])), 4.f);
            }
            if (outline) {
                dl->AddText(font, fontSize, ImVec2(ix + 1.0f, iy + 1.0f), outlineCol, text);
            }
            dl->AddText(font, fontSize, ImVec2(ix, iy), col, text);
        }
        static void render_esp_visuals(
            ImDrawList* dl,
            const thenwefuckin::data::rect& rc,
            const ImVec2& headPt,
            const std::vector<std::pair<ImVec2, ImVec2>>& bones,
            bool hasHead,
            bool hasBones)
        {
            if (!dl) return;
            float animHp = 100.0f;
            if (Menu::g_previewAnimateHp)
            {
                float cycle = fmodf((float)ImGui::GetTime() * 0.35f, 1.0f);
                float norm = 1.0f;
                if (cycle < 0.20f)
                {
                    norm = 1.0f;
                }
                else if (cycle < 0.55f)
                {
                    float p = (cycle - 0.20f) / 0.35f;
                    float ease = 0.5f - 0.5f * cosf(p * 3.14159265f);
                    norm = 1.0f - ease * 0.95f;
                }
                else if (cycle < 0.65f)
                {
                    norm = 0.05f;
                }
                else
                {
                    float p = (cycle - 0.65f) / 0.35f;
                    float ease = 0.5f - 0.5f * cosf(p * 3.14159265f);
                    norm = 0.05f + ease * 0.95f;
                }
                animHp = std::clamp(norm * 100.0f, 1.0f, 100.0f);
            }
            if (thenwefuckin::settings::skeleton_enabled && hasBones)
            {
                ImU32 skelCol = ImGui::ColorConvertFloat4ToU32(ImVec4(thenwefuckin::settings::skeleton_color[0], thenwefuckin::settings::skeleton_color[1], thenwefuckin::settings::skeleton_color[2], thenwefuckin::settings::skeleton_color[3]));
                ImU32 skelOutlineCol = ImGui::ColorConvertFloat4ToU32(ImVec4(thenwefuckin::settings::skeleton_outline_color[0], thenwefuckin::settings::skeleton_outline_color[1], thenwefuckin::settings::skeleton_outline_color[2], thenwefuckin::settings::skeleton_outline_color[3]));
                const float baseThick = 1.5f;
                const float outlineThick = baseThick + 1.0f;
                for (const auto& b : bones)
                {
                    if (thenwefuckin::settings::skeleton_outline)
                        dl->AddLine(b.first, b.second, skelOutlineCol, outlineThick);
                    dl->AddLine(b.first, b.second, skelCol, baseThick);
                }
            }
            if (thenwefuckin::settings::headdot_enabled && hasHead)
            {
                const float r = (std::max)(thenwefuckin::settings::headdot_thickness, 2.0f);
                ImU32 hcol = ImGui::ColorConvertFloat4ToU32(ImVec4(thenwefuckin::settings::headdot_color[0], thenwefuckin::settings::headdot_color[1], thenwefuckin::settings::headdot_color[2], thenwefuckin::settings::headdot_color[3]));
                ImU32 hoc = ImGui::ColorConvertFloat4ToU32(ImVec4(thenwefuckin::settings::headdot_outline_color[0], thenwefuckin::settings::headdot_outline_color[1], thenwefuckin::settings::headdot_outline_color[2], thenwefuckin::settings::headdot_outline_color[3]));
                const auto& es = thenwefuckin::visual::esp_style;
                if (es.headdot_style == 1) {
                    const float x = std::floor(headPt.x), y = std::floor(headPt.y);
                    const float arm = (float)(std::max)(2, (int)std::round(r));
                    auto cross = [&](ImU32 color, float thickness) {
                        const float width = (float)(std::max)(1, (int)std::round(thickness));
                        const float offset = std::floor((width - 1.f) * .5f);
                        dl->AddRectFilled(ImVec2(x - arm, y - offset), ImVec2(x + arm + 1, y - offset + width), color);
                        dl->AddRectFilled(ImVec2(x - offset, y - arm), ImVec2(x - offset + width, y + arm + 1), color);
                        };
                    if (es.headdot_glow) {
                        ImVec4 rgba = ImGui::ColorConvertU32ToFloat4(hcol);
                        for (int k = 4;k >= 1;--k) {
                            ImVec4 glow = rgba; glow.w *= (5 - k) * .045f;
                            cross(ImGui::ColorConvertFloat4ToU32(glow), 1.f + es.headdot_glow_size * k * .55f);
                        }
                    }
                    if (thenwefuckin::settings::headdot_outline) cross(hoc, 3.f);
                    cross(hcol, 1.f);
                }
                else {
                    if (thenwefuckin::settings::headdot_fill) {
                        if (thenwefuckin::settings::headdot_outline)
                            dl->AddCircleFilled(headPt, r + 1.f, hoc);
                        dl->AddCircleFilled(headPt, r, hcol);
                    }
                    else {
                        if (thenwefuckin::settings::headdot_outline) dl->AddCircle(headPt, r, hoc, 0, 1.5f);
                        dl->AddCircle(headPt, r, hcol, 0, 1.0f);
                    }
                }
            }
            if (thenwefuckin::settings::box_enabled)
            {
                if (thenwefuckin::settings::box_filled && thenwefuckin::settings::box_style < 2)
                {
                    if (thenwefuckin::settings::box_fill_gradient)
                    {
                        ImU32 c1 = ImGui::ColorConvertFloat4ToU32(ImVec4(thenwefuckin::settings::box_fill_color[0], thenwefuckin::settings::box_fill_color[1], thenwefuckin::settings::box_fill_color[2], thenwefuckin::settings::box_fill_color[3]));
                        ImU32 c2 = ImGui::ColorConvertFloat4ToU32(ImVec4(thenwefuckin::settings::box_fill_color2[0], thenwefuckin::settings::box_fill_color2[1], thenwefuckin::settings::box_fill_color2[2], thenwefuckin::settings::box_fill_color2[3]));
                        thenwefuckin::visual::box::draw_fill_gradient(dl, rc.x0, rc.y0, rc.x1, rc.y1, c1, c2);
                    }
                    else
                    {
                        ImU32 c1 = ImGui::ColorConvertFloat4ToU32(ImVec4(thenwefuckin::settings::box_fill_color[0], thenwefuckin::settings::box_fill_color[1], thenwefuckin::settings::box_fill_color[2], thenwefuckin::settings::box_fill_color[3]));
                        thenwefuckin::visual::box::draw_fill(dl, rc.x0, rc.y0, rc.x1, rc.y1, c1);
                    }
                }
                ImU32 boxCol = ImGui::ColorConvertFloat4ToU32(ImVec4(thenwefuckin::settings::box_color[0], thenwefuckin::settings::box_color[1], thenwefuckin::settings::box_color[2], thenwefuckin::settings::box_color[3]));
                ImU32 boxOutlineCol = ImGui::ColorConvertFloat4ToU32(ImVec4(thenwefuckin::settings::box_outline_color[0], thenwefuckin::settings::box_outline_color[1], thenwefuckin::settings::box_outline_color[2], thenwefuckin::settings::box_outline_color[3]));
                const int boxStyle = thenwefuckin::settings::box_style;
                if (boxStyle >= 2) {
                    // A preview-only wireframe perspective proxy: the live ESP
                    // uses actual 3D world-space part corners.
                    const float depth = std::clamp((rc.x1 - rc.x0) * .13f, 3.f, 14.f);
                    const ImVec2 p[8] = {
                        {rc.x0 + depth,rc.y0 + depth},{rc.x1,rc.y0 + depth},
                        {rc.x0 + depth,rc.y1},{rc.x1,rc.y1},
                        {rc.x0,rc.y0},{rc.x1 - depth,rc.y0},
                        {rc.x0,rc.y1 - depth},{rc.x1 - depth,rc.y1 - depth}
                    };
                    const int edges[12][2] = {
                        {0,1},{1,3},{3,2},{2,0},
                        {4,5},{5,7},{7,6},{6,4},
                        {0,4},{1,5},{2,6},{3,7}
                    };
                    const float thick = thenwefuckin::visual::esp_style.box_line_thickness;
                    const float fraction = std::clamp(thenwefuckin::visual::esp_style.box_corner_length, .08f, .45f);
                    for (auto& e : edges) {
                        const ImVec2 a = p[e[0]], b = p[e[1]];
                        auto drawLine = [&](ImVec2 x, ImVec2 y) {
                            if (thenwefuckin::settings::box_outline)
                                dl->AddLine(x, y, boxOutlineCol, thick + 2.f);
                            dl->AddLine(x, y, boxCol, thick);
                            };
                        if (boxStyle == 2) drawLine(a, b);
                        else {
                            drawLine(a, ImVec2(a.x + (b.x - a.x) * fraction, a.y + (b.y - a.y) * fraction));
                            drawLine(ImVec2(b.x + (a.x - b.x) * fraction, b.y + (a.y - b.y) * fraction), b);
                        }
                    }
                }
                else if (boxStyle == 1)
                    thenwefuckin::visual::box::draw_corner(dl, rc.x0, rc.y0, rc.x1, rc.y1, boxCol, thenwefuckin::settings::box_outline, boxOutlineCol);
                else
                    thenwefuckin::visual::box::draw(dl, rc.x0, rc.y0, rc.x1, rc.y1, boxCol, thenwefuckin::settings::box_outline, boxOutlineCol);
            }
            if (thenwefuckin::settings::health_enabled)
            {
                ImU32 hoc = ImGui::ColorConvertFloat4ToU32(ImVec4(thenwefuckin::settings::health_outline_color[0], thenwefuckin::settings::health_outline_color[1], thenwefuckin::settings::health_outline_color[2], thenwefuckin::settings::health_outline_color[3]));
                ImU32 hcol = ImGui::ColorConvertFloat4ToU32(ImVec4(thenwefuckin::settings::health_color[0], thenwefuckin::settings::health_color[1], thenwefuckin::settings::health_color[2], thenwefuckin::settings::health_color[3]));
                const ImU32 low = ImGui::ColorConvertFloat4ToU32(ImVec4(thenwefuckin::settings::health_low_color[0], thenwefuckin::settings::health_low_color[1], thenwefuckin::settings::health_low_color[2], thenwefuckin::settings::health_low_color[3]));
                const ImU32 high = ImGui::ColorConvertFloat4ToU32(ImVec4(thenwefuckin::settings::health_high_color[0], thenwefuckin::settings::health_high_color[1], thenwefuckin::settings::health_high_color[2], thenwefuckin::settings::health_high_color[3]));
                thenwefuckin::visual::health::draw(dl, rc, animHp, 100.0f, thenwefuckin::settings::health_outline, hoc, thenwefuckin::settings::health_gradient,
                    thenwefuckin::settings::health_text && !(thenwefuckin::visual::esp_style.health_next_to_name && thenwefuckin::settings::name_enabled),
                    hcol, thenwefuckin::settings::box_enabled && thenwefuckin::settings::box_outline, 1.0f,
                    thenwefuckin::settings::health_bar_mode, low, high);
            }
            if (thenwefuckin::settings::name_enabled)
            {
                ImU32 nameCol = ImGui::ColorConvertFloat4ToU32(ImVec4(thenwefuckin::settings::name_color[0], thenwefuckin::settings::name_color[1], thenwefuckin::settings::name_color[2], thenwefuckin::settings::name_color[3]));
                ImU32 nameOutlineCol = ImGui::ColorConvertFloat4ToU32(ImVec4(thenwefuckin::settings::name_outline_color[0], thenwefuckin::settings::name_outline_color[1], thenwefuckin::settings::name_outline_color[2], thenwefuckin::settings::name_outline_color[3]));
                ImFont* font = ResolveEspFont(thenwefuckin::visual::esp_style.text_el[0].font,
                    g_espNameFont ? g_espNameFont : (g_verdanaFont ? g_verdanaFont : ImGui::GetFont()));
                float fontSize = thenwefuckin::visual::esp_style.name_font_size;
                const std::string nameStr = "Pepper";
                const auto& es = thenwefuckin::visual::esp_style;
                const bool badge = es.health_next_to_name && thenwefuckin::settings::health_enabled;
                char hpLabel[32]{};
                if (badge) {
                    const int s = thenwefuckin::settings::health_suffix_mode;
                    snprintf(hpLabel, sizeof(hpLabel), s == 0 ? "%dHP" : s == 1 ? "%d%%" : "%d", (int)std::round(animHp));
                }
                const ImVec2 nameSize = font->CalcTextSizeA(fontSize, FLT_MAX, 0.f, nameStr.c_str());
                const ImVec2 hpSize = badge ? font->CalcTextSizeA(fontSize, FLT_MAX, 0.f, hpLabel) : ImVec2(0, 0);
                const float gap = badge ? 7.f : 0.f;
                const float heartSize = (badge && es.health_name_show_heart) ? fontSize * .82f : 0.f;
                const float heartExtra = heartSize > 0.f ? heartSize + 7.f : 0.f;
                const float extra = gap + hpSize.x + heartExtra;
                float tx = rc.x0 + (rc.x1 - rc.x0) * .5f - (nameSize.x + extra) * .5f;
                float ty = rc.y0 - nameSize.y - 6.0f;
                DrawPreviewText(dl, font, fontSize, tx, ty, nameCol, thenwefuckin::settings::name_outline,
                    nameOutlineCol, nameStr.c_str(), 0, badge, extra);
                if (badge) {
                    const float hx = tx + nameSize.x + gap;
                    ImU32 hpCol = nameCol;
                    if (es.health_name_dynamic_color) {
                        const float f = std::clamp(animHp * .01f, 0.f, 1.f);
                        const auto* low = thenwefuckin::settings::health_low_color;
                        const auto* high = thenwefuckin::settings::health_high_color;
                        hpCol = ImGui::ColorConvertFloat4ToU32(ImVec4(
                            low[0] + (high[0] - low[0]) * f, low[1] + (high[1] - low[1]) * f,
                            low[2] + (high[2] - low[2]) * f, 1.f));
                    }
                    DrawPreviewText(dl, font, fontSize, hx, ty, hpCol, thenwefuckin::settings::name_outline,
                        nameOutlineCol, hpLabel);
                    if (heartSize > 0.f) {
                        const float x = hx + hpSize.x + 4.f + heartSize * .5f, y = ty + nameSize.y * .52f, r = heartSize * .5f;
                        dl->PathClear();dl->PathLineTo(ImVec2(x, y + r * .84f));
                        dl->PathBezierCubicCurveTo(ImVec2(x - r * .3f, y + r * .55f), ImVec2(x - r * 1.25f, y - r * .18f), ImVec2(x - r * .75f, y - r * .67f), 12);
                        dl->PathBezierCubicCurveTo(ImVec2(x - r * .35f, y - r * 1.1f), ImVec2(x - r * .03f, y - r * .6f), ImVec2(x, y - r * .45f), 10);
                        dl->PathBezierCubicCurveTo(ImVec2(x + r * .03f, y - r * .6f), ImVec2(x + r * .35f, y - r * 1.1f), ImVec2(x + r * .75f, y - r * .67f), 10);
                        dl->PathBezierCubicCurveTo(ImVec2(x + r * 1.25f, y - r * .18f), ImVec2(x + r * .3f, y + r * .55f), ImVec2(x, y + r * .84f), 12);
                        const float* cc = es.health_heart_color;
                        dl->PathFillConvex(ImGui::ColorConvertFloat4ToU32(ImVec4(cc[0], cc[1], cc[2], cc[3])));
                    }
                }
            }
            float distY = rc.y1 + 2.0f;
            if (thenwefuckin::settings::distance_enabled)
            {
                const char* distBuf = "15m";
                ImFont* font = ResolveEspFont(thenwefuckin::visual::esp_style.text_el[1].font,
                    g_espTextFont ? g_espTextFont : (g_verdanaFont ? g_verdanaFont : ImGui::GetFont()));
                float fontSize = thenwefuckin::visual::esp_style.distance_font_size;
                ImVec2 distTs = font->CalcTextSizeA(fontSize, FLT_MAX, 0.0f, distBuf);
                float tx = rc.x0 + (rc.x1 - rc.x0) * 0.5f - distTs.x * 0.5f;
                float ty = distY;
                ImU32 dcol = ImGui::ColorConvertFloat4ToU32(ImVec4(thenwefuckin::settings::distance_color[0], thenwefuckin::settings::distance_color[1], thenwefuckin::settings::distance_color[2], thenwefuckin::settings::distance_color[3]));
                ImU32 doc = ImGui::ColorConvertFloat4ToU32(ImVec4(thenwefuckin::settings::distance_outline_color[0], thenwefuckin::settings::distance_outline_color[1], thenwefuckin::settings::distance_outline_color[2], thenwefuckin::settings::distance_outline_color[3]));
                DrawPreviewText(dl, font, fontSize, tx, ty, dcol, thenwefuckin::settings::distance_outline, doc, distBuf, 1);
                distY += distTs.y + 2.0f;
            }
            if (thenwefuckin::settings::tool_enabled)
            {
                std::string toolStr = "Tool";
                if (g_ctx.ready && g_ctx.local_player.addr)
                {
                    node ch = g_ctx.get_character(g_ctx.local_player);
                    if (ch.addr)
                    {
                        node eq = ch.find_child_of_class("Tool");
                        if (eq && !eq.name().empty()) toolStr = eq.name();
                    }
                }
                ImFont* font = ResolveEspFont(thenwefuckin::visual::esp_style.text_el[2].font,
                    g_espTextFont ? g_espTextFont : (g_verdanaFont ? g_verdanaFont : ImGui::GetFont()));
                float fontSize = thenwefuckin::visual::esp_style.tool_font_size;
                ImVec2 ts = font->CalcTextSizeA(fontSize, FLT_MAX, 0.0f, toolStr.c_str());
                float tx = rc.x0 + (rc.x1 - rc.x0) * 0.5f - ts.x * 0.5f;
                float ty = distY;
                ImU32 tcol = ImGui::ColorConvertFloat4ToU32(ImVec4(thenwefuckin::settings::tool_color[0], thenwefuckin::settings::tool_color[1], thenwefuckin::settings::tool_color[2], thenwefuckin::settings::tool_color[3]));
                ImU32 tocol = ImGui::ColorConvertFloat4ToU32(ImVec4(thenwefuckin::settings::tool_outline_color[0], thenwefuckin::settings::tool_outline_color[1], thenwefuckin::settings::tool_outline_color[2], thenwefuckin::settings::tool_outline_color[3]));
                DrawPreviewText(dl, font, fontSize, tx, ty, tcol, thenwefuckin::settings::tool_outline, tocol, toolStr.c_str(), 2);
                distY += ts.y + 2.0f;
            }
            if (thenwefuckin::settings::flags_enabled && (thenwefuckin::settings::flags_team || thenwefuckin::settings::flags_state || thenwefuckin::settings::flags_health))
            {
                ImFont* font = ResolveEspFont(thenwefuckin::visual::esp_style.text_el[3].font,
                    g_espTextFont ? g_espTextFont : (g_verdanaFont ? g_verdanaFont : ImGui::GetFont()));
                float fontSize = thenwefuckin::visual::esp_style.team_font_size;
                float fx = rc.x1 + 4.0f;
                float fy = rc.y0;
                if (thenwefuckin::settings::flags_team)
                {
                    std::string teamStr = "Team";
                    if (g_ctx.ready && g_ctx.local_player.addr)
                    {
                        uintptr_t teamAddr = g_proc->read<uintptr_t>(g_ctx.local_player.addr + Offsets::Player::Team);
                        if (teamAddr)
                        {
                            std::string tm = node{ teamAddr }.name();
                            if (!tm.empty()) teamStr = tm;
                        }
                    }
                    ImU32 fcol = thenwefuckin::settings::flags_global
                        ? ImGui::ColorConvertFloat4ToU32(ImVec4(thenwefuckin::settings::flags_color[0], thenwefuckin::settings::flags_color[1], thenwefuckin::settings::flags_color[2], thenwefuckin::settings::flags_color[3]))
                        : ImGui::ColorConvertFloat4ToU32(ImVec4(thenwefuckin::settings::flags_team_color[0], thenwefuckin::settings::flags_team_color[1], thenwefuckin::settings::flags_team_color[2], thenwefuckin::settings::flags_team_color[3]));
                    ImU32 focol = thenwefuckin::settings::flags_global
                        ? ImGui::ColorConvertFloat4ToU32(ImVec4(thenwefuckin::settings::flags_outline_color[0], thenwefuckin::settings::flags_outline_color[1], thenwefuckin::settings::flags_outline_color[2], thenwefuckin::settings::flags_outline_color[3]))
                        : ImGui::ColorConvertFloat4ToU32(ImVec4(thenwefuckin::settings::flags_team_outline_color[0], thenwefuckin::settings::flags_team_outline_color[1], thenwefuckin::settings::flags_team_outline_color[2], thenwefuckin::settings::flags_team_outline_color[3]));
                    bool use_outline = thenwefuckin::settings::flags_global ? thenwefuckin::settings::flags_outline : thenwefuckin::settings::flags_team_outline;
                    DrawPreviewText(dl, font, fontSize, fx, fy, fcol, use_outline, focol, teamStr.c_str(), 3);
                    fy += fontSize + 2.0f;
                }
                if (thenwefuckin::settings::flags_state)
                {
                    const char* stateStr = "Standing";
                    ImU32 fcol = thenwefuckin::settings::flags_global
                        ? ImGui::ColorConvertFloat4ToU32(ImVec4(thenwefuckin::settings::flags_color[0], thenwefuckin::settings::flags_color[1], thenwefuckin::settings::flags_color[2], thenwefuckin::settings::flags_color[3]))
                        : ImGui::ColorConvertFloat4ToU32(ImVec4(thenwefuckin::settings::flags_state_color[0], thenwefuckin::settings::flags_state_color[1], thenwefuckin::settings::flags_state_color[2], thenwefuckin::settings::flags_state_color[3]));
                    ImU32 focol = thenwefuckin::settings::flags_global
                        ? ImGui::ColorConvertFloat4ToU32(ImVec4(thenwefuckin::settings::flags_outline_color[0], thenwefuckin::settings::flags_outline_color[1], thenwefuckin::settings::flags_outline_color[2], thenwefuckin::settings::flags_outline_color[3]))
                        : ImGui::ColorConvertFloat4ToU32(ImVec4(thenwefuckin::settings::flags_state_outline_color[0], thenwefuckin::settings::flags_state_outline_color[1], thenwefuckin::settings::flags_state_outline_color[2], thenwefuckin::settings::flags_state_outline_color[3]));
                    bool use_outline = thenwefuckin::settings::flags_global ? thenwefuckin::settings::flags_outline : thenwefuckin::settings::flags_state_outline;
                    DrawPreviewText(dl, font, fontSize, fx, fy, fcol, use_outline, focol, stateStr, 3);
                    fy += fontSize + 2.0f;
                }
                if (thenwefuckin::settings::flags_health)
                {
                    char hpStr[16];
                    snprintf(hpStr, sizeof(hpStr), "%.0f%%", (double)animHp);
                    ImU32 fcol = thenwefuckin::settings::flags_global
                        ? ImGui::ColorConvertFloat4ToU32(ImVec4(thenwefuckin::settings::flags_color[0], thenwefuckin::settings::flags_color[1], thenwefuckin::settings::flags_color[2], thenwefuckin::settings::flags_color[3]))
                        : ImGui::ColorConvertFloat4ToU32(ImVec4(thenwefuckin::settings::flags_health_color[0], thenwefuckin::settings::flags_health_color[1], thenwefuckin::settings::flags_health_color[2], thenwefuckin::settings::flags_health_color[3]));
                    ImU32 focol = thenwefuckin::settings::flags_global
                        ? ImGui::ColorConvertFloat4ToU32(ImVec4(thenwefuckin::settings::flags_outline_color[0], thenwefuckin::settings::flags_outline_color[1], thenwefuckin::settings::flags_outline_color[2], thenwefuckin::settings::flags_outline_color[3]))
                        : ImGui::ColorConvertFloat4ToU32(ImVec4(thenwefuckin::settings::flags_health_outline_color[0], thenwefuckin::settings::flags_health_outline_color[1], thenwefuckin::settings::flags_health_outline_color[2], thenwefuckin::settings::flags_health_outline_color[3]));
                    bool use_outline = thenwefuckin::settings::flags_global ? thenwefuckin::settings::flags_outline : thenwefuckin::settings::flags_health_outline;
                    DrawPreviewText(dl, font, fontSize, fx, fy, fcol, use_outline, focol, hpStr, 3);
                    fy += fontSize + 2.0f;
                }
            }
        }
    }
    static void render_2d_fallback_with_esp(ImDrawList* dl, ImVec2 min, ImVec2 max, ID3D11ShaderResourceView* srv, int srvW, int srvH, const char* note)
    {

        float vw = floorf(max.x - min.x);
        float vh = floorf(max.y - min.y);
        if (vw < 40.0f || vh < 40.0f)
        {
            if (srv)
                dl->AddImage((ImTextureID)srv, ImVec2(min.x + 2.0f, min.y + 2.0f), ImVec2(max.x - 2.0f, max.y - 2.0f));
            return;
        }
        ImVec2 vpMin{ floorf(min.x + 2.0f), floorf(min.y + 2.0f) };
        ImVec2 vpMax{ floorf(max.x - 2.0f), floorf(max.y - 2.0f) };
        float vpw = vpMax.x - vpMin.x;
        float vph = vpMax.y - vpMin.y;
        float midX = vpMin.x + vpw * 0.5f;
        float midY = vpMin.y + vph * 0.5f;
        float dummyH = std::clamp(vph * 0.62f, 90.0f, 220.0f);
        float dummyW = dummyH * 0.48f;
        thenwefuckin::data::rect rc;
        const bool characterPreview = srv && (srv == g_characterTexture);
        ImVec2 characterMin{}, characterSize{};

        if (srv)
        {
            float aspect = (srvW > 0 && srvH > 0) ? ((float)srvH / (float)srvW) : 1.0f;
            float imgW = (std::min)(vpw - 8.0f, 220.0f);
            if (imgW < 40.0f) imgW = 40.0f;
            float imgH = imgW * aspect;
            float maxH = vph - 28.0f;
            if (maxH > 40.0f && imgH > maxH) { imgW *= maxH / imgH; imgH = maxH; }
            ImVec2 imgMin{ std::floor(midX - imgW * 0.5f), std::floor(vpMin.y + 4.0f) };
            ImVec2 imgMax{ imgMin.x + imgW, imgMin.y + imgH };
            // Preserve space above the head and below the feet for ESP labels.
            if (characterPreview) {
                const float insetTop = 26.0f;
                const float insetBottom = 18.0f;
                const float allowedH = (std::max)(40.0f, vph - insetTop - insetBottom);
                const float allowedW = (std::max)(40.0f, vpw - 6.0f);
                imgW = (std::min)(allowedW, allowedH / aspect);
                imgH = imgW * aspect;
                imgMin = ImVec2(std::floor(midX - imgW * 0.5f), std::floor(vpMin.y + insetTop));
                imgMax = ImVec2(imgMin.x + imgW, imgMin.y + imgH);
                characterMin = imgMin;
                characterSize = ImVec2(imgW, imgH);
            }
            dl->AddImage((ImTextureID)srv, imgMin, imgMax);
            dummyW = imgW;
            dummyH = imgH;
            rc.x0 = imgMin.x;
            rc.x1 = imgMax.x;
            rc.y0 = imgMin.y;
            rc.y1 = imgMax.y;
        }
        else
        {
            rc.x0 = std::floor(midX - dummyW * 0.5f);
            rc.x1 = std::floor(midX + dummyW * 0.5f);
            rc.y0 = std::floor(midY - dummyH * 0.5f);
            rc.y1 = std::floor(midY + dummyH * 0.5f);
            dl->AddRectFilled(ImVec2(rc.x0, rc.y0), ImVec2(rc.x1, rc.y1), IM_COL32(22, 22, 26, 120));
            dl->AddRect(ImVec2(rc.x0, rc.y0), ImVec2(rc.x1, rc.y1), IM_COL32(50, 50, 60, 160));
        }
        ImVec2 hs{ midX, rc.y0 + dummyH * 0.14f };
        ImVec2 n{ midX, rc.y0 + dummyH * 0.26f };
        ImVec2 t{ midX, rc.y0 + dummyH * 0.42f };
        ImVec2 p{ midX, rc.y0 + dummyH * 0.56f };
        ImVec2 ls{ midX - dummyW * 0.38f, rc.y0 + dummyH * 0.28f };
        ImVec2 rs{ midX + dummyW * 0.38f, rc.y0 + dummyH * 0.28f };
        ImVec2 le{ midX - dummyW * 0.46f, rc.y0 + dummyH * 0.44f };
        ImVec2 re{ midX + dummyW * 0.46f, rc.y0 + dummyH * 0.44f };
        ImVec2 lh{ midX - dummyW * 0.46f, rc.y0 + dummyH * 0.58f };
        ImVec2 rh{ midX + dummyW * 0.46f, rc.y0 + dummyH * 0.58f };
        ImVec2 l_hip{ midX - dummyW * 0.20f, rc.y0 + dummyH * 0.58f };
        ImVec2 r_hip{ midX + dummyW * 0.20f, rc.y0 + dummyH * 0.58f };
        ImVec2 lk{ midX - dummyW * 0.20f, rc.y0 + dummyH * 0.78f };
        ImVec2 rk{ midX + dummyW * 0.20f, rc.y0 + dummyH * 0.78f };
        ImVec2 lf{ midX - dummyW * 0.20f, rc.y1 - 2.0f };
        ImVec2 rf{ midX + dummyW * 0.20f, rc.y1 - 2.0f };
        static thread_local std::vector<std::pair<ImVec2, ImVec2>> dummyBones;
        if (dummyBones.empty())
        {
            dummyBones.reserve(15);
            dummyBones.assign({
                { hs, n }, { n, t }, { t, p },
                { n, ls }, { ls, le }, { le, lh },
                { n, rs }, { rs, re }, { re, rh },
                { p, l_hip }, { l_hip, lk }, { lk, lf },
                { p, r_hip }, { r_hip, rk }, { rk, rf }
                });
        }
        else
        {
            dummyBones[0] = { hs, n }; dummyBones[1] = { n, t }; dummyBones[2] = { t, p };
            dummyBones[3] = { n, ls }; dummyBones[4] = { ls, le }; dummyBones[5] = { le, lh };
            dummyBones[6] = { n, rs }; dummyBones[7] = { rs, re }; dummyBones[8] = { re, rh };
            dummyBones[9] = { p, l_hip }; dummyBones[10] = { l_hip, lk }; dummyBones[11] = { lk, lf };
            dummyBones[12] = { p, r_hip }; dummyBones[13] = { r_hip, rk }; dummyBones[14] = { rk, rf };
        }
        ImVec2 previewHead = hs;
        if (characterPreview) {
            // Points traced from the supplied 800x1200 image. They all use the
            // SAME image transform as AddImage, preventing skeleton drift.
            auto point = [&](float x, float y) {
                return ImVec2(characterMin.x + characterSize.x * (x / 800.0f),
                    characterMin.y + characterSize.y * (y / 1200.0f));
                };
            previewHead = point(487.f, 120.f);
            const ImVec2 neck = point(465.f, 214.f);
            const ImVec2 pelvis = point(431.f, 635.f);
            const ImVec2 lShoulder = point(357.f, 265.f);
            const ImVec2 lElbow = point(275.f, 402.f);
            const ImVec2 lHand = point(389.f, 482.f);
            const ImVec2 rShoulder = point(542.f, 279.f);
            const ImVec2 rElbow = point(564.f, 477.f);
            const ImVec2 rHand = point(543.f, 713.f);
            const ImVec2 lHip = point(335.f, 670.f);
            const ImVec2 rHip = point(466.f, 687.f);
            dummyBones.assign({
                {previewHead,neck}, {neck,point(444.f,425.f)},
                {point(444.f,425.f),pelvis},
                {neck,lShoulder}, {lShoulder,lElbow}, {lElbow,lHand},
                {neck,rShoulder}, {rShoulder,rElbow}, {rElbow,rHand},
                {pelvis,lHip}, {lHip,point(252.f,907.f)}, {point(252.f,907.f),point(208.f,1185.f)},
                {pelvis,rHip}, {rHip,point(520.f,920.f)}, {point(520.f,920.f),point(571.f,1185.f)}
                });
            // Tight ESP boundaries around the visible subject, rather than
            // the original 800 px canvas including its transparent margins.
            rc.x0 = characterMin.x + characterSize.x * 0.22f;
            rc.x1 = characterMin.x + characterSize.x * 0.81f;
            rc.y0 = characterMin.y + characterSize.y * 0.005f;
            rc.y1 = characterMin.y + characterSize.y;
        }
        render_esp_visuals(dl, rc, previewHead, dummyBones, true, true);
        if (note && note[0])
        {
            ImFont* fs = g_fontSmall ? g_fontSmall : ImGui::GetFont();
            ImVec2 ts = fs->CalcTextSizeA(11.0f, FLT_MAX, 0.0f, note);
            ImVec2 notePos{ floorf(vpMin.x + vpw * 0.5f - ts.x * 0.5f), floorf(vpMax.y - ts.y - 4.0f) };
            Menu::DrawOutlinedText(dl, fs, 11.0f, notePos, IM_COL32(160, 160, 170, 220), IM_COL32(0, 0, 0, 255), note);
        }
    }
    void render_for(int64_t uid, ImDrawList* dl, ImVec2 min, ImVec2 max)
    {
        // Always show the selected character when its texture is available.
        // Preserve avatar fallback if device/texture initialization fails.
        ID3D11ShaderResourceView* srv = CharacterTexture();
        if (srv)
            render_2d_fallback_with_esp(dl, min, max, srv, 480, 720, nullptr);
        else if (uid > 0)
            render_2d_fallback_with_esp(dl, min, max,
                players::avatars::avatar_for((long long)uid), 1, 1, nullptr);
    }
    void render(ImDrawList* dl, ImVec2 min, ImVec2 max)
    {
        static double lastUidCheck = -100.0;
        static int64_t cachedUid = kPreviewUid;
        static bool haveCached = false;
        double now = ImGui::GetTime();
        if (now - lastUidCheck > 2.0)
        {
            lastUidCheck = now;
            int64_t live = 0;
            if (g_proc && g_proc->connected() && g_ctx.ready && g_ctx.local_player.addr)
                live = g_proc->read<int64_t>(g_ctx.local_player.addr + Offsets::Player::UserId);
            if (live > 0) { cachedUid = live; haveCached = true; }
            else if (!haveCached) { cachedUid = kPreviewUid; }
        }
        render_for(cachedUid, dl, min, max);
    }
    void refresh()
    {
        if (g_characterTexture) {
            g_characterTexture->Release();
            g_characterTexture = nullptr;
        }
        g_characterDevice = nullptr;
        g_characterUploadAttempted = false;
    }
}

namespace thenwefuckin::world::ambient
{
    void tick(bool on)
    {
        if (on)
        {
            env::vec3 ac{ settings::ambient_color[0], settings::ambient_color[1], settings::ambient_color[2] };
            g_proc->write<env::vec3>(env::s_lightingAddress + Offsets::Lighting::Ambient, ac);
            g_proc->write<env::vec3>(env::s_lightingAddress + Offsets::Lighting::OutdoorAmbient, ac);
            g_proc->write<env::vec3>(env::s_lightingAddress + Offsets::Lighting::ColorShift_Top, ac);
            g_proc->write<env::vec3>(env::s_lightingAddress + Offsets::Lighting::ColorShift_Bottom, ac);
            if (!env::s_clockActive)
            {
                g_proc->write<env::vec3>(env::s_lightingAddress + Offsets::Lighting::GradientTop, ac);
                g_proc->write<env::vec3>(env::s_lightingAddress + Offsets::Lighting::GradientBottom, ac);
            }
            env::s_ambientActive = true;
        }
        else if (env::s_ambientActive)
        {
            g_proc->write<env::vec3>(env::s_lightingAddress + Offsets::Lighting::Ambient, env::s_backup.ambient);
            g_proc->write<env::vec3>(env::s_lightingAddress + Offsets::Lighting::OutdoorAmbient, env::s_backup.outdoor_ambient);
            g_proc->write<env::vec3>(env::s_lightingAddress + Offsets::Lighting::ColorShift_Top, env::s_backup.color_shift_top);
            g_proc->write<env::vec3>(env::s_lightingAddress + Offsets::Lighting::ColorShift_Bottom, env::s_backup.color_shift_bottom);
            if (!env::s_clockActive)
            {
                g_proc->write<env::vec3>(env::s_lightingAddress + Offsets::Lighting::GradientTop, env::s_backup.gradient_top);
                g_proc->write<env::vec3>(env::s_lightingAddress + Offsets::Lighting::GradientBottom, env::s_backup.gradient_bottom);
            }
            env::s_ambientActive = false;
        }
    }
}

#include "../../../menu/core/gui/menu.h"
#include "../../../menu/resources/font.h"
#include "../../../utility/struct/world2screen.h"
#include <algorithm>
#include <cmath>
#include <cstdio>
namespace thenwefuckin::animals
{
    void clear()
    {
        world::clear_entries();
    }
    void tick(ImDrawList* dl, int w, int h)
    {
        bool want = settings::world_animals_enabled;
        if (want && settings::world_animals_key != 0)
            want = Menu::IsMenuKeyActive("##animals_key", settings::world_animals_key, settings::world_animals_key_mode);
        if (!dl || !want)
            return;
        if (!g_proc || !g_proc->connected() || !g_ctx.workspace)
            return;
        world::refresh_entries();
        if (world::g_entries.empty())
            return;

        math::view_matrix view = thenwefuckin::visual::wcache::viewValid
            ? thenwefuckin::visual::wcache::view
            : math::view_matrix{};
        if (!thenwefuckin::visual::wcache::viewValid && !world::fetch_view(view))
            return;
        ImFont* font = g_verdanaFont ? g_verdanaFont : ImGui::GetFont();
        float fw = static_cast<float>(w);
        float fh = static_cast<float>(h);
        char buf[32];
        for (auto& e : world::g_entries)
        {
            if (!e.animal)
                continue;
            if (e.idx < 0 || e.idx > 2 || !settings::world_animals_sel[e.idx])
                continue;
            math::vec3 hp = (e.headPos.x != 0.0f || e.headPos.y != 0.0f || e.headPos.z != 0.0f) ? e.headPos : e.pos;
            math::vec3 rp = (e.rootPos.x != 0.0f || e.rootPos.y != 0.0f || e.rootPos.z != 0.0f) ? e.rootPos : e.pos;
            math::vec3 top3{ hp.x, hp.y + 0.5f, hp.z };
            math::vec3 bot3{ rp.x, rp.y - 2.0f, rp.z };
            math::vec2 top{};
            math::vec2 bot{};
            bool a = projection::to_screen(top3, view, fw, fh, top);
            bool b = projection::to_screen(bot3, view, fw, fh, bot);

            if (!a || !b)
                continue;
            float hh = fabsf(bot.y - top.y) + 8.0f;
            if (hh < 4.0f)
                hh = 4.0f;
            float ww = hh * 0.7f;
            if (ww < 3.0f)
                ww = 3.0f;
            float midX = (top.x + bot.x) * 0.5f;
            float minY = (std::min)(top.y, bot.y) - 4.0f;
            float x0 = std::floor(midX - ww * 0.5f);
            float x1 = std::floor(midX + ww * 0.5f);
            float y0 = std::floor(minY);
            float y1 = std::floor(minY + hh);

            if (midX < -12.0f || midX > fw + 12.0f || (y0 + y1) * 0.5f < -12.0f || (y0 + y1) * 0.5f > fh + 12.0f)
                continue;
            float* bc = settings::world_animals_color[e.idx];
            ImU32 col = ImGui::ColorConvertFloat4ToU32(ImVec4(bc[0], bc[1], bc[2], 1.0f));
            bool showName = settings::world_animals_name[e.idx];
            bool showDist = settings::world_animals_dist[e.idx];
            if (!showName && !showDist)
                continue;
            float meters = e.dist * 0.28f;
            if (meters < 10.0f)
                snprintf(buf, sizeof(buf), "%.1fm", (double)meters);
            else
                snprintf(buf, sizeof(buf), "%.0fm", (double)meters);
            if (showName && showDist)
            {
                ImVec2 tsD = font->CalcTextSizeA(13.0f, FLT_MAX, 0.0f, buf);
                ImVec2 tsN = font->CalcTextSizeA(13.0f, FLT_MAX, 0.0f, e.name.c_str());
                world::draw_text(dl, font, midX - tsN.x * 0.5f, y0 - tsN.y - tsD.y - 3.0f, IM_COL32(255, 255, 255, 255), e.name.c_str());
                world::draw_text(dl, font, midX - tsD.x * 0.5f, y0 - tsD.y - 1.0f, col, buf);
            }
            else if (showDist)
            {
                ImVec2 tsD = font->CalcTextSizeA(13.0f, FLT_MAX, 0.0f, buf);
                world::draw_text(dl, font, midX - tsD.x * 0.5f, y0 - tsD.y - 1.0f, col, buf);
            }
            else
            {
                ImVec2 tsN = font->CalcTextSizeA(13.0f, FLT_MAX, 0.0f, e.name.c_str());
                world::draw_text(dl, font, midX - tsN.x * 0.5f, y0 - tsN.y - 1.0f, IM_COL32(255, 255, 255, 255), e.name.c_str());
            }
        }
    }
}

#include "../../aim/aim.h"
#include "../../../menu/core/gui/menu.h"
#include "../../../menu/resources/font.h"
#include "../../../utility/struct/world2screen.h"
#include <algorithm>
#include <cstdio>
namespace thenwefuckin::bots
{
    void clear()
    {
        world::clear_entries();
    }
    void tick(ImDrawList* dl, int w, int h)
    {
        bool want = settings::world_bots_enabled;
        if (want && settings::world_bots_key != 0)
            want = Menu::IsMenuKeyActive("##bots_key", settings::world_bots_key, settings::world_bots_key_mode);
        if (!dl || !want)
            return;
        if (!g_proc || !g_proc->connected() || !g_ctx.workspace)
            return;
        world::refresh_entries();
        if (world::g_entries.empty())
            return;

        math::view_matrix view = thenwefuckin::visual::wcache::viewValid
            ? thenwefuckin::visual::wcache::view
            : math::view_matrix{};
        if (!thenwefuckin::visual::wcache::viewValid && !world::fetch_view(view))
            return;
        ImFont* font = g_verdanaFont ? g_verdanaFont : ImGui::GetFont();
        float fw = static_cast<float>(w);
        float fh = static_cast<float>(h);
        char buf[32];
        for (auto& e : world::g_entries)
        {
            if (!e.bots)
                continue;
            if (e.idx < 0 || e.idx > 3 || !settings::world_bots_sel[e.idx])
                continue;
            math::vec3 hp = (e.headPos.x != 0.0f || e.headPos.y != 0.0f || e.headPos.z != 0.0f) ? e.headPos : e.pos;
            math::vec3 rp = (e.rootPos.x != 0.0f || e.rootPos.y != 0.0f || e.rootPos.z != 0.0f) ? e.rootPos : e.pos;
            math::vec3 top3{ hp.x, hp.y + 0.5f, hp.z };
            math::vec3 bot3{ rp.x, rp.y - 2.5f, rp.z };
            math::vec2 top{};
            math::vec2 bot{};
            bool a = projection::to_screen(top3, view, fw, fh, top);
            bool b = projection::to_screen(bot3, view, fw, fh, bot);

            if (!a || !b)
                continue;
            float hh = fabsf(bot.y - top.y) + 10.0f;
            if (hh < 4.0f)
                hh = 4.0f;
            float ww = hh * 0.72f;
            if (ww < 3.0f)
                ww = 3.0f;
            float midX = (top.x + bot.x) * 0.5f;
            float minY = (std::min)(top.y, bot.y) - 5.0f;
            float x0 = std::floor(midX - ww * 0.5f);
            float x1 = std::floor(midX + ww * 0.5f);
            float y0 = std::floor(minY);
            float y1 = std::floor(minY + hh);

            if (midX < -12.0f || midX > fw + 12.0f || (y0 + y1) * 0.5f < -12.0f || (y0 + y1) * 0.5f > fh + 12.0f)
                continue;

            bool oversize = ((x1 - x0) > fw * 0.85f || (y1 - y0) > fh * 0.85f);
            float* bc = settings::world_bots_color[e.idx];
            ImU32 col = ImGui::ColorConvertFloat4ToU32(ImVec4(bc[0], bc[1], bc[2], 1.0f));
            bool showBox = settings::world_bots_box[e.idx] && !oversize;
            bool showName = settings::world_bots_name[e.idx];
            bool showDist = settings::world_bots_dist[e.idx];
            if (showBox)
            {
                dl->AddRect(ImVec2(x0 - 1.0f, y0 - 1.0f), ImVec2(x1 + 1.0f, y1 + 1.0f), IM_COL32(0, 0, 0, 255));
                dl->AddRect(ImVec2(x0, y0), ImVec2(x1, y1), col);
                dl->AddRect(ImVec2(x0 + 1.0f, y0 + 1.0f), ImVec2(x1 - 1.0f, y1 - 1.0f), IM_COL32(0, 0, 0, 255));
            }
            float meters = e.dist * 0.28f;
            if (meters < 10.0f)
                snprintf(buf, sizeof(buf), "%.1fm", (double)meters);
            else
                snprintf(buf, sizeof(buf), "%.0fm", (double)meters);
            if (showName)
            {
                ImVec2 tsN = font->CalcTextSizeA(13.0f, FLT_MAX, 0.0f, e.name.c_str());
                world::draw_text(dl, font, midX - tsN.x * 0.5f, y0 - tsN.y - 1.0f, IM_COL32(255, 255, 255, 255), e.name.c_str());
            }
            if (showDist)
            {
                ImVec2 tsD = font->CalcTextSizeA(13.0f, FLT_MAX, 0.0f, buf);
                world::draw_text(dl, font, midX - tsD.x * 0.5f, y1 + 1.0f, col, buf);
            }
        }
    }
}

namespace thenwefuckin::world::clock
{
    void tick(bool on)
    {
        if (on)
        {
            env::apply_clock_time(env::s_lightingAddress, settings::time_value);
            env::s_clockActive = true;
        }
        else if (env::s_clockActive)
        {
            env::restore_clock_params(env::s_backup);
            env::s_clockActive = false;
        }
    }
}

#include "../../../utility/struct/offsets.h"
#include <cmath>
namespace thenwefuckin::world
{
    bool fetch_view(math::view_matrix& out)
    {
        if (!g_proc || !g_proc->connected())
            return false;
        uint64_t vis = g_proc->read<uint64_t>(g_proc->base() + Offsets::VisualEngine::Pointer);
        if (!vis)
            return false;
        out = g_proc->read<math::view_matrix>(vis + Offsets::VisualEngine::ViewMatrix);
        return true;
    }
    void draw_text(ImDrawList* dl, ImFont* font, float x, float y, ImU32 col, const char* text)
    {
        if (!dl || !text || !text[0])
            return;
        if (!font)
            font = ImGui::GetFont();
        float ix = std::floor(x);
        float iy = std::floor(y);
        dl->AddText(font, 13.0f, ImVec2(ix - 1.0f, iy - 1.0f), IM_COL32(0, 0, 0, 255), text);
        dl->AddText(font, 13.0f, ImVec2(ix + 1.0f, iy - 1.0f), IM_COL32(0, 0, 0, 255), text);
        dl->AddText(font, 13.0f, ImVec2(ix - 1.0f, iy + 1.0f), IM_COL32(0, 0, 0, 255), text);
        dl->AddText(font, 13.0f, ImVec2(ix + 1.0f, iy + 1.0f), IM_COL32(0, 0, 0, 255), text);
        dl->AddText(font, 13.0f, ImVec2(ix, iy), col, text);
    }
}

#include "../../../utility/struct/offsets.h"
#include "../../../utility/logger/logger.h"
#include <cmath>
#include <utility>
#include <vector>
namespace thenwefuckin::world
{
    bool match_node(const std::string& n, bool& plant, bool& bots, bool& animal, bool& tool, bool& crate, bool& keycard, int& idx)
    {
        plant = false;
        bots = false;
        animal = false;
        tool = false;
        crate = false;
        keycard = false;
        idx = -1;
        for (int i = 0; i < 3; ++i)
        {
            if (n != kOreNames[i])
                continue;
            bool on = (i == 0) ? settings::world_ore_stone
                : (i == 1) ? settings::world_ore_phosphate
                : settings::world_ore_metal;
            if (!on)
                return false;
            idx = i;
            return true;
        }
        for (int i = 0; i < 7; ++i)
        {
            if (n != kPlantNames[i])
                continue;
            if (!settings::world_plant_sel[i])
                return false;
            plant = true;
            idx = i;
            return true;
        }
        if (settings::world_bots_enabled || settings::aim_bots)
        {
            for (int i = 0; i < 4; ++i)
            {
                bool hit = false;
                if (i == 3)
                {

                    if (n.find("Heli") != std::string::npos &&
                        n.find("Rocket") == std::string::npos &&
                        n.find("Crate") == std::string::npos)
                        hit = true;
                    else if (n == kBotsNames[i])
                        hit = true;
                }
                else if (n == kBotsNames[i])
                    hit = true;
                if (!hit)
                    continue;
                if (!settings::world_bots_sel[i] && !settings::aim_bots)
                    return false;
                bots = true;
                idx = i;
                return true;
            }
        }
        if (settings::world_animals_enabled)
        {
            for (int i = 0; i < 3; ++i)
            {
                if (n != kAnimalNames[i])
                    continue;
                if (!settings::world_animals_sel[i])
                    return false;
                animal = true;
                idx = i;
                return true;
            }
        }
        if (settings::world_tools_enabled)
        {
            for (int i = 0; i < 7; ++i)
            {
                if (n != kToolNames[i])
                    continue;
                if (!settings::world_tools_sel[i])
                    return false;
                tool = true;
                idx = i;
                return true;
            }
        }
        if (settings::world_crates_enabled)
        {
            for (int i = 0; i < 8; ++i)
            {
                if (n != kCrateNames[i])
                    continue;
                if (!settings::world_crates_sel[i])
                    return false;
                crate = true;
                idx = i;
                return true;
            }
        }
        if (settings::world_keycards_enabled)
        {
            if (n != "Keycards")
            {
                for (int i = 0; i < 5; ++i)
                {
                    if (n.find(kKeycardNames[i]) == std::string::npos)
                        continue;
                    if (!settings::world_keycards_sel[i])
                        return false;
                    keycard = true;
                    idx = i;
                    return true;
                }
            }
        }
        return false;
    }
    math::vec3 instance_pos(node inst);
    math::vec3 keycard_pos(node inst)
    {
        if (!inst)
            return {};
        std::vector<std::pair<node, int>> st;
        st.emplace_back(inst, 0);
        int vis = 0;
        while (!st.empty() && vis < 60)
        {
            auto [nd, depth] = st.back();
            st.pop_back();
            ++vis;
            if (nd.name() == "HumanoidRootPart" &&
                (nd.class_name() == "Part" || nd.class_name() == "MeshPart"))
            {
                math::vec3 p = instance_pos(nd);
                if (!(p.x == 0.0f && p.y == 0.0f && p.z == 0.0f))
                    return p;
                return {};
            }
            if (depth < 3)
            {
                for (auto& c : nd.children())
                    st.emplace_back(c, depth + 1);
            }
        }
        return {};
    }
    math::vec3 instance_pos(node inst)
    {
        if (!inst)
            return {};
        uintptr_t prim = inst.primitive();
        if (prim)
        {
            math::vec3 p = g_proc->read<math::vec3>(prim + Offsets::Primitive::Position);
            if (!(p.x == 0.0f && p.y == 0.0f && p.z == 0.0f))
                return p;
        }
        uintptr_t pp = g_proc->read<uintptr_t>(inst.addr + Offsets::Model::PrimaryPart);
        if (pp)
        {
            uintptr_t pprim = g_proc->read<uintptr_t>(pp + Offsets::BasePart::Primitive);
            if (pprim)
            {
                math::vec3 p = g_proc->read<math::vec3>(pprim + Offsets::Primitive::Position);
                if (!(p.x == 0.0f && p.y == 0.0f && p.z == 0.0f))
                    return p;
            }
        }
        for (auto& c : inst.children())
        {
            uintptr_t cp = c.primitive();
            if (cp)
            {
                math::vec3 p = g_proc->read<math::vec3>(cp + Offsets::Primitive::Position);
                if (!(p.x == 0.0f && p.y == 0.0f && p.z == 0.0f))
                    return p;
            }
            for (auto& cc : c.children())
            {
                uintptr_t ccp = cc.primitive();
                if (!ccp)
                    continue;
                math::vec3 p = g_proc->read<math::vec3>(ccp + Offsets::Primitive::Position);
                if (!(p.x == 0.0f && p.y == 0.0f && p.z == 0.0f))
                    return p;
            }
        }
        return {};
    }
    math::vec3 local_anchor()
    {
        if (g_ctx.local_root)
        {
            math::vec3 p = g_ctx.local_root.position();
            if (!(p.x == 0.0f && p.y == 0.0f && p.z == 0.0f))
                return p;
        }
        if (g_ctx.camera)
            return g_proc->read<math::vec3>(g_ctx.camera.addr + Offsets::Camera::Position);
        return {};
    }
    math::vec3 part_pos(std::uintptr_t part)
    {
        if (!part)
            return {};
        uintptr_t prim = g_proc->read<std::uintptr_t>(part + Offsets::BasePart::Primitive);
        if (!prim)
            return {};
        return g_proc->read<math::vec3>(prim + Offsets::Primitive::Position);
    }
    void fast_refresh()
    {
        math::vec3 lp = local_anchor();
        for (auto it = g_entries.begin(); it != g_entries.end();)
        {
            std::uintptr_t par = g_proc->read<std::uintptr_t>(it->inst + Offsets::Instance::Parent);
            if (!par)
            {
                if (++it->zeroStreak >= 5)
                {
                    it = g_entries.erase(it);
                    continue;
                }
                ++it;
                continue;
            }
            bool useParts = (it->bots || it->animal) && it->rootPrim != 0;
            math::vec3 rp{};
            math::vec3 hp{};
            if (useParts)
            {
                if (it->rootPrim)
                    rp = g_proc->read<math::vec3>(it->rootPrim + Offsets::Primitive::Position);
                if (it->headPrim)
                    hp = g_proc->read<math::vec3>(it->headPrim + Offsets::Primitive::Position);
                bool rZero = (rp.x == 0.0f && rp.y == 0.0f && rp.z == 0.0f);
                bool hZero = (hp.x == 0.0f && hp.y == 0.0f && hp.z == 0.0f);
                if (rZero && hZero)
                {
                    if (++it->zeroStreak >= 5)
                    {
                        it = g_entries.erase(it);
                        continue;
                    }
                    ++it;
                    continue;
                }
                it->zeroStreak = 0;
                if (!hZero)
                    it->headPos = hp;
                if (!rZero)
                {
                    it->rootPos = rp;
                    it->pos = rp;
                    it->dist = (rp - lp).length();
                }
                else if (!hZero)
                {
                    it->pos = hp;
                    it->dist = (hp - lp).length();
                }
            }
            else
            {
                math::vec3 p = instance_pos(node{ it->inst });
                bool zero = (p.x == 0.0f && p.y == 0.0f && p.z == 0.0f);
                if (zero)
                {
                    if (++it->zeroStreak >= 5)
                    {
                        it = g_entries.erase(it);
                        continue;
                    }
                    ++it;
                    continue;
                }
                it->zeroStreak = 0;
                it->pos = p;
                it->dist = (p - lp).length();
                if (it->bots || it->animal)
                {
                    math::vec3 hp2 = part_pos(it->headPart);
                    math::vec3 rp2 = part_pos(it->rootPart);
                    if (!(hp2.x == 0.0f && hp2.y == 0.0f && hp2.z == 0.0f))
                        it->headPos = hp2;
                    if (!(rp2.x == 0.0f && rp2.y == 0.0f && rp2.z == 0.0f))
                    {
                        it->rootPos = rp2;
                        it->pos = rp2;
                        it->dist = (rp2 - lp).length();
                    }
                }
            }
            if ((it->animal || it->bots) && it->humanoid)
            {
                float ahp = g_proc->read<float>(it->humanoid + Offsets::Humanoid::Health);
                float amx = g_proc->read<float>(it->humanoid + Offsets::Humanoid::MaxHealth);
                if (std::isfinite(ahp) && ahp > 0.0f)
                {
                    it->hp = ahp;
                    it->hpValid = true;
                    if (std::isfinite(amx) && amx > 0.0f)
                        it->maxHp = amx;
                }
                else if (it->animal || (it->bots && std::isfinite(ahp)))
                {
                    it = g_entries.erase(it);
                    continue;
                }
            }
            else if (it->bots && it->hpValue)
            {
                float vhp = 0.0f;
                if (it->hpValueIsInt)
                    vhp = (float)g_proc->read<int32_t>(it->hpValue + Offsets::Misc::Value);
                else
                    vhp = (float)g_proc->read<double>(it->hpValue + Offsets::Misc::Value);
                if (std::isfinite(vhp) && vhp >= 0.0f && vhp < 1000000.0f)
                {
                    it->hp = vhp;
                    it->hpValid = true;
                    if (it->maxHpValue)
                    {
                        float vmx = 0.0f;
                        if (it->maxHpValueIsInt)
                            vmx = (float)g_proc->read<int32_t>(it->maxHpValue + Offsets::Misc::Value);
                        else
                            vmx = (float)g_proc->read<double>(it->maxHpValue + Offsets::Misc::Value);
                        if (std::isfinite(vmx) && vmx > 0.0f && vmx < 1000000.0f)
                            it->maxHp = vmx;
                    }
                }
            }
            ++it;
        }
    }
    void full_scan()
    {
        if (!g_ctx.workspace || !g_proc || !g_proc->connected())
        {
            g_scanning = false;
            return;
        }
        if (!g_scanning || g_ctx.workspace.addr != g_scanWs)
        {
            while (!g_scanQ.empty())
                g_scanQ.pop();
            g_scanOut.clear();
            g_scanOut.reserve(256);
            g_scanQ.push(g_ctx.workspace.addr);
            g_scanLp = local_anchor();
            g_scanWs = g_ctx.workspace.addr;
            g_scanned = 0;
            g_scanning = true;
            g_scanLocalChar = 0;
            if (g_ctx.local_player)
            {
                node lc = g_ctx.get_character(g_ctx.local_player);
                if (lc)
                    g_scanLocalChar = lc.addr;
            }
        }
        math::vec3 lp = g_scanLp;
        unsigned long long t0 = GetTickCount64();
        std::size_t n = 0;
        while (!g_scanQ.empty() && g_scanned < kMaxScan)
        {
            if (n >= kSliceNodes)
                break;
            if (n > 0 && GetTickCount64() - t0 >= 6)
                break;
            node cur{ g_scanQ.front() };
            g_scanQ.pop();
            ++g_scanned;
            ++n;
            if (!cur)
                continue;
            std::string cls = cur.class_name();
            bool isFolderCls = (cls == "Folder");
            bool isModelCls = (cls == "Model");
            bool isPartCls = (cls == "MeshPart" || cls == "Part");
            bool isWsCls = (cls == "Workspace");
            if (!isFolderCls && !isModelCls && !isPartCls && !isWsCls)
                continue;
            std::string nm = cur.name();
            bool isPlant = false;
            bool isBots = false;
            bool isAnimal = false;
            bool isTool = false;
            bool isCrate = false;
            bool isKeycard = false;
            int idx = -1;
            if (cls == "Folder" && nm != "Keycards" && settings::world_keycards_enabled)
            {
                for (int i = 0; i < 5; ++i)
                {
                    if (nm.find(kKeycardNames[i]) == std::string::npos)
                        continue;
                    if (!settings::world_keycards_sel[i])
                        break;
                    math::vec3 kp = keycard_pos(cur);
                    if (kp.x == 0.0f && kp.y == 0.0f && kp.z == 0.0f)
                        break;
                    float kd = (kp - lp).length();
                    if (kd < kMaxDist)
                    {
                        Entry e{};
                        e.name = nm;
                        e.pos = kp;
                        e.dist = kd;
                        e.idx = i;
                        e.keycard = true;
                        e.inst = cur.addr;
                        g_scanOut.push_back(std::move(e));
                    }
                    break;
                }
            }
            if ((cls == "Model" || cls == "MeshPart" || cls == "Part") && match_node(nm, isPlant, isBots, isAnimal, isTool, isCrate, isKeycard, idx))
            {

                if (g_scanLocalChar != 0)
                {
                    if (cur.addr == g_scanLocalChar)
                        continue;
                    std::uintptr_t mpar = g_proc->read<std::uintptr_t>(cur.addr + Offsets::Instance::Parent);
                    if (mpar == g_scanLocalChar)
                        continue;
                }
                math::vec3 p = instance_pos(cur);
                if (!(p.x == 0.0f && p.y == 0.0f && p.z == 0.0f))
                {
                    float d = (p - lp).length();
                    if (d < kMaxDist)
                    {
                        Entry e{};
                        e.name = isPlant ? kPlantNames[idx] : (isBots ? kBotsDisplay[idx] : (isAnimal ? kAnimalDisplay[idx] : (isTool ? kToolNames[idx] : (isCrate ? kCrateNames[idx] : (isKeycard ? nm : kOreDisplay[idx])))));
                        e.pos = p;
                        e.dist = d;
                        e.idx = idx;
                        e.plant = isPlant;
                        e.bots = isBots;
                        e.animal = isAnimal;
                        e.tool = isTool;
                        e.crate = isCrate;
                        e.keycard = isKeycard;
                        e.inst = cur.addr;
                        if (isBots || isAnimal)
                        {
                            std::uintptr_t headAddr = 0, hrpAddr = 0, torsoAddr = 0;
                            std::uintptr_t armLAddr = 0, armRAddr = 0, legLAddr = 0, legRAddr = 0;
                            std::uintptr_t humAddr = 0;
                            std::uintptr_t hpValAddr = 0, maxHpValAddr = 0;
                            bool hpIsInt = false, maxHpIsInt = false;
                            bool isR6guess = true;
                            for (auto& ch : cur.children())
                            {
                                std::string cc = ch.class_name();
                                bool isPart = (cc == "Part" || cc == "MeshPart");
                                bool isHpVal = (cc == "NumberValue" || cc == "IntValue");
                                if (cc != "Humanoid" && !isPart && !isHpVal)
                                    continue;
                                std::string cn = ch.name();
                                if (cc == "Humanoid" && !humAddr)
                                {
                                    humAddr = ch.addr;
                                    continue;
                                }
                                if (isHpVal)
                                {
                                    if (!hpValAddr && (cn == "Health" || cn == "HP" || cn == "HitPoints" || cn == "CurrentHealth"))
                                    {
                                        hpValAddr = ch.addr;
                                        hpIsInt = (cc == "IntValue");
                                    }
                                    else if (!maxHpValAddr && (cn == "MaxHealth" || cn == "MaxHP" || cn == "MaxHitPoints" || cn == "MaxHitPointsValue"))
                                    {
                                        maxHpValAddr = ch.addr;
                                        maxHpIsInt = (cc == "IntValue");
                                    }
                                    continue;
                                }
                                if (!isPart)
                                    continue;
                                if (cn == "Head" && !headAddr) headAddr = ch.addr;
                                else if (cn == "HumanoidRootPart" && !hrpAddr) hrpAddr = ch.addr;
                                else if (cn == "Torso" && !torsoAddr) { torsoAddr = ch.addr; }
                                else if (cn == "UpperTorso" && !torsoAddr) { torsoAddr = ch.addr; isR6guess = false; }
                                else if (cn == "LowerTorso") { isR6guess = false; }
                                else if ((cn == "Left Arm" || cn == "LeftArm" || cn == "LeftUpperArm" || cn == "LeftLowerArm" || cn == "LeftHand") && !armLAddr) armLAddr = ch.addr;
                                else if ((cn == "Right Arm" || cn == "RightArm" || cn == "RightUpperArm" || cn == "RightLowerArm" || cn == "RightHand") && !armRAddr) armRAddr = ch.addr;
                                else if ((cn == "Left Leg" || cn == "LeftLeg" || cn == "LeftUpperLeg" || cn == "LeftLowerLeg" || cn == "LeftFoot") && !legLAddr) legLAddr = ch.addr;
                                else if ((cn == "Right Leg" || cn == "RightLeg" || cn == "RightUpperLeg" || cn == "RightLowerLeg" || cn == "RightFoot") && !legRAddr) legRAddr = ch.addr;
                                if (headAddr && hrpAddr && torsoAddr && armLAddr && armRAddr && legLAddr && legRAddr && humAddr)
                                    break;
                            }
                            e.headPart = headAddr;
                            e.rootPart = hrpAddr;
                            if (headAddr)
                                e.headPrim = g_proc->read<std::uintptr_t>(headAddr + Offsets::BasePart::Primitive);
                            if (hrpAddr)
                                e.rootPrim = g_proc->read<std::uintptr_t>(hrpAddr + Offsets::BasePart::Primitive);
                            if (torsoAddr)
                                e.torsoPrim = g_proc->read<std::uintptr_t>(torsoAddr + Offsets::BasePart::Primitive);
                            if (armLAddr)
                                e.armLPrim = g_proc->read<std::uintptr_t>(armLAddr + Offsets::BasePart::Primitive);
                            if (armRAddr)
                                e.armRPrim = g_proc->read<std::uintptr_t>(armRAddr + Offsets::BasePart::Primitive);
                            if (legLAddr)
                                e.legLPrim = g_proc->read<std::uintptr_t>(legLAddr + Offsets::BasePart::Primitive);
                            if (legRAddr)
                                e.legRPrim = g_proc->read<std::uintptr_t>(legRAddr + Offsets::BasePart::Primitive);
                            e.npcR6 = isR6guess;
                            if (isBots && !e.rootPart)
                                continue;
                            math::vec3 hp{};
                            math::vec3 rp{};
                            if (e.headPrim)
                                hp = g_proc->read<math::vec3>(e.headPrim + Offsets::Primitive::Position);
                            else
                                hp = part_pos(e.headPart);
                            if (e.rootPrim)
                                rp = g_proc->read<math::vec3>(e.rootPrim + Offsets::Primitive::Position);
                            else
                                rp = part_pos(e.rootPart);
                            if (!(hp.x == 0.0f && hp.y == 0.0f && hp.z == 0.0f))
                                e.headPos = hp;
                            if (!(rp.x == 0.0f && rp.y == 0.0f && rp.z == 0.0f))
                            {
                                e.rootPos = rp;
                                e.pos = rp;
                                e.dist = (rp - lp).length();
                            }
                            else if (isBots)
                                continue;
                            if (humAddr)
                            {
                                e.humanoid = humAddr;
                                float bhp = g_proc->read<float>(humAddr + Offsets::Humanoid::Health);
                                float bmx = g_proc->read<float>(humAddr + Offsets::Humanoid::MaxHealth);
                                if (std::isfinite(bhp) && bhp > 0.0f)
                                {
                                    e.hp = bhp;
                                    e.maxHp = (std::isfinite(bmx) && bmx > 0.0f) ? bmx : 100.0f;
                                    e.hpValid = true;
                                }
                                else if (isBots && std::isfinite(bhp))
                                {
                                    continue;
                                }
                            }
                            if (!e.humanoid && hpValAddr)
                            {
                                e.hpValue = hpValAddr;
                                e.hpValueIsInt = hpIsInt;
                                e.maxHpValue = maxHpValAddr;
                                e.maxHpValueIsInt = maxHpIsInt;
                                float vhp = 0.0f;
                                if (hpIsInt)
                                    vhp = (float)g_proc->read<int32_t>(hpValAddr + Offsets::Misc::Value);
                                else
                                    vhp = (float)g_proc->read<double>(hpValAddr + Offsets::Misc::Value);
                                if (std::isfinite(vhp) && vhp > 0.0f && vhp < 1000000.0f)
                                {
                                    e.hp = vhp;
                                    e.maxHp = 100.0f;
                                    e.hpValid = true;
                                    if (maxHpValAddr)
                                    {
                                        float vmx = 0.0f;
                                        if (maxHpIsInt)
                                            vmx = (float)g_proc->read<int32_t>(maxHpValAddr + Offsets::Misc::Value);
                                        else
                                            vmx = (float)g_proc->read<double>(maxHpValAddr + Offsets::Misc::Value);
                                        if (std::isfinite(vmx) && vmx > 0.0f && vmx < 1000000.0f)
                                            e.maxHp = vmx;
                                    }
                                }
                            }
                            if (isBots && !e.humanoid && !e.hpValue && e.maxHp <= 0.0f)
                            {
                                e.hp = 100.0f;
                                e.maxHp = 100.0f;
                            }
                        }
                        if (isAnimal)
                        {
                            node hum = cur.find_child_of_class("Humanoid");
                            if (hum)
                            {
                                e.humanoid = hum.addr;
                                float ahp = g_proc->read<float>(hum.addr + Offsets::Humanoid::Health);
                                float amx = g_proc->read<float>(hum.addr + Offsets::Humanoid::MaxHealth);
                                if (std::isfinite(ahp) && ahp > 0.0f)
                                {
                                    e.hp = ahp;
                                    e.maxHp = (std::isfinite(amx) && amx > 0.0f) ? amx : 100.0f;
                                }
                                else
                                {
                                    continue;
                                }
                            }
                            else
                            {
                                e.hp = 100.0f;
                                e.maxHp = 100.0f;
                            }
                        }
                        g_scanOut.push_back(std::move(e));
                    }
                }
            }
            if (cls == "Workspace" || cls == "Folder" || cls == "Model")
            {
                for (auto& k : cur.children())
                {
                    if (g_scanQ.size() > kMaxQueue)
                        break;
                    g_scanQ.push(k.addr);
                }
            }
        }
        if (!g_scanQ.empty() && g_scanned < kMaxScan)
            return;
        int nOre = 0, nPlant = 0, nBots = 0, nAnimal = 0, nTool = 0, nCrate = 0, nKey = 0;
        for (auto& e : g_scanOut)
        {
            if (e.bots)
                ++nBots;
            else if (e.animal)
                ++nAnimal;
            else if (e.tool)
                ++nTool;
            else if (e.crate)
                ++nCrate;
            else if (e.keycard)
                ++nKey;
            else if (e.plant)
                ++nPlant;
            else
                ++nOre;
        }
        static int s_lastOre = -1, s_lastPlant = -1, s_lastBots = -1, s_lastAnimal = -1, s_lastTool = -1, s_lastCrate = -1, s_lastKey = -1;
        if (nOre != s_lastOre || nPlant != s_lastPlant || nBots != s_lastBots || nAnimal != s_lastAnimal || nTool != s_lastTool || nCrate != s_lastCrate || nKey != s_lastKey)
        {
            s_lastOre = nOre;
            s_lastPlant = nPlant;
            s_lastBots = nBots;
            s_lastAnimal = nAnimal;
            s_lastTool = nTool;
            s_lastCrate = nCrate;
            s_lastKey = nKey;
            LOGF("world", "scan: %d ore %d plant %d bots %d animals %d tools %d crates %d keys", nOre, nPlant, nBots, nAnimal, nTool, nCrate, nKey);
        }
        g_entries.swap(g_scanOut);
        g_scanning = false;
        g_lastScan = std::chrono::steady_clock::now();
    }
    void refresh_entries()
    {
        auto now = std::chrono::steady_clock::now();
        if (g_lastFast == std::chrono::steady_clock::time_point{} ||
            std::chrono::duration_cast<std::chrono::milliseconds>(now - g_lastFast).count() >= 100)
        {
            g_lastFast = now;
            if (!g_entries.empty())
                fast_refresh();
        }
        if (g_scanning)
        {
            full_scan();
            return;
        }
        if (g_lastScan == std::chrono::steady_clock::time_point{} ||
            std::chrono::duration_cast<std::chrono::milliseconds>(now - g_lastScan).count() >= 2000)
        {
            full_scan();
        }
    }
    void clear_entries()
    {
        g_entries.clear();
        while (!g_scanQ.empty())
            g_scanQ.pop();
        g_scanOut.clear();
        g_scanning = false;
        g_scanWs = 0;
        g_scanned = 0;
        g_lastScan = std::chrono::steady_clock::time_point{};
        g_lastFast = std::chrono::steady_clock::time_point{};
    }
}

#include "../../../menu/core/gui/menu.h"
#include "../../../menu/resources/font.h"
#include "../../../utility/struct/world2screen.h"
#include <cstdio>
namespace thenwefuckin::crates
{
    void clear()
    {
        world::clear_entries();
    }
    void tick(ImDrawList* dl, int w, int h)
    {
        bool want = settings::world_crates_enabled;
        if (want && settings::world_crates_key != 0)
            want = Menu::IsMenuKeyActive("##crates_key", settings::world_crates_key, settings::world_crates_key_mode);
        if (!dl || !want)
            return;
        if (!g_proc || !g_proc->connected() || !g_ctx.workspace)
            return;
        world::refresh_entries();
        if (world::g_entries.empty())
            return;

        math::view_matrix view = thenwefuckin::visual::wcache::viewValid
            ? thenwefuckin::visual::wcache::view
            : math::view_matrix{};
        if (!thenwefuckin::visual::wcache::viewValid && !world::fetch_view(view))
            return;
        ImFont* font = g_verdanaFont ? g_verdanaFont : ImGui::GetFont();
        float fw = static_cast<float>(w);
        float fh = static_cast<float>(h);
        char buf[32];
        for (auto& e : world::g_entries)
        {
            if (!e.crate)
                continue;
            if (e.idx < 0 || e.idx > 7 || !settings::world_crates_sel[e.idx])
                continue;
            math::vec2 s{};
            if (!projection::to_screen(e.pos, view, fw, fh, s))
                continue;
            if (s.x < -12.0f || s.x > fw + 12.0f || s.y < -12.0f || s.y > fh + 12.0f)
                continue;
            float* col = settings::world_crates_color[e.idx];
            ImU32 dc = ImGui::ColorConvertFloat4ToU32(ImVec4(col[0], col[1], col[2], 1.0f));
            bool n = settings::world_crates_name[e.idx];
            bool d = settings::world_crates_dist[e.idx];
            if (!n && !d)
                continue;
            float meters = e.dist * 0.28f;
            if (meters < 10.0f)
                snprintf(buf, sizeof(buf), "%.1fm", (double)meters);
            else
                snprintf(buf, sizeof(buf), "%.0fm", (double)meters);
            if (n && d)
            {
                ImVec2 tsD = font->CalcTextSizeA(13.0f, FLT_MAX, 0.0f, buf);
                ImVec2 tsN = font->CalcTextSizeA(13.0f, FLT_MAX, 0.0f, e.name.c_str());
                world::draw_text(dl, font, s.x - tsN.x * 0.5f, s.y - tsN.y - tsD.y - 3.0f, IM_COL32(255, 255, 255, 255), e.name.c_str());
                world::draw_text(dl, font, s.x - tsD.x * 0.5f, s.y - tsD.y - 1.0f, dc, buf);
            }
            else if (d)
            {
                ImVec2 tsD = font->CalcTextSizeA(13.0f, FLT_MAX, 0.0f, buf);
                world::draw_text(dl, font, s.x - tsD.x * 0.5f, s.y - tsD.y - 1.0f, dc, buf);
            }
            else
            {
                ImVec2 tsN = font->CalcTextSizeA(13.0f, FLT_MAX, 0.0f, e.name.c_str());
                world::draw_text(dl, font, s.x - tsN.x * 0.5f, s.y - tsN.y - 1.0f, IM_COL32(255, 255, 255, 255), e.name.c_str());
            }
        }
    }
}

#include "../../../utility/struct/offsets.h"
#include "../../../menu/core/gui/menu.h"
#include <cmath>
namespace thenwefuckin::world::env
{
    namespace
    {
        constexpr float k_pi = 3.1415927f;
        constexpr float k_hour = 3600.0f;
        constexpr float k_day = 86400.0f;
        constexpr float k_sunrise = 6.0f * k_hour;
        constexpr float k_sunset = 18.0f * k_hour;
        constexpr float k_rise_set = k_hour;
        constexpr float k_solar_year = 365.2564f * k_day;
        constexpr float k_half_solar = 182.6282f;
        inline float deg_to_rad(float deg)
        {
            return deg * (k_pi / 180.0f);
        }
        inline vec3 vcross(const vec3& a, const vec3& b)
        {
            return { a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x };
        }
        inline vec3 spline(float t, const float* times, const vec3* colors, int count)
        {
            if (count <= 0)
                return { 1.0f, 1.0f, 1.0f };
            if (t <= times[0])
                return colors[0];
            if (t >= times[count - 1])
                return colors[count - 1];
            for (int i = 0; i < count - 1; i++)
            {
                if (t < times[i] || t > times[i + 1])
                    continue;
                float span = times[i + 1] - times[i];
                float a = span > 0.0f ? (t - times[i]) / span : 0.0f;
                return (colors[i] * (1.0f - a)) + (colors[i + 1] * a);
            }
            return colors[0];
        }
        inline vec3 rotate_axis_angle(const vec3& v, const vec3& axis, float angle)
        {
            float cos_a = std::cos(angle);
            float sin_a = std::sin(angle);
            return (v * cos_a) + (vcross(axis, v) * sin_a) + (axis * (axis.dot(v) * (1.0f - cos_a)));
        }
        inline vec3 true_sun_position(float source_angle, float abs_seconds, float latitude_deg)
        {
            vec3 sun{ std::sin(source_angle), -std::cos(source_angle), 0.0f };
            float day_of_year = (abs_seconds - std::floor(abs_seconds / k_solar_year) * k_solar_year) / k_day;
            float sun_offset = -deg_to_rad(23.5f) * std::cos(k_pi * (day_of_year - k_half_solar) / k_half_solar) - deg_to_rad(latitude_deg);
            vec3 axis = vcross(vec3{ 0.0f, 0.0f, 1.0f }, sun).normalized();
            return rotate_axis_angle(sun, axis, sun_offset);
        }
    }
    bool keyed(bool en, int key, int mode, const char* id)
    {
        if (!en)
            return false;
        if (key <= 0)
            return true;
        return Menu::IsMenuKeyActive(id, key, mode);
    }
    vec3 sky_ambient(float t)
    {
        static const float times[] = {
            0.0f, k_sunrise - 2.0f * k_hour, k_sunrise - k_hour, k_sunrise - k_hour * 0.5f,
            k_sunrise, k_sunrise + k_rise_set, k_sunset - k_rise_set, k_sunset,
            k_sunset + k_hour / 3.0f, k_day
        };
        static const vec3 colors[] = {
            { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 0.07f, 0.07f, 0.1f }, { 0.2f, 0.15f, 0.01f },
            { 0.2f, 0.15f, 0.01f }, { 1.0f, 1.0f, 1.0f }, { 1.0f, 1.0f, 1.0f }, { 0.4f, 0.2f, 0.05f },
            { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }
        };
        return spline(t, times, colors, 10);
    }
    vec3 sky_ambient2(float t)
    {
        static const float times[] = {
            0.0f, k_sunrise - 3.0f * k_hour, k_sunrise - 2.0f * k_hour, k_sunrise - k_hour * 0.5f,
            k_sunrise, k_sunrise + k_rise_set, k_sunset - k_rise_set, k_sunset,
            k_sunset + k_hour / 3.0f, k_sunset + 2.0f * k_hour, k_sunset + 3.0f * k_hour, k_day
        };
        static const vec3 colors[] = {
            { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 0.21f, 0.21f, 0.28f }, { 0.4f, 0.3f, 0.3f },
            { 0.3f, 0.2f, 0.3f }, { 1.0f, 1.0f, 1.0f }, { 1.0f, 1.0f, 1.0f }, { 0.4f, 0.3f, 0.2f },
            { 0.3f, 0.2f, 0.3f }, { 0.3f, 0.2f, 0.3f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }
        };
        return spline(t, times, colors, 12);
    }
    vec3 light_color_for_time(float t)
    {
        const vec3 day{ 0.75f, 0.75f, 0.75f };
        static const float times[] = {
            0.0f, k_sunrise - k_hour, k_sunrise, k_sunrise + k_rise_set * 0.25f,
            k_sunrise + k_rise_set, k_sunset - k_rise_set, k_sunset - k_rise_set * 0.5f,
            k_sunset, k_sunset + k_hour * 0.5f, k_day
        };
        static const vec3 colors[] = {
            { 0.2f, 0.2f, 0.2f }, { 0.1f, 0.1f, 0.1f }, { 0.0f, 0.0f, 0.0f }, { 0.6f, 0.6f, 0.0f },
            day, day, { 0.1f, 0.1f, 0.075f }, { 0.1f, 0.05f, 0.05f }, { 0.1f, 0.1f, 0.1f }, { 0.2f, 0.2f, 0.2f }
        };
        return spline(t, times, colors, 10);
    }
    void apply_clock_time(uintptr_t addr, float hours)
    {
        float seconds = hours * k_hour;
        float time_of_day = seconds - std::floor(seconds / k_day) * k_day;
        float source_angle = (time_of_day * 2.0f * k_pi) / k_day;
        float latitude = g_proc->read<float>(addr + Offsets::Lighting::GeographicLatitude);
        vec3 sun = true_sun_position(source_angle, seconds, latitude);
        vec3 moon = sun * -1.0f;
        bool use_sun = sun.y > -0.3f;
        vec3 light_direction = use_sun ? sun : moon;
        uint32_t source = use_sun ? 0u : 1u;
        g_proc->write<float>(addr + Offsets::Lighting::ClockTime, hours);
        g_proc->write<vec3>(addr + Offsets::Lighting::GradientTop, sky_ambient(time_of_day));
        g_proc->write<vec3>(addr + Offsets::Lighting::GradientBottom, sky_ambient2(time_of_day));
        g_proc->write<vec3>(addr + Offsets::Lighting::LightColor, light_color_for_time(time_of_day));
        g_proc->write<vec3>(addr + Offsets::Lighting::SunPosition, sun);
        g_proc->write<vec3>(addr + Offsets::Lighting::MoonPosition, moon);
        if (Offsets::Lighting::LightDirection)
            g_proc->write<vec3>(addr + Offsets::Lighting::LightDirection, light_direction);
        g_proc->write<uint32_t>(addr + Offsets::Lighting::Source, source);
    }
    lighting_backup capture_lighting(uintptr_t addr)
    {
        lighting_backup b{};
        b.address = addr;
        b.clock_time = g_proc->read<float>(addr + Offsets::Lighting::ClockTime);
        b.source = g_proc->read<uint32_t>(addr + Offsets::Lighting::Source);
        b.light_direction = Offsets::Lighting::LightDirection ? g_proc->read<vec3>(addr + Offsets::Lighting::LightDirection) : vec3{};
        b.light_color = g_proc->read<vec3>(addr + Offsets::Lighting::LightColor);
        b.sun_position = g_proc->read<vec3>(addr + Offsets::Lighting::SunPosition);
        b.moon_position = g_proc->read<vec3>(addr + Offsets::Lighting::MoonPosition);
        b.gradient_top = g_proc->read<vec3>(addr + Offsets::Lighting::GradientTop);
        b.gradient_bottom = g_proc->read<vec3>(addr + Offsets::Lighting::GradientBottom);
        b.ambient = g_proc->read<vec3>(addr + Offsets::Lighting::Ambient);
        b.outdoor_ambient = g_proc->read<vec3>(addr + Offsets::Lighting::OutdoorAmbient);
        b.color_shift_top = g_proc->read<vec3>(addr + Offsets::Lighting::ColorShift_Top);
        b.color_shift_bottom = g_proc->read<vec3>(addr + Offsets::Lighting::ColorShift_Bottom);
        b.fog_start = g_proc->read<float>(addr + Offsets::Lighting::FogStart);
        b.fog_end = g_proc->read<float>(addr + Offsets::Lighting::FogEnd);
        b.fog_color = g_proc->read<vec3>(addr + Offsets::Lighting::FogColor);
        b.exposure = g_proc->read<float>(addr + Offsets::Lighting::ExposureCompensation);
            b.brightness = g_proc->read<float>(addr + Offsets::Lighting::Brightness);
            b.shadows = g_proc->read<uint8_t>(addr + Offsets::Lighting::GlobalShadows);
          //  b.shadow_soft = Offsets::Lighting::ShadowSoftness ? g_proc->read<float>(addr + Offsets::Lighting::ShadowSoftness) : 0.0f;
            b.captured = true;
            return b;
        }
    terrain_backup capture_terrain(uintptr_t addr)
    {
        terrain_backup b{};
        b.address = addr;
            b.grass = g_proc->read<float>(addr + Offsets::Terrain::GrassLength);
            b.captured = true;
            return b;
        }
    void restore_clock_params(const lighting_backup& b)
    {
        if (!b.captured || !b.address)
            return;
        g_proc->write<float>(b.address + Offsets::Lighting::ClockTime, b.clock_time);
        g_proc->write<uint32_t>(b.address + Offsets::Lighting::Source, b.source);
        if (Offsets::Lighting::LightDirection)
            g_proc->write<vec3>(b.address + Offsets::Lighting::LightDirection, b.light_direction);
        g_proc->write<vec3>(b.address + Offsets::Lighting::LightColor, b.light_color);
        g_proc->write<vec3>(b.address + Offsets::Lighting::SunPosition, b.sun_position);
        g_proc->write<vec3>(b.address + Offsets::Lighting::MoonPosition, b.moon_position);
        g_proc->write<vec3>(b.address + Offsets::Lighting::GradientTop, b.gradient_top);
        g_proc->write<vec3>(b.address + Offsets::Lighting::GradientBottom, b.gradient_bottom);
    }
    void restore_ambient(const lighting_backup& b)
    {
        if (!b.captured || !b.address)
            return;
        g_proc->write<vec3>(b.address + Offsets::Lighting::Ambient, b.ambient);
        g_proc->write<vec3>(b.address + Offsets::Lighting::OutdoorAmbient, b.outdoor_ambient);
        g_proc->write<vec3>(b.address + Offsets::Lighting::ColorShift_Top, b.color_shift_top);
        g_proc->write<vec3>(b.address + Offsets::Lighting::ColorShift_Bottom, b.color_shift_bottom);
        g_proc->write<vec3>(b.address + Offsets::Lighting::GradientTop, b.gradient_top);
        g_proc->write<vec3>(b.address + Offsets::Lighting::GradientBottom, b.gradient_bottom);
        g_proc->write<float>(b.address + Offsets::Lighting::Brightness, b.brightness);
    }
    void force_lighting_dirty()
    {
        uintptr_t rv = s_cachedRenderView;
        uintptr_t ve = g_proc->read<uintptr_t>(g_proc->base() + Offsets::VisualEngine::Pointer);
        if (ve < 0x10000 || ve > 0x00007FFFFFFFFFFF)
            return;
        if (rv < 0x10000 || rv > 0x00007FFFFFFFFFFF ||
            g_proc->read<uintptr_t>(rv + Offsets::RenderView::VisualEngine) != ve)
        {
            rv = g_proc->read<uintptr_t>(ve + Offsets::VisualEngine::RenderView);
            if (rv < 0x10000 || rv > 0x00007FFFFFFFFFFF ||
                g_proc->read<uintptr_t>(rv + Offsets::RenderView::VisualEngine) != ve)
            {
                s_cachedRenderView = 0;
                return;
            }
            s_cachedRenderView = rv;
        }
        if (rv < 0x10000 || rv > 0x00007FFFFFFFFFFF)
            return;
        if (Offsets::RenderView::LightingValid)
            g_proc->write<bool>(rv + Offsets::RenderView::LightingValid, false);
        if (Offsets::RenderView::SkyValid)
            g_proc->write<bool>(rv + Offsets::RenderView::SkyValid, false);
    }
    bool resolve_lighting(bool any_active)
    {
        if (!g_proc || !g_proc->connected() || !g_ctx.datamodel)
        {
            reset_all();
            return false;
        }
        if (!s_lightingAddress || g_proc->read<uintptr_t>(s_lightingAddress + Offsets::Instance::Parent) != g_ctx.datamodel.addr)
        {
            reset_all();
            node l = g_ctx.datamodel.find_child_of_class("Lighting");
            if (!l)
                l = g_ctx.datamodel.find_child("Lighting");
            s_lightingAddress = l ? l.addr : 0;
        }
        if (!s_lightingAddress)
            return false;
        if (any_active && (!s_backup.captured || s_backup.address != s_lightingAddress))
            s_backup = capture_lighting(s_lightingAddress);
        return true;
    }
    bool resolve_terrain()
    {
        if (!s_terrainAddress || !g_ctx.workspace ||
            g_proc->read<uintptr_t>(s_terrainAddress + Offsets::Instance::Parent) != g_ctx.workspace.addr)
        {
            s_terrainAddress = 0;
            s_terrainBackup = {};
            s_grassActive = false;
            if (g_ctx.workspace)
            {
                node t = g_ctx.workspace.find_child_of_class("Terrain");
                if (!t)
                    t = g_ctx.workspace.find_child("Terrain");
                s_terrainAddress = t ? t.addr : 0;
            }
        }
        if (!s_terrainAddress)
            return false;
        if (!s_terrainBackup.captured || s_terrainBackup.address != s_terrainAddress)
            s_terrainBackup = capture_terrain(s_terrainAddress);
        return true;
    }
    void reset_all()
    {
        if (s_backup.captured && s_lightingAddress)
        {
            if (s_clockActive || s_nightActive) restore_clock_params(s_backup);
            if (s_ambientActive || s_fullbrightActive || s_nightActive)
                restore_ambient(s_backup);
            if (s_brightnessActive || s_fullbrightActive || s_nightActive)
                g_proc->write<float>(s_lightingAddress + Offsets::Lighting::Brightness, s_backup.brightness);
            if (s_shadowActive)
            {
                g_proc->write<uint8_t>(s_lightingAddress + Offsets::Lighting::GlobalShadows, s_backup.shadows);
              //  if (Offsets::Lighting::ShadowSoftness)
               //  g_proc->write<float>(s_lightingAddress + Offsets::Lighting::ShadowSoftness, s_backup.shadow_soft);
            }
            if (s_fogActive)
            {
                g_proc->write<float>(s_lightingAddress + Offsets::Lighting::FogStart, s_backup.fog_start);
                g_proc->write<float>(s_lightingAddress + Offsets::Lighting::FogEnd, s_backup.fog_end);
                g_proc->write<vec3>(s_lightingAddress + Offsets::Lighting::FogColor, s_backup.fog_color);
            }
            if (s_exposureActive)
            {
                g_proc->write<float>(s_lightingAddress + Offsets::Lighting::ExposureCompensation, s_backup.exposure);
            }
            force_lighting_dirty();
        }
        if (s_terrainBackup.captured && s_terrainAddress)
        {
            if (s_grassActive)
                g_proc->write<float>(s_terrainAddress + Offsets::Terrain::GrassLength, s_terrainBackup.grass);
        }
        s_lightingAddress = 0;
        s_backup = {};
        s_terrainAddress = 0;
        s_terrainBackup = {};
        s_clockActive = false;
        s_brightnessActive = false;
        s_ambientActive = false;
        s_fogActive = false;
        s_exposureActive = false;
        s_fullbrightActive = false;
        s_shadowActive = false;
        s_grassActive = false;
        s_nightActive = false;
        s_cachedRenderView = 0;
    }
}

namespace thenwefuckin::world::exposure
{
    void tick(bool on)
    {
        if (on)
        {
            g_proc->write<float>(env::s_lightingAddress + Offsets::Lighting::ExposureCompensation, settings::world_exposure_value);
            env::s_exposureActive = true;
        }
        else if (env::s_exposureActive)
        {
            g_proc->write<float>(env::s_lightingAddress + Offsets::Lighting::ExposureCompensation, env::s_backup.exposure);
            env::s_exposureActive = false;
        }
    }
}

namespace thenwefuckin::world::fog
{
    void tick(bool on)
    {
        if (on)
        {
            g_proc->write<float>(env::s_lightingAddress + Offsets::Lighting::FogStart, settings::world_fog_start);
            g_proc->write<float>(env::s_lightingAddress + Offsets::Lighting::FogEnd, settings::world_fog_end);
            env::vec3 fc{ settings::world_fog_color[0], settings::world_fog_color[1], settings::world_fog_color[2] };
            g_proc->write<env::vec3>(env::s_lightingAddress + Offsets::Lighting::FogColor, fc);
            env::s_fogActive = true;
        }
        else if (env::s_fogActive)
        {
            g_proc->write<float>(env::s_lightingAddress + Offsets::Lighting::FogStart, env::s_backup.fog_start);
            g_proc->write<float>(env::s_lightingAddress + Offsets::Lighting::FogEnd, env::s_backup.fog_end);
            g_proc->write<env::vec3>(env::s_lightingAddress + Offsets::Lighting::FogColor, env::s_backup.fog_color);
            env::s_fogActive = false;
        }
    }
}

#include <algorithm>
namespace thenwefuckin::world::fullbright
{
    void tick(bool on)
    {
        if (on)
        {
            const env::vec3 white{ 1.0f, 1.0f, 1.0f };
            g_proc->write<env::vec3>(env::s_lightingAddress + Offsets::Lighting::Ambient, white);
            g_proc->write<env::vec3>(env::s_lightingAddress + Offsets::Lighting::OutdoorAmbient, white);
            g_proc->write<float>(env::s_lightingAddress + Offsets::Lighting::Brightness, std::clamp(settings::fullbright_value, 1.0f, 5.0f));
            env::s_fullbrightActive = true;
        }
        else if (env::s_fullbrightActive)
        {
            env::restore_ambient(env::s_backup);
            env::s_fullbrightActive = false;
        }
    }
}

#include "../../../menu/core/gui/menu.h"
#include "../../../menu/overlay/settings.h"
#include "../../../utility/struct/world2screen.h"
#include "../../../utility/struct/offsets.h"
#include <algorithm>
#include <cctype>
#include <cmath>
#include <queue>
#include <vector>
namespace thenwefuckin::worldgeo
{
    namespace
    {
        std::vector<Box> g_boxes;
        std::vector<Box> g_next;
        std::queue<std::uintptr_t> g_q;
        std::uintptr_t g_ws = 0;
        std::size_t g_scanned = 0;
        bool g_scanning = false;
        bool g_terrainFound = false;
        std::chrono::steady_clock::time_point g_lastFull{};
        constexpr std::size_t kSliceNodes = 500;
        constexpr std::size_t kMaxScan = 250000;
        constexpr std::size_t kMaxQueue = 150000;
        constexpr std::size_t kMaxBoxes = 60000;
        bool want_parse()
        {
            bool show = settings::world_geo_enabled;
            if (show && settings::world_geo_key != 0)
                show = Menu::IsMenuKeyActive("##geo_key", settings::world_geo_key, settings::world_geo_key_mode);
            return show || settings::aim_visible_check;
        }
        bool want_show()
        {
            bool show = settings::world_geo_enabled;
            if (show && settings::world_geo_key != 0)
                show = Menu::IsMenuKeyActive("##geo_key", settings::world_geo_key, settings::world_geo_key_mode);
            return show;
        }
        bool is_part_class(const std::string& cls)
        {
            return cls == "Part" || cls == "MeshPart" || cls == "WedgePart" ||
                cls == "CornerWedgePart" || cls == "TrussPart" || cls == "SpawnLocation" ||
                cls == "Seat" || cls == "VehicleSeat" || cls == "UnionOperation" ||
                cls == "PartOperation" || cls == "FlagStand" || cls == "SkateboardPlatform";
        }
        bool finite3(const math::vec3& v)
        {
            return std::isfinite(v.x) && std::isfinite(v.y) && std::isfinite(v.z);
        }
        void full_parse()
        {
            if (!g_ctx.workspace || !g_proc || !g_proc->connected())
            {
                g_scanning = false;
                return;
            }
            if (!g_scanning || g_ctx.workspace.addr != g_ws)
            {
                while (!g_q.empty())
                    g_q.pop();
                g_next.clear();
                g_next.reserve(4096);
                g_q.push(g_ctx.workspace.addr);
                g_ws = g_ctx.workspace.addr;
                g_scanned = 0;
                g_scanning = true;
                g_terrainFound = false;
            }
            unsigned long long t0 = GetTickCount64();
            std::size_t n = 0;
            while (!g_q.empty() && g_scanned < kMaxScan && g_next.size() < kMaxBoxes)
            {
                if (n >= kSliceNodes)
                    break;
                if (n > 0 && GetTickCount64() - t0 >= 12)
                    break;
                node cur{ g_q.front() };
                g_q.pop();
                ++g_scanned;
                ++n;
                if (!cur)
                    continue;
                std::string cls = cur.class_name();
                if (cls == "Terrain")
                {
                    g_terrainFound = true;
                    continue;
                }
                if (is_part_class(cls))
                {
                    uintptr_t prim = g_proc->read<uintptr_t>(cur.addr + Offsets::BasePart::Primitive);
                    if (prim)
                    {
                        uint8_t flags = Offsets::Primitive::Flags ? g_proc->read<uint8_t>(prim + Offsets::Primitive::Flags) : 0xFF;
                        math::frame f{};
                        if (g_proc->read_buf(prim + Offsets::Primitive::Rotation, &f, sizeof(f)))
                        {
                            math::vec3 sz = g_proc->read<math::vec3>(prim + Offsets::Primitive::Size);
                            if (finite3(f.pos) && finite3(sz) &&
                                sz.x > 0.0f && sz.y > 0.0f && sz.z > 0.0f &&
                                sz.x < 2000.0f && sz.y < 2000.0f && sz.z < 2000.0f)
                            {
                                math::vec3 ax0{ f.rot[0], f.rot[3], f.rot[6] };
                                math::vec3 ax1{ f.rot[1], f.rot[4], f.rot[7] };
                                math::vec3 ax2{ f.rot[2], f.rot[5], f.rot[8] };
                                float l0 = ax0.length(), l1 = ax1.length(), l2 = ax2.length();
                                if (l0 > 0.001f && l1 > 0.001f && l2 > 0.001f && finite3(ax0) && finite3(ax1) && finite3(ax2))
                                {
                                    Box b{};
                                    b.c = f.pos;
                                    b.ax[0] = ax0 / l0;
                                    b.ax[1] = ax1 / l1;
                                    b.ax[2] = ax2 / l2;
                                    b.h[0] = sz.x * 0.5f;
                                    b.h[1] = sz.y * 0.5f;
                                    b.h[2] = sz.z * 0.5f;
                                    b.solid = (flags & Offsets::PrimitiveFlags::CanCollide) != 0;
                                    b.prim = prim;
                                    float longest = sz.x;
                                    if (sz.y > longest) longest = sz.y;
                                    if (sz.z > longest) longest = sz.z;
                                    float shortest = sz.x;
                                    if (sz.y < shortest) shortest = sz.y;
                                    if (sz.z < shortest) shortest = sz.z;
                                    if (cls == "Part" && Offsets::BasePart::Shape)
                                    {
                                        int shape = g_proc->read<int>(cur.addr + Offsets::BasePart::Shape);
                                        if (shape == 0)
                                            b.radius = longest * 0.5f;
                                    }
                                    else if (cls == "MeshPart" && longest > 0.0f && (longest - shortest) / longest < 0.05f)
                                    {
                                        std::string nm = cur.name();
                                        for (auto& ch : nm) ch = (char)tolower((unsigned char)ch);
                                        if (nm.find("ball") != std::string::npos ||
                                            nm.find("sphere") != std::string::npos ||
                                            nm.find("orb") != std::string::npos)
                                            b.radius = longest * 0.5f;
                                    }
                                    g_next.push_back(b);
                                }
                            }
                        }
                    }
                }
                if (cls == "Workspace" || cls == "Folder" || cls == "Model")
                {
                    for (auto& k : cur.children())
                    {
                        if (g_q.size() > kMaxQueue)
                            break;
                        g_q.push(k.addr);
                    }
                }
            }
            if (!g_q.empty() && g_scanned < kMaxScan && g_next.size() < kMaxBoxes)
                return;
            g_boxes.swap(g_next);
            g_scanning = false;
            g_lastFull = std::chrono::steady_clock::now();
        }
        bool seg_hits_box(const math::vec3& from, const math::vec3& dir, float len, const Box& b)
        {
            math::vec3 p{ from.x - b.c.x, from.y - b.c.y, from.z - b.c.z };
            float t0 = 0.0f;
            float t1 = len;
            for (int i = 0; i < 3; ++i)
            {
                float e = b.ax[i].x * p.x + b.ax[i].y * p.y + b.ax[i].z * p.z;
                float f = b.ax[i].x * dir.x + b.ax[i].y * dir.y + b.ax[i].z * dir.z;
                float h = b.h[i];
                if (fabsf(f) < 1e-9f)
                {
                    if (e < -h - 1e-4f || e > h + 1e-4f)
                        return false;
                    continue;
                }
                float ta = (-h - e) / f;
                float tb = (h - e) / f;
                if (ta > tb) { float t = ta; ta = tb; tb = t; }
                if (ta > t0) t0 = ta;
                if (tb < t1) t1 = tb;
                if (t0 > t1)
                    return false;
            }
            return t0 < len - 1.0f && t1 > 1.5f;
        }
    }
    void clear()
    {
        g_boxes.clear();
        g_next.clear();
        while (!g_q.empty())
            g_q.pop();
        g_ws = 0;
        g_scanned = 0;
        g_scanning = false;
        g_terrainFound = false;
        g_lastFull = std::chrono::steady_clock::time_point{};
    }
    const std::vector<Box>& boxes()
    {
        return g_boxes;
    }
    bool terrain_found()
    {
        return g_terrainFound;
    }
    bool visible(const math::vec3& from, const math::vec3& to)
    {
        math::vec3 d{ to.x - from.x, to.y - from.y, to.z - from.z };
        float len = d.length();
        if (len < 1e-6f)
            return true;
        if (!finite3(from) || !finite3(to))
            return true;
        math::vec3 dir = d / len;
        for (auto& b : g_boxes)
        {
            if (!b.solid || !b.prim)
                continue;
            math::vec3 to_c{ b.c.x - from.x, b.c.y - from.y, b.c.z - from.z };
            float along = to_c.x * dir.x + to_c.y * dir.y + to_c.z * dir.z;
            if (along < -2.0f || along > len + 2.0f)
                continue;
            float cl = along < 0.0f ? 0.0f : (along > len ? len : along);
            float cx = from.x + dir.x * cl;
            float cy = from.y + dir.y * cl;
            float cz = from.z + dir.z * cl;
            float dx = b.c.x - cx, dy = b.c.y - cy, dz = b.c.z - cz;
            float bound = sqrtf(b.h[0] * b.h[0] + b.h[1] * b.h[1] + b.h[2] * b.h[2]) + 0.5f;
            if (dx * dx + dy * dy + dz * dz > bound * bound)
                continue;
            math::vec3 live_c = g_proc->read<math::vec3>(b.prim + Offsets::Primitive::Position);
            if (live_c.x == 0.0f && live_c.y == 0.0f && live_c.z == 0.0f)
                continue;
            if (!finite3(live_c))
                continue;
            Box live = b;
            live.c = live_c;
            if (seg_hits_box(from, dir, len, live))
                return false;
        }
        return true;
    }
    void tick(ImDrawList* dl, int w, int h)
    {
        if (!dl)
            return;
        if (!g_proc || !g_proc->connected() || !g_ctx.workspace)
            return;
        if (!want_parse())
            return;
        if (g_scanning)
        {
            full_parse();
        }
        else if (g_lastFull == std::chrono::steady_clock::time_point{} ||
            std::chrono::duration_cast<std::chrono::milliseconds>(
                std::chrono::steady_clock::now() - g_lastFull).count() >= 2500)
        {
            full_parse();
        }
        if (!want_show() || !g_ctx.camera)
            return;

        math::view_matrix view = thenwefuckin::visual::wcache::viewValid
            ? thenwefuckin::visual::wcache::view
            : math::view_matrix{};
        if (!thenwefuckin::visual::wcache::viewValid && !world::fetch_view(view))
            return;
        math::vec3 camPos = g_proc->read<math::vec3>(g_ctx.camera.addr + Offsets::Camera::Position);
        if (camPos.x == 0.0f && camPos.y == 0.0f && camPos.z == 0.0f)
            return;
        math::vec3 camRight{ 1.0f, 0.0f, 0.0f };
        {
            math::frame cf = g_proc->read<math::frame>(g_ctx.camera.addr + Offsets::Camera::Rotation);
            math::vec3 r{ cf.rot[0], cf.rot[3], cf.rot[6] };
            if (r.length() > 0.000001f)
                camRight = r.normalized();
        }
        float fw = static_cast<float>(w);
        float fh = static_cast<float>(h);
        const ImU32 col = IM_COL32(160, 160, 160, 255);
        std::size_t drawn = 0;
        constexpr std::size_t kMaxDraw = 400;
        constexpr float kMaxDrawDist = 600.0f;
        for (auto& b : g_boxes)
        {
            if (drawn >= kMaxDraw)
                break;
            math::vec3 dc{ b.c.x - camPos.x, b.c.y - camPos.y, b.c.z - camPos.z };
            float br = sqrtf(b.h[0] * b.h[0] + b.h[1] * b.h[1] + b.h[2] * b.h[2]);
            if (dc.length() - br > kMaxDrawDist)
                continue;
            if (b.radius > 0.0f)
            {
                math::vec2 cc{};
                if (!projection::to_screen(b.c, view, fw, fh, cc))
                    continue;
                if (cc.x < -12.0f || cc.x > fw + 12.0f || cc.y < -12.0f || cc.y > fh + 12.0f)
                    continue;
                math::vec3 ep{
                    b.c.x + camRight.x * b.radius,
                    b.c.y + camRight.y * b.radius,
                    b.c.z + camRight.z * b.radius
                };
                math::vec2 ep2d{};
                if (!projection::to_screen(ep, view, fw, fh, ep2d))
                    continue;
                float rr = (ep2d - cc).length();
                if (rr < 2.0f || rr > 4000.0f)
                    continue;
                dl->AddCircle(ImVec2(cc.x, cc.y), rr, col, 40);
                ++drawn;
                continue;
            }
            math::vec3 corners[8];
            int ci = 0;
            for (int sx = -1; sx <= 1; sx += 2)
                for (int sy = -1; sy <= 1; sy += 2)
                    for (int sz = -1; sz <= 1; sz += 2)
                    {
                        if (ci >= 8) break;
                        corners[ci] = math::vec3{
                            b.c.x + b.ax[0].x * (sx * b.h[0]) + b.ax[1].x * (sy * b.h[1]) + b.ax[2].x * (sz * b.h[2]),
                            b.c.y + b.ax[0].y * (sx * b.h[0]) + b.ax[1].y * (sy * b.h[1]) + b.ax[2].y * (sz * b.h[2]),
                            b.c.z + b.ax[0].z * (sx * b.h[0]) + b.ax[1].z * (sy * b.h[1]) + b.ax[2].z * (sz * b.h[2])
                        };
                        ++ci;
                    }
            math::vec2 sp[8];
            bool ok[8]{};
            int okCount = 0;
            for (int k = 0; k < 8; ++k)
            {
                if (projection::to_screen(corners[k], view, fw, fh, sp[k]))
                {
                    ok[k] = true;
                    ++okCount;
                }
            }
            if (okCount < 2)
                continue;
            constexpr int edges[12][2] = {
                {0,1},{0,2},{1,3},{2,3},
                {4,5},{4,6},{5,7},{6,7},
                {0,4},{1,5},{2,6},{3,7}
            };
            for (auto& e : edges)
            {
                if (!ok[e[0]] || !ok[e[1]])
                    continue;
                dl->AddLine(ImVec2(sp[e[0]].x, sp[e[0]].y), ImVec2(sp[e[1]].x, sp[e[1]].y), col, 1.0f);
            }
            ++drawn;
        }
    }
}

#include <algorithm>
namespace thenwefuckin::world::grass
{
    void tick(bool on)
    {
        if (on && env::s_terrainAddress)
        {
            g_proc->write<float>(env::s_terrainAddress + Offsets::Terrain::GrassLength,
                std::clamp(settings::grass_value, 0.0f, 3.0f));
            env::s_grassActive = true;
        }
        else if (env::s_grassActive)
        {
            if (env::s_terrainBackup.captured && env::s_terrainBackup.address == env::s_terrainAddress)
                g_proc->write<float>(env::s_terrainAddress + Offsets::Terrain::GrassLength, env::s_terrainBackup.grass);
            env::s_grassActive = false;
        }
    }
}

#include "../../../menu/core/gui/menu.h"
#include "../../../menu/resources/font.h"
#include "../../../utility/struct/world2screen.h"
#include <cstdio>
namespace thenwefuckin::keycards
{
    void clear()
    {
        world::clear_entries();
    }
    void tick(ImDrawList* dl, int w, int h)
    {
        bool want = settings::world_keycards_enabled;
        if (want && settings::world_keycards_key != 0)
            want = Menu::IsMenuKeyActive("##keycards_key", settings::world_keycards_key, settings::world_keycards_key_mode);
        if (!dl || !want)
            return;
        if (!g_proc || !g_proc->connected() || !g_ctx.workspace)
            return;
        world::refresh_entries();
        if (world::g_entries.empty())
            return;

        math::view_matrix view = thenwefuckin::visual::wcache::viewValid
            ? thenwefuckin::visual::wcache::view
            : math::view_matrix{};
        if (!thenwefuckin::visual::wcache::viewValid && !world::fetch_view(view))
            return;
        ImFont* font = g_verdanaFont ? g_verdanaFont : ImGui::GetFont();
        float fw = static_cast<float>(w);
        float fh = static_cast<float>(h);
        char buf[32];
        for (auto& e : world::g_entries)
        {
            if (!e.keycard)
                continue;
            if (e.idx < 0 || e.idx > 4 || !settings::world_keycards_sel[e.idx])
                continue;
            math::vec2 s{};
            if (!projection::to_screen(e.pos, view, fw, fh, s))
                continue;
            if (s.x < -12.0f || s.x > fw + 12.0f || s.y < -12.0f || s.y > fh + 12.0f)
                continue;
            float* col = settings::world_keycards_color[e.idx];
            ImU32 dc = ImGui::ColorConvertFloat4ToU32(ImVec4(col[0], col[1], col[2], 1.0f));
            bool n = settings::world_keycards_name[e.idx];
            bool d = settings::world_keycards_dist[e.idx];
            if (!n && !d)
                continue;
            float meters = e.dist * 0.28f;
            if (meters < 10.0f)
                snprintf(buf, sizeof(buf), "%.1fm", (double)meters);
            else
                snprintf(buf, sizeof(buf), "%.0fm", (double)meters);
            if (n && d)
            {
                ImVec2 tsD = font->CalcTextSizeA(13.0f, FLT_MAX, 0.0f, buf);
                ImVec2 tsN = font->CalcTextSizeA(13.0f, FLT_MAX, 0.0f, e.name.c_str());
                world::draw_text(dl, font, s.x - tsN.x * 0.5f, s.y - tsN.y - tsD.y - 3.0f, IM_COL32(255, 255, 255, 255), e.name.c_str());
                world::draw_text(dl, font, s.x - tsD.x * 0.5f, s.y - tsD.y - 1.0f, dc, buf);
            }
            else if (d)
            {
                ImVec2 tsD = font->CalcTextSizeA(13.0f, FLT_MAX, 0.0f, buf);
                world::draw_text(dl, font, s.x - tsD.x * 0.5f, s.y - tsD.y - 1.0f, dc, buf);
            }
            else
            {
                ImVec2 tsN = font->CalcTextSizeA(13.0f, FLT_MAX, 0.0f, e.name.c_str());
                world::draw_text(dl, font, s.x - tsN.x * 0.5f, s.y - tsN.y - 1.0f, IM_COL32(255, 255, 255, 255), e.name.c_str());
            }
        }
    }
}

#include <algorithm>
namespace thenwefuckin::world::night
{
    void tick(bool on)
    {
        if (on)
        {
            env::apply_clock_time(env::s_lightingAddress, 0.0f);
            const float l = std::clamp(settings::night_level, 0.0f, 1.0f);
            const env::vec3 dark{ 0.07f * l, 0.07f * l, 0.11f * l };
            g_proc->write<env::vec3>(env::s_lightingAddress + Offsets::Lighting::Ambient, dark);
            g_proc->write<env::vec3>(env::s_lightingAddress + Offsets::Lighting::OutdoorAmbient, dark);
            g_proc->write<float>(env::s_lightingAddress + Offsets::Lighting::Brightness, 1.0f);
            env::s_nightActive = true;
        }
        else if (env::s_nightActive)
        {
            env::restore_clock_params(env::s_backup);
            env::restore_ambient(env::s_backup);
            env::s_nightActive = false;
        }
    }
}

#include "../../../menu/core/gui/menu.h"
#include "../../../menu/resources/font.h"
#include "../../../utility/struct/world2screen.h"
#include <cstdio>
namespace thenwefuckin::ore
{
    void clear()
    {
        world::clear_entries();
    }
    void tick(ImDrawList* dl, int w, int h)
    {
        bool want = settings::world_ore_enabled;
        if (want && settings::world_ore_key != 0)
            want = Menu::IsMenuKeyActive("##ore_key", settings::world_ore_key, settings::world_ore_key_mode);
        if (!dl || !want)
            return;
        if (!g_proc || !g_proc->connected() || !g_ctx.workspace)
            return;
        world::refresh_entries();
        if (world::g_entries.empty())
            return;

        math::view_matrix view = thenwefuckin::visual::wcache::viewValid
            ? thenwefuckin::visual::wcache::view
            : math::view_matrix{};
        if (!thenwefuckin::visual::wcache::viewValid && !world::fetch_view(view))
            return;
        ImFont* font = g_verdanaFont ? g_verdanaFont : ImGui::GetFont();
        float fw = static_cast<float>(w);
        float fh = static_cast<float>(h);
        char buf[32];
        for (auto& e : world::g_entries)
        {
            if (e.plant || e.bots || e.animal || e.tool || e.crate || e.keycard)
                continue;
            bool on = (e.idx == 0) ? settings::world_ore_stone
                : (e.idx == 1) ? settings::world_ore_phosphate
                : settings::world_ore_metal;
            if (!on)
                continue;
            math::vec2 s{};
            if (!projection::to_screen(e.pos, view, fw, fh, s))
                continue;
            if (s.x < -12.0f || s.x > fw + 12.0f || s.y < -12.0f || s.y > fh + 12.0f)
                continue;
            float* col = (e.idx == 0) ? settings::world_ore_stone_color
                : (e.idx == 1) ? settings::world_ore_phosphate_color
                : settings::world_ore_metal_color;
            ImU32 dc = ImGui::ColorConvertFloat4ToU32(ImVec4(col[0], col[1], col[2], 1.0f));
            bool n = settings::world_ore_name[e.idx];
            bool d = settings::world_ore_dist[e.idx];
            if (!n && !d)
                continue;
            float meters = e.dist * 0.28f;
            if (meters < 10.0f)
                snprintf(buf, sizeof(buf), "%.1fm", (double)meters);
            else
                snprintf(buf, sizeof(buf), "%.0fm", (double)meters);
            if (n && d)
            {
                ImVec2 tsD = font->CalcTextSizeA(13.0f, FLT_MAX, 0.0f, buf);
                ImVec2 tsN = font->CalcTextSizeA(13.0f, FLT_MAX, 0.0f, e.name.c_str());
                world::draw_text(dl, font, s.x - tsN.x * 0.5f, s.y - tsN.y - tsD.y - 3.0f, IM_COL32(255, 255, 255, 255), e.name.c_str());
                world::draw_text(dl, font, s.x - tsD.x * 0.5f, s.y - tsD.y - 1.0f, dc, buf);
            }
            else if (d)
            {
                ImVec2 tsD = font->CalcTextSizeA(13.0f, FLT_MAX, 0.0f, buf);
                world::draw_text(dl, font, s.x - tsD.x * 0.5f, s.y - tsD.y - 1.0f, dc, buf);
            }
            else
            {
                ImVec2 tsN = font->CalcTextSizeA(13.0f, FLT_MAX, 0.0f, e.name.c_str());
                world::draw_text(dl, font, s.x - tsN.x * 0.5f, s.y - tsN.y - 1.0f, IM_COL32(255, 255, 255, 255), e.name.c_str());
            }
        }
    }
}

#include "../../../menu/core/gui/menu.h"
#include "../../../menu/resources/font.h"
#include "../../../utility/struct/world2screen.h"
#include <cstdio>
namespace thenwefuckin::plants
{
    void clear()
    {
        world::clear_entries();
    }
    void tick(ImDrawList* dl, int w, int h)
    {
        bool want = settings::world_plant_enabled;
        if (want && settings::world_plant_key != 0)
            want = Menu::IsMenuKeyActive("##plant_key", settings::world_plant_key, settings::world_plant_key_mode);
        if (!dl || !want)
            return;
        if (!g_proc || !g_proc->connected() || !g_ctx.workspace)
            return;
        world::refresh_entries();
        if (world::g_entries.empty())
            return;

        math::view_matrix view = thenwefuckin::visual::wcache::viewValid
            ? thenwefuckin::visual::wcache::view
            : math::view_matrix{};
        if (!thenwefuckin::visual::wcache::viewValid && !world::fetch_view(view))
            return;
        ImFont* font = g_verdanaFont ? g_verdanaFont : ImGui::GetFont();
        float fw = static_cast<float>(w);
        float fh = static_cast<float>(h);
        char buf[32];
        for (auto& e : world::g_entries)
        {
            if (!e.plant || e.bots || e.animal || e.tool || e.crate || e.keycard)
                continue;
            if (e.idx < 0 || e.idx > 6 || !settings::world_plant_sel[e.idx])
                continue;
            math::vec2 s{};
            if (!projection::to_screen(e.pos, view, fw, fh, s))
                continue;
            if (s.x < -12.0f || s.x > fw + 12.0f || s.y < -12.0f || s.y > fh + 12.0f)
                continue;
            float* col = settings::world_plant_color[e.idx];
            ImU32 dc = ImGui::ColorConvertFloat4ToU32(ImVec4(col[0], col[1], col[2], 1.0f));
            float meters = e.dist * 0.28f;
            if (meters < 10.0f)
                snprintf(buf, sizeof(buf), "%.1fm", (double)meters);
            else
                snprintf(buf, sizeof(buf), "%.0fm", (double)meters);
            bool n = settings::world_plant_name[e.idx];
            bool d = settings::world_plant_dist[e.idx];
            if (!n && !d)
                continue;
            if (n && d)
            {
                ImVec2 tsD = font->CalcTextSizeA(13.0f, FLT_MAX, 0.0f, buf);
                ImVec2 tsN = font->CalcTextSizeA(13.0f, FLT_MAX, 0.0f, e.name.c_str());
                world::draw_text(dl, font, s.x - tsN.x * 0.5f, s.y - tsN.y - tsD.y - 3.0f, IM_COL32(255, 255, 255, 255), e.name.c_str());
                world::draw_text(dl, font, s.x - tsD.x * 0.5f, s.y - tsD.y - 1.0f, dc, buf);
            }
            else if (d)
            {
                ImVec2 tsD = font->CalcTextSizeA(13.0f, FLT_MAX, 0.0f, buf);
                world::draw_text(dl, font, s.x - tsD.x * 0.5f, s.y - tsD.y - 1.0f, dc, buf);
            }
            else
            {
                ImVec2 tsN = font->CalcTextSizeA(13.0f, FLT_MAX, 0.0f, e.name.c_str());
                world::draw_text(dl, font, s.x - tsN.x * 0.5f, s.y - tsN.y - 1.0f, IM_COL32(255, 255, 255, 255), e.name.c_str());
            }
        }
    }
}

#include <algorithm>
namespace thenwefuckin::world::shadows
{
    void tick(bool on)
    {
        if (on)
        {
            g_proc->write<uint8_t>(env::s_lightingAddress + Offsets::Lighting::GlobalShadows, 0);
            if (Offsets::Lighting::ShadowSoftness)
                g_proc->write<float>(env::s_lightingAddress + Offsets::Lighting::ShadowSoftness,
                    std::clamp(settings::shadow_softness, 0.0f, 1.0f));
            env::s_shadowActive = true;
        }
        else if (env::s_shadowActive)
        {
            g_proc->write<uint8_t>(env::s_lightingAddress + Offsets::Lighting::GlobalShadows, env::s_backup.shadows);
            if (Offsets::Lighting::ShadowSoftness)
                g_proc->write<float>(env::s_lightingAddress + Offsets::Lighting::ShadowSoftness, env::s_backup.shadow_soft);
            env::s_shadowActive = false;
        }
    }
}

namespace thenwefuckin::world::time
{
    void reset()
    {
        env::reset_all();
    }
    void run()
    {
        const bool nightOn = env::keyed(settings::night_enabled, settings::night_key, settings::night_key_mode, "##night_key");
        const bool timeOn = env::keyed(settings::time_enabled, settings::time_key, settings::time_key_mode, "##time_key") && !nightOn;
        const bool fogOn = env::keyed(settings::world_fog_enabled, settings::world_fog_key, settings::world_fog_key_mode, "##fog_key");
        const bool expOn = env::keyed(settings::world_exposure_enabled, settings::world_exposure_key, settings::world_exposure_key_mode, "##exposure_key");
        const bool fbOn = env::keyed(settings::fullbright_enabled, settings::fullbright_key, settings::fullbright_key_mode, "##fullbright_key") && !nightOn;
        const bool shadowOn = env::keyed(settings::noshadow_enabled, settings::noshadow_key, settings::noshadow_key_mode, "##noshadow_key");
        const bool ambOn = env::keyed(settings::ambient_enabled, settings::ambient_key, settings::ambient_key_mode, "##ambient_key") && !nightOn && !fbOn;
        const bool grassOn = env::keyed(settings::nograss_enabled, settings::nograss_key, settings::nograss_key_mode, "##nograss_key");
        const bool terrain_active = grassOn;
        const bool terrain_was_active = env::s_grassActive;
        const bool any_active = nightOn || timeOn || fogOn || expOn || fbOn || shadowOn || ambOn
            || terrain_active;
        const bool any_was_active = env::s_nightActive || env::s_clockActive || env::s_fogActive || env::s_exposureActive
            || env::s_fullbrightActive || env::s_shadowActive || env::s_ambientActive || terrain_was_active;
        if (!any_active && !any_was_active)
            return;
        if (!env::resolve_lighting(any_active))
            return;
        night::tick(nightOn);
        clock::tick(timeOn);
        fog::tick(fogOn);
        exposure::tick(expOn);
        fullbright::tick(fbOn);
        ambient::tick(ambOn);
        shadows::tick(shadowOn);
        if (terrain_active)
            env::resolve_terrain();
        grass::tick(grassOn);
        if (!any_active && env::s_backup.captured && env::s_backup.address == env::s_lightingAddress)
            env::s_backup = {};
        if (any_active || any_was_active)
            env::force_lighting_dirty();
    }
}

#include "../../../menu/core/gui/menu.h"
#include "../../../menu/resources/font.h"
#include "../../../utility/struct/world2screen.h"
#include <cstdio>
namespace thenwefuckin::tools
{
    void clear()
    {
        world::clear_entries();
    }
    void tick(ImDrawList* dl, int w, int h)
    {
        bool want = settings::world_tools_enabled;
        if (want && settings::world_tools_key != 0)
            want = Menu::IsMenuKeyActive("##tools_key", settings::world_tools_key, settings::world_tools_key_mode);
        if (!dl || !want)
            return;
        if (!g_proc || !g_proc->connected() || !g_ctx.workspace)
            return;
        world::refresh_entries();
        if (world::g_entries.empty())
            return;

        math::view_matrix view = thenwefuckin::visual::wcache::viewValid
            ? thenwefuckin::visual::wcache::view
            : math::view_matrix{};
        if (!thenwefuckin::visual::wcache::viewValid && !world::fetch_view(view))
            return;
        ImFont* font = g_verdanaFont ? g_verdanaFont : ImGui::GetFont();
        float fw = static_cast<float>(w);
        float fh = static_cast<float>(h);
        char buf[32];
        for (auto& e : world::g_entries)
        {
            if (!e.tool)
                continue;
            if (e.idx < 0 || e.idx > 6 || !settings::world_tools_sel[e.idx])
                continue;
            math::vec2 s{};
            if (!projection::to_screen(e.pos, view, fw, fh, s))
                continue;
            if (s.x < -12.0f || s.x > fw + 12.0f || s.y < -12.0f || s.y > fh + 12.0f)
                continue;
            float* col = settings::world_tools_color[e.idx];
            ImU32 dc = ImGui::ColorConvertFloat4ToU32(ImVec4(col[0], col[1], col[2], 1.0f));
            bool n = settings::world_tools_name[e.idx];
            bool d = settings::world_tools_dist[e.idx];
            if (!n && !d)
                continue;
            float meters = e.dist * 0.28f;
            if (meters < 10.0f)
                snprintf(buf, sizeof(buf), "%.1fm", (double)meters);
            else
                snprintf(buf, sizeof(buf), "%.0fm", (double)meters);
            if (n && d)
            {
                ImVec2 tsD = font->CalcTextSizeA(13.0f, FLT_MAX, 0.0f, buf);
                ImVec2 tsN = font->CalcTextSizeA(13.0f, FLT_MAX, 0.0f, e.name.c_str());
                world::draw_text(dl, font, s.x - tsN.x * 0.5f, s.y - tsN.y - tsD.y - 3.0f, IM_COL32(255, 255, 255, 255), e.name.c_str());
                world::draw_text(dl, font, s.x - tsD.x * 0.5f, s.y - tsD.y - 1.0f, dc, buf);
            }
            else if (d)
            {
                ImVec2 tsD = font->CalcTextSizeA(13.0f, FLT_MAX, 0.0f, buf);
                world::draw_text(dl, font, s.x - tsD.x * 0.5f, s.y - tsD.y - 1.0f, dc, buf);
            }
            else
            {
                ImVec2 tsN = font->CalcTextSizeA(13.0f, FLT_MAX, 0.0f, e.name.c_str());
                world::draw_text(dl, font, s.x - tsN.x * 0.5f, s.y - tsN.y - 1.0f, IM_COL32(255, 255, 255, 255), e.name.c_str());
            }
        }
    }
}

#include "../../../utility/cache/cache.h"
#include "../../../menu/overlay/settings.h"
#include "../../../menu/resources/font.h"
#include <vector>
#include <chrono>
#include <algorithm>
#include <cmath>
#include <string>
#include <cstdio>
#include <cfloat>
#include <cstring>
#include <cctype>
#include <algorithm>
#include <array>
#include <cstdint>
#include <unordered_set>
#include <utility>
#include <limits>
#include <memory>
#include <mutex>
#include <unordered_map>
#include "../../../utility/struct/world2screen.h"
#include "../../../menu/core/overlay/overlay.h"
#include "../../../utility/logger/logger.h"

namespace thenwefuckin::visual::box
{
    void draw_world(ImDrawList* dl, float x0, float y0, float x1, float y1, ImU32 col, bool outline = true);
}
// Interface from skeleton.h
namespace thenwefuckin::visual::skeleton
{
    struct link
    {
        math::vec2 a{};
        math::vec2 b{};
    };
    struct output
    {
        link items[24]{};
        int count = 0;
        void push(const math::vec2& a, const math::vec2& b)
        {
            if (count < 24)
                items[count++] = link{ a, b };
        }
        void clear() { count = 0; }
    };
    struct pose_r6
    {
        math::vec3 head{};
        math::vec3 torso{};
        math::vec3 arm_l{};
        math::vec3 arm_r{};
        math::vec3 leg_l{};
        math::vec3 leg_r{};
        math::vec3 arm_l_top{}, arm_l_bottom{}, arm_r_top{}, arm_r_bottom{};
        math::vec3 leg_l_top{}, leg_l_bottom{}, leg_r_top{}, leg_r_bottom{};
        bool has_arm_l_points = false, has_arm_r_points = false;
        bool has_leg_l_points = false, has_leg_r_points = false;
        math::frame torsoFrame{};
        bool has_torsoFrame = false;
        bool has_arm_l = false;
        bool has_arm_r = false;
        bool has_leg_l = false;
        bool has_leg_r = false;
    };
    struct pose_r15
    {
        math::vec3 head{};
        math::vec3 upper{};
        math::vec3 lower{};
        math::vec3 l_upArm{};
        math::vec3 r_upArm{};
        math::vec3 l_lowArm{};
        math::vec3 r_lowArm{};
        math::vec3 hand_l{};
        math::vec3 hand_r{};
        math::vec3 l_upLeg{};
        math::vec3 r_upLeg{};
        math::vec3 l_lowLeg{};
        math::vec3 r_lowLeg{};
        math::vec3 foot_l{};
        math::vec3 foot_r{};
        math::vec3 elbow_l{};
        math::vec3 elbow_r{};
        math::vec3 knee_l{};
        math::vec3 knee_r{};
        bool has_lower = false;
    };
    bool project_pair(
        const math::vec3& wa,
        const math::vec3& wb,
        const math::view_matrix& view,
        float screen_w,
        float screen_h,
        math::vec2& sa,
        math::vec2& sb);
    output build_r6(
        const pose_r6& p,
        const math::view_matrix& view,
        float screen_w,
        float screen_h);
    output build_r15(
        const pose_r15& p,
        const math::view_matrix& view,
        float screen_w,
        float screen_h);
}
// health:: draw_bar/draw declared in visual.h
// Interface from name.h
namespace thenwefuckin::visual::name
{
    void draw(ImDrawList* dl, const data::rect& rc, const std::string& str);
}
// Interface from oof.h
namespace thenwefuckin::visual::oof
{
    void draw(ImDrawList* dl, const math::vec3& worldPos, const math::view_matrix& view, int screenW, int screenH, ImU32 col, bool outline, ImU32 outlineCol, float size, float radius);
}
// Interface from tracer.h
namespace thenwefuckin::visual::tracer
{
    void draw(ImDrawList* dl, float x0, float y0, float x1, float y1, ImU32 col, bool outline, ImU32 outlineCol, float thickness, int screenW, int screenH, int origin = 0);
}
// Interface from avatars.h
struct ID3D11ShaderResourceView;
namespace thenwefuckin::visual::players::avatars
{
    ID3D11ShaderResourceView* avatar_for(long long userId);
    void clear();
}

namespace thenwefuckin::visual::box
{
    void draw(ImDrawList* dl, float x0, float y0, float x1, float y1, ImU32 col, bool outline, ImU32 outlineCol)
    {
        if (!dl) return;
        if (outline) {
            dl->AddRect(ImVec2(x0 - 1.0f, y0 - 1.0f), ImVec2(x1 + 1.0f, y1 + 1.0f), outlineCol, 0.0f, 0, 1.0f);
            dl->AddRect(ImVec2(x0, y0), ImVec2(x1, y1), col, 0.0f, 0, 1.0f);
            dl->AddRect(ImVec2(x0 + 1.0f, y0 + 1.0f), ImVec2(x1 - 1.0f, y1 - 1.0f), outlineCol, 0.0f, 0, 1.0f);
        }
        else {
            dl->AddRect(ImVec2(x0, y0), ImVec2(x1, y1), col, 0.0f, 0, 1.0f);
        }
    }
    void draw_corner(ImDrawList* dl, float x0, float y0, float x1, float y1, ImU32 col, bool outline, ImU32 outlineCol)
    {
        if (!dl) return;
        x0 = std::floor(x0);
        y0 = std::floor(y0);
        x1 = std::floor(x1);
        y1 = std::floor(y1);
        float w = x1 - x0;
        float h = y1 - y0;
        if (w < 4.0f || h < 4.0f) return;
        float lineW = std::floor(w * thenwefuckin::visual::esp_style.box_corner_length);
        float lineH = std::floor(h * thenwefuckin::visual::esp_style.box_corner_length);
        if (lineW < 3.0f) lineW = 3.0f;
        if (lineH < 3.0f) lineH = 3.0f;
        if (lineW > w * 0.45f) lineW = std::floor(w * 0.45f);
        if (lineH > h * 0.45f) lineH = std::floor(h * 0.45f);
        // Draw corner glow after computing the exact same gradient sample used
        // by the visible corner segments, with rounded caps at their ends.
        if (thenwefuckin::visual::esp_style.corner_glow) {
            const auto& es = thenwefuckin::visual::esp_style;
            const ImVec4 c0 = ImGui::ColorConvertU32ToFloat4(col);
            const ImVec4 c1(es.corner_gradient_end[0], es.corner_gradient_end[1],
                es.corner_gradient_end[2], es.corner_gradient_end[3]);
            auto sampleGlow = [&](float px, float py) -> ImU32 {
                if (!es.corner_gradient) return col;
                const float rad = es.box_gradient_angle * (3.14159265359f / 180.0f);
                const float hw = (std::max)(1.0f, w * 0.5f), hh = (std::max)(1.0f, h * 0.5f);
                float v = std::clamp(0.5f + 0.5f * (((px - (x0 + x1) * 0.5f) / hw) * cosf(rad) +
                    ((py - (y0 + y1) * 0.5f) / hh) * sinf(rad)), 0.0f, 1.0f);
                if (es.box_gradient_animated) {
                    float t = fmodf(v + (float)ImGui::GetTime() * std::clamp(es.box_gradient_speed, .1f, 6.f) * .30f, 2.0f);
                    v = t > 1.0f ? 2.0f - t : t;
                }
                return ImGui::ColorConvertFloat4ToU32(ImVec4(c0.x + (c1.x - c0.x) * v,
                    c0.y + (c1.y - c0.y) * v, c0.z + (c1.z - c0.z) * v, c0.w + (c1.w - c0.w) * v));
                };
            auto softSeg = [&](ImVec2 a, ImVec2 b) {
                const int steps = (std::max)(2, (int)(hypotf(b.x - a.x, b.y - a.y) / 10.0f));
                for (int layer = 4; layer >= 1; --layer) {
                    const float width = 1.0f + es.corner_glow_size * layer * .65f;
                    const float fade = (5.0f - layer) * .025f;
                    for (int j = 0; j < steps; ++j) {
                        ImVec2 p(a.x + (b.x - a.x) * j / steps, a.y + (b.y - a.y) * j / steps);
                        ImVec2 q(a.x + (b.x - a.x) * (j + 1) / steps, a.y + (b.y - a.y) * (j + 1) / steps);
                        ImVec4 c = ImGui::ColorConvertU32ToFloat4(sampleGlow((p.x + q.x) * .5f, (p.y + q.y) * .5f));
                        c.w *= fade;
                        dl->AddLine(p, q, ImGui::ColorConvertFloat4ToU32(c), width);
                    }
                    for (ImVec2 p : {a, b}) {
                        ImVec4 c = ImGui::ColorConvertU32ToFloat4(sampleGlow(p.x, p.y)); c.w *= fade;
                        dl->AddCircleFilled(p, width * .5f, ImGui::ColorConvertFloat4ToU32(c), 12);
                    }
                }
                };
            softSeg(ImVec2(x0, y0), ImVec2(x0 + lineW, y0));
            softSeg(ImVec2(x0, y0), ImVec2(x0, y0 + lineH));
            softSeg(ImVec2(x1 - lineW, y0), ImVec2(x1, y0));
            softSeg(ImVec2(x1, y0), ImVec2(x1, y0 + lineH));
            softSeg(ImVec2(x0, y1), ImVec2(x0 + lineW, y1));
            softSeg(ImVec2(x0, y1 - lineH), ImVec2(x0, y1));
            softSeg(ImVec2(x1 - lineW, y1), ImVec2(x1, y1));
            softSeg(ImVec2(x1, y1 - lineH), ImVec2(x1, y1));
        }
        if (outline) {
            dl->AddRectFilled(ImVec2(x0 - 1.0f, y0 - 1.0f), ImVec2(x0 + lineW + 1.0f, y0 + 2.0f), outlineCol);
            dl->AddRectFilled(ImVec2(x0 - 1.0f, y0 - 1.0f), ImVec2(x0 + 2.0f, y0 + lineH + 1.0f), outlineCol);
            dl->AddRectFilled(ImVec2(x1 - lineW - 1.0f, y0 - 1.0f), ImVec2(x1 + 1.0f, y0 + 2.0f), outlineCol);
            dl->AddRectFilled(ImVec2(x1 - 2.0f, y0 - 1.0f), ImVec2(x1 + 1.0f, y0 + lineH + 1.0f), outlineCol);
            dl->AddRectFilled(ImVec2(x0 - 1.0f, y1 - 2.0f), ImVec2(x0 + lineW + 1.0f, y1 + 1.0f), outlineCol);
            dl->AddRectFilled(ImVec2(x0 - 1.0f, y1 - lineH - 1.0f), ImVec2(x0 + 2.0f, y1 + 1.0f), outlineCol);
            dl->AddRectFilled(ImVec2(x1 - lineW - 1.0f, y1 - 2.0f), ImVec2(x1 + 1.0f, y1 + 1.0f), outlineCol);
            dl->AddRectFilled(ImVec2(x1 - 2.0f, y1 - lineH - 1.0f), ImVec2(x1 + 1.0f, y1 + 1.0f), outlineCol);
        }

        const auto& es = thenwefuckin::visual::esp_style;
        const float angle = es.box_gradient_angle * (3.14159265359f / 180.0f);
        const float cs = cosf(angle), sn = sinf(angle);
        const float cx = (x0 + x1) * 0.5f, cy = (y0 + y1) * 0.5f;
        const float hw = (std::max)(1.0f, w * 0.5f), hh = (std::max)(1.0f, h * 0.5f);
        const ImVec4 c0 = ImGui::ColorConvertU32ToFloat4(col);
        const ImVec4 c1(es.corner_gradient_end[0], es.corner_gradient_end[1],
            es.corner_gradient_end[2], es.corner_gradient_end[3]);
        auto sample = [&](float px, float py) -> ImU32 {
            float v = std::clamp(0.5f + 0.5f *
                ((px - cx) / hw * cs + (py - cy) / hh * sn), 0.0f, 1.0f);
            if (es.box_gradient_animated) {
                const float p = fmodf(v + (float)ImGui::GetTime() *
                    std::clamp(es.box_gradient_speed, .1f, 6.f) * .30f, 2.0f);
                v = p > 1.0f ? 2.0f - p : p;
            }
            return ImGui::ColorConvertFloat4ToU32(ImVec4(
                c0.x + (c1.x - c0.x) * v, c0.y + (c1.y - c0.y) * v,
                c0.z + (c1.z - c0.z) * v, c0.w + (c1.w - c0.w) * v));
            };
        auto bar = [&](float ax, float ay, float bx, float by) {
            if (!es.corner_gradient) {
                dl->AddRectFilled(ImVec2(ax, ay), ImVec2(bx, by), col);
            }
            else {
                dl->AddRectFilledMultiColor(ImVec2(ax, ay), ImVec2(bx, by),
                    sample(ax, ay), sample(bx, ay), sample(bx, by), sample(ax, by));
            }
            };
        bar(x0, y0, x0 + lineW, y0 + 1.0f);
        bar(x0, y0, x0 + 1.0f, y0 + lineH);
        bar(x1 - lineW, y0, x1, y0 + 1.0f);
        bar(x1 - 1.0f, y0, x1, y0 + lineH);
        bar(x0, y1 - 1.0f, x0 + lineW, y1);
        bar(x0, y1 - lineH, x0 + 1.0f, y1);
        bar(x1 - lineW, y1 - 1.0f, x1, y1);
        bar(x1 - 1.0f, y1 - lineH, x1, y1);
    }
    void draw_fill(ImDrawList* dl, float x0, float y0, float x1, float y1, ImU32 fill)
    {
        if (!dl) return;
        dl->AddRectFilled(ImVec2(x0, y0), ImVec2(x1, y1), fill);
    }
    void draw_fill_gradient(ImDrawList* dl, float x0, float y0, float x1, float y1, ImU32 top, ImU32 bottom)
    {
        if (!dl) return;
        dl->AddRectFilledMultiColor(ImVec2(x0, y0), ImVec2(x1, y1), top, top, bottom, bottom);
    }
    void draw_world(ImDrawList* dl, float x0, float y0, float x1, float y1, ImU32 col, bool outline)
    {
        if (!dl) return;
        if (outline) {
            dl->AddRect(ImVec2(x0 - 1.0f, y0 - 1.0f), ImVec2(x1 + 1.0f, y1 + 1.0f), IM_COL32(0, 0, 0, 255), 0.0f, 0, 1.0f);
            dl->AddRect(ImVec2(x0, y0), ImVec2(x1, y1), col, 0.0f, 0, 1.0f);
            dl->AddRect(ImVec2(x0 + 1.0f, y0 + 1.0f), ImVec2(x1 - 1.0f, y1 - 1.0f), IM_COL32(0, 0, 0, 255), 0.0f, 0, 1.0f);
        }
        else {
            dl->AddRect(ImVec2(x0, y0), ImVec2(x1, y1), col, 0.0f, 0, 1.0f);
        }
    }
}

namespace thenwefuckin::visual::skeleton
{
    bool project_pair(
        const math::vec3& wa,
        const math::vec3& wb,
        const math::view_matrix& view,
        float screen_w,
        float screen_h,
        math::vec2& sa,
        math::vec2& sb)
    {
        auto zero = [](const math::vec3& v) {
            return v.x == 0.f && v.y == 0.f && v.z == 0.f;
            };
        if (zero(wa) || zero(wb))
            return false;
        if (!projection::to_screen(wa, view, screen_w, screen_h, sa))
            return false;
        if (!projection::to_screen(wb, view, screen_w, screen_h, sb))
            return false;
        return true;
    }
    static void try_push(
        output& out,
        const math::vec3& wa,
        const math::vec3& wb,
        const math::view_matrix& view,
        float screen_w,
        float screen_h)
    {
        math::vec2 sa{};
        math::vec2 sb{};
        if (project_pair(wa, wb, view, screen_w, screen_h, sa, sb))
            out.push(sa, sb);
    }
    output build_r6(
        const pose_r6& p,
        const math::view_matrix& view,
        float screen_w,
        float screen_h)
    {
        output out{};
        auto valid = [](const math::vec3& v) { return v.x != 0.0f || v.y != 0.0f || v.z != 0.0f; };
        if (!valid(p.torso) || !valid(p.head)) return out;

        // Matches the R6 Lua bone list: Head.Center -> Torso.Top,
        // Torso.Top -> Torso.Bottom, then each limb Top -> Bottom.
        // The cached R6 parts supply centers and torso orientation, so we use
        // Roblox R6's nominal 2-stud part height with the Lua's 0.2 inset.
        math::vec3 up{ 0.0f, 1.0f, 0.0f };
        if (p.has_torsoFrame)
        {
            const math::vec3 frameUp = p.torsoFrame.up();
            const float len = frameUp.length();
            if (len > 0.01f) up = frameUp * (1.0f / len);
        }
        const float halfHeight = 0.8f;
        auto top = [&](const math::vec3& center) { return center + up * halfHeight; };
        auto bottom = [&](const math::vec3& center) { return center - up * halfHeight; };
        const math::vec3 torsoTop = top(p.torso);
        const math::vec3 torsoBottom = bottom(p.torso);

        try_push(out, p.head, torsoTop, view, screen_w, screen_h);
        try_push(out, torsoTop, torsoBottom, view, screen_w, screen_h);
        auto limb = [&](bool present, const math::vec3& center, const math::vec3& start,
            bool hasPoints, const math::vec3& partTop, const math::vec3& partBottom)
            {
                if (!present || !valid(center)) return;
                const math::vec3 limbTop = hasPoints ? partTop : top(center);
                const math::vec3 limbBottom = hasPoints ? partBottom : bottom(center);
                try_push(out, start, limbTop, view, screen_w, screen_h);
                try_push(out, limbTop, limbBottom, view, screen_w, screen_h);
            };
        // Shoulder connectors incline gently upward from the torso toward each arm.
        const math::vec3 shoulderAnchor = torsoTop - up * 0.35f;
        limb(p.has_arm_l, p.arm_l, shoulderAnchor,
            p.has_arm_l_points, p.arm_l_top, p.arm_l_bottom);
        limb(p.has_arm_r, p.arm_r, shoulderAnchor,
            p.has_arm_r_points, p.arm_r_top, p.arm_r_bottom);
        // Anchor both legs to the torso bottom, but derive their moving endpoints
        // from each leg's own rotated part rather than the torso's rotation.
        limb(p.has_leg_l, p.leg_l, torsoBottom,
            p.has_leg_l_points, p.leg_l_top, p.leg_l_bottom);
        limb(p.has_leg_r, p.leg_r, torsoBottom,
            p.has_leg_r_points, p.leg_r_top, p.leg_r_bottom);
        return out;
    }
    output build_r15(
        const pose_r15& p,
        const math::view_matrix& view,
        float screen_w,
        float screen_h)
    {
        output out{};
        auto lerp = [](const math::vec3& a, const math::vec3& b, float t) { return math::vec3(a.x + (b.x - a.x) * t, a.y + (b.y - a.y) * t, a.z + (b.z - a.z) * t); };
        auto zero = [](const math::vec3& v) { return v.x == 0 && v.y == 0 && v.z == 0; };
        math::vec3 neck = p.upper;
        bool hasNeck = false;
        if (!zero(p.head) && !zero(p.upper)) {
            neck = lerp(p.upper, p.head, 0.45f);
            hasNeck = true;
        }
        if (hasNeck) {
            try_push(out, p.head, neck, view, screen_w, screen_h);
            try_push(out, neck, p.upper, view, screen_w, screen_h);
        }
        else {
            try_push(out, p.head, p.upper, view, screen_w, screen_h);
        }
        if (p.has_lower && !zero(p.lower)) try_push(out, p.upper, p.lower, view, screen_w, screen_h);
        math::vec3 shoulderSrc = hasNeck ? neck : p.upper;
        if (!zero(p.l_upArm)) {
            try_push(out, shoulderSrc, p.l_upArm, view, screen_w, screen_h);
            if (!zero(p.l_lowArm)) {
                try_push(out, p.l_upArm, p.l_lowArm, view, screen_w, screen_h);
                try_push(out, p.l_lowArm, p.hand_l, view, screen_w, screen_h);
            }
            else {
                try_push(out, p.l_upArm, p.hand_l, view, screen_w, screen_h);
            }
        }
        else if (!zero(p.elbow_l)) {
            try_push(out, shoulderSrc, p.elbow_l, view, screen_w, screen_h);
            try_push(out, p.elbow_l, p.hand_l, view, screen_w, screen_h);
        }
        else if (!zero(p.hand_l)) {
            try_push(out, shoulderSrc, p.hand_l, view, screen_w, screen_h);
        }
        if (!zero(p.r_upArm)) {
            try_push(out, shoulderSrc, p.r_upArm, view, screen_w, screen_h);
            if (!zero(p.r_lowArm)) {
                try_push(out, p.r_upArm, p.r_lowArm, view, screen_w, screen_h);
                try_push(out, p.r_lowArm, p.hand_r, view, screen_w, screen_h);
            }
            else {
                try_push(out, p.r_upArm, p.hand_r, view, screen_w, screen_h);
            }
        }
        else if (!zero(p.elbow_r)) {
            try_push(out, shoulderSrc, p.elbow_r, view, screen_w, screen_h);
            try_push(out, p.elbow_r, p.hand_r, view, screen_w, screen_h);
        }
        else if (!zero(p.hand_r)) {
            try_push(out, shoulderSrc, p.hand_r, view, screen_w, screen_h);
        }
        math::vec3 hipSrc = (p.has_lower && !zero(p.lower)) ? p.lower : p.upper;
        if (!zero(p.l_upLeg)) {
            try_push(out, hipSrc, p.l_upLeg, view, screen_w, screen_h);
            if (!zero(p.l_lowLeg)) {
                try_push(out, p.l_upLeg, p.l_lowLeg, view, screen_w, screen_h);
                try_push(out, p.l_lowLeg, p.foot_l, view, screen_w, screen_h);
            }
            else {
                try_push(out, p.l_upLeg, p.foot_l, view, screen_w, screen_h);
            }
        }
        else if (!zero(p.knee_l)) {
            try_push(out, hipSrc, p.knee_l, view, screen_w, screen_h);
            try_push(out, p.knee_l, p.foot_l, view, screen_w, screen_h);
        }
        else if (!zero(p.foot_l)) {
            try_push(out, hipSrc, p.foot_l, view, screen_w, screen_h);
        }
        if (!zero(p.r_upLeg)) {
            try_push(out, hipSrc, p.r_upLeg, view, screen_w, screen_h);
            if (!zero(p.r_lowLeg)) {
                try_push(out, p.r_upLeg, p.r_lowLeg, view, screen_w, screen_h);
                try_push(out, p.r_lowLeg, p.foot_r, view, screen_w, screen_h);
            }
            else {
                try_push(out, p.r_upLeg, p.foot_r, view, screen_w, screen_h);
            }
        }
        else if (!zero(p.knee_r)) {
            try_push(out, hipSrc, p.knee_r, view, screen_w, screen_h);
            try_push(out, p.knee_r, p.foot_r, view, screen_w, screen_h);
        }
        else if (!zero(p.foot_r)) {
            try_push(out, hipSrc, p.foot_r, view, screen_w, screen_h);
        }
        return out;
    }
}

namespace thenwefuckin::visual {
    static inline void DrawHealthTextBackground(ImDrawList* dl, ImVec2 pos, ImVec2 size,
        const EspStyle::TextStyle& style) {
        const ImVec2 end(pos.x + size.x, pos.y + size.y);
        if (style.background_glow) {
            for (int i = 4;i >= 1;--i) {
                const float ex = std::clamp(style.background_glow_size, 1.f, 14.f) * i * .65f;
                const ImVec4 c(style.background_glow_color[0], style.background_glow_color[1],
                    style.background_glow_color[2], style.background_glow_color[3] * (5 - i) * .06f);
                dl->AddRectFilled(ImVec2(pos.x - ex, pos.y - ex), ImVec2(end.x + ex, end.y + ex),
                    ImGui::ColorConvertFloat4ToU32(c), 4.f + ex);
            }
        }
        dl->AddRectFilled(pos, end, ImGui::ColorConvertFloat4ToU32(ImVec4(
            style.background_color[0], style.background_color[1],
            style.background_color[2], style.background_color[3])), 4.f);
    }
}

namespace thenwefuckin::visual::health
{
    void draw_bar(ImDrawList* dl, float bx0, float bx1, float by0, float by1, float frac, bool outline, ImU32 outlineCol, bool gradient, bool showText, ImU32 barCol, int mode, ImU32 lowCol, ImU32 highCol)
    {
        if (!dl) return;
        if (by1 < by0) std::swap(by0, by1);
        bx0 = std::floor(bx0 + 0.5f);
        bx1 = bx0 + (std::max)(1.0f, thenwefuckin::visual::esp_style.health_thickness);
        by0 = std::floor(by0 + 0.5f);
        by1 = std::floor(by1 + 0.5f);
        showText = showText && !(thenwefuckin::visual::esp_style.health_hide_max && frac >= 0.999f);
        float h = by1 - by0;
        if (h < 4.0f) {
            h = 4.0f;
            by1 = by0 + h;
        }
        if (frac < 0.f) frac = 0.f;
        if (frac > 1.f) frac = 1.f;
        float fillTop = by1 - h * frac;
        if (fillTop < by0) fillTop = by0;
        if (thenwefuckin::visual::esp_style.health_glow && frac > .001f) {
            const auto& es = thenwefuckin::visual::esp_style;
            const bool match = es.health_glow_match_bar;
            const ImU32 customGlow = ImGui::ColorConvertFloat4ToU32(ImVec4(
                es.health_glow_color[0], es.health_glow_color[1], es.health_glow_color[2], es.health_glow_color[3]));
            // Exactly the same color at each height as the visible health fill.
            auto barColorAt = [&](float y) -> ImU32 {
                if (!match) return customGlow;
                if (mode == 2) return barCol;
                if (mode == 1) {
                    const float t = std::clamp((y - by0) / h, 0.0f, 1.0f);
                    ImVec4 lo = ImGui::ColorConvertU32ToFloat4(lowCol);
                    ImVec4 hi = ImGui::ColorConvertU32ToFloat4(highCol);
                    return ImGui::ColorConvertFloat4ToU32(ImVec4(
                        hi.x + (lo.x - hi.x) * t, hi.y + (lo.y - hi.y) * t,
                        hi.z + (lo.z - hi.z) * t, 1.0f));
                }
                if (gradient) {
                    const float t = std::clamp((y - by0) / h, 0.0f, 1.0f);
                    const ImVec4 a(1, 0, 0, 1), b(1, 1, 0, 1), c(0, 1, 0, 1);
                    const float q = t <= .5f ? t * 2.f : (t - .5f) * 2.f;
                    const ImVec4 p = t <= .5f ? a : b, z = t <= .5f ? b : c;
                    return ImGui::ColorConvertFloat4ToU32(ImVec4(
                        p.x + (z.x - p.x) * q, p.y + (z.y - p.y) * q, p.z + (z.z - p.z) * q, 1));
                }
                ImVec4 lo = ImGui::ColorConvertU32ToFloat4(lowCol);
                ImVec4 hi = ImGui::ColorConvertU32ToFloat4(highCol);
                return ImGui::ColorConvertFloat4ToU32(ImVec4(
                    lo.x + (hi.x - lo.x) * frac, lo.y + (hi.y - lo.y) * frac,
                    lo.z + (hi.z - lo.z) * frac, 1));
                };
            const float spread = std::clamp(es.health_glow_size, 1.0f, 12.0f);
            const float baseAlpha = match ? .75f : es.health_glow_color[3];
            for (int layer = 4; layer >= 1; --layer) {
                const float pad = spread * layer * .36f;
                const float opacity = (5.0f - layer) * .026f * baseAlpha;
                const int steps = std::clamp((int)((by1 - fillTop) / 4.f) + 1, 1, 256);
                for (int j = 0; j < steps; ++j) {
                    const float ya = fillTop + (by1 - fillTop) * j / steps;
                    const float yb = fillTop + (by1 - fillTop) * (j + 1) / steps;
                    ImVec4 ca = ImGui::ColorConvertU32ToFloat4(barColorAt(ya));
                    ImVec4 cb = ImGui::ColorConvertU32ToFloat4(barColorAt(yb));
                    ca.w *= opacity; cb.w *= opacity;
                    dl->AddRectFilledMultiColor(ImVec2(bx0 - pad, ya - pad * (j == 0)),
                        ImVec2(bx1 + pad, yb + pad * (j == steps - 1)),
                        ImGui::ColorConvertFloat4ToU32(ca), ImGui::ColorConvertFloat4ToU32(ca),
                        ImGui::ColorConvertFloat4ToU32(cb), ImGui::ColorConvertFloat4ToU32(cb));
                }
            }
        }
        dl->AddRectFilled(ImVec2(bx0, by0), ImVec2(bx1, by1), IM_COL32(0, 0, 0, 200));
        if (frac > 0.001f) {

            switch (mode) {
            case 1:
            {

                ImVec4 loV = ImGui::ColorConvertU32ToFloat4(lowCol);
                ImVec4 hiV = ImGui::ColorConvertU32ToFloat4(highCol);
                const float fullH = (std::max)(1.0f, h);
                float tTop = std::clamp((fillTop - by0) / fullH, 0.0f, 1.0f);
                float tBot = 1.0f;
                ImVec4 topColV(
                    loV.x * tTop + hiV.x * (1.0f - tTop),
                    loV.y * tTop + hiV.y * (1.0f - tTop),
                    loV.z * tTop + hiV.z * (1.0f - tTop),
                    1.0f);
                ImU32 topColU = ImGui::ColorConvertFloat4ToU32(topColV);
                dl->AddRectFilledMultiColor(ImVec2(bx0, fillTop), ImVec2(bx1, by1), topColU, topColU, lowCol, lowCol);
                break;
            }
            case 2:
            {
                dl->AddRectFilled(ImVec2(bx0, fillTop), ImVec2(bx1, by1), barCol);
                break;
            }
            default:
            {
                if (gradient) {
                    ImU32 topCol = IM_COL32(255, 0, 0, 255);
                    ImU32 midCol = IM_COL32(255, 255, 0, 255);
                    ImU32 botCol = IM_COL32(0, 255, 0, 255);
                    float midY = by0 + h * 0.5f;
                    dl->AddRectFilledMultiColor(ImVec2(bx0, by0), ImVec2(bx1, midY), topCol, topCol, midCol, midCol);
                    dl->AddRectFilledMultiColor(ImVec2(bx0, midY), ImVec2(bx1, by1), midCol, midCol, botCol, botCol);
                    if (fillTop > by0) {
                        dl->AddRectFilled(ImVec2(bx0, by0), ImVec2(bx1, fillTop), IM_COL32(0, 0, 0, 200));
                    }
                }
                else {
                    ImVec4 loV = ImGui::ColorConvertU32ToFloat4(lowCol);
                    ImVec4 hiV = ImGui::ColorConvertU32ToFloat4(highCol);
                    ImVec4 cV(
                        loV.x * (1.0f - frac) + hiV.x * frac,
                        loV.y * (1.0f - frac) + hiV.y * frac,
                        loV.z * (1.0f - frac) + hiV.z * frac,
                        1.0f);
                    ImU32 c = ImGui::ColorConvertFloat4ToU32(cV);
                    dl->AddRectFilled(ImVec2(bx0, fillTop), ImVec2(bx1, by1), c);
                }
                break;
            }
            }
        }
        if (outline) {
            const ImU32 ob = outlineCol ? outlineCol : IM_COL32(0, 0, 0, 255);
            dl->AddRectFilled(ImVec2(bx0 - 1, by0 - 1), ImVec2(bx1 + 1, by0), ob);
            dl->AddRectFilled(ImVec2(bx0 - 1, by1), ImVec2(bx1 + 1, by1 + 1), ob);
            dl->AddRectFilled(ImVec2(bx0 - 1, by0), ImVec2(bx0, by1), ob);
            dl->AddRectFilled(ImVec2(bx1, by0), ImVec2(bx1 + 1, by1), ob);
        }
        if (showText) {
            int pct = (int)(frac * 100.0f + 0.5f);
            char buf[16];
            const int suffixMode = thenwefuckin::settings::health_suffix_mode;
            if (suffixMode == 0)
                snprintf(buf, sizeof(buf), "%dHP", pct);
            else if (suffixMode == 1)
                snprintf(buf, sizeof(buf), "%d%%", pct);
            else
                snprintf(buf, sizeof(buf), "%d", pct);
            ImFont* font = ResolveEspFont(thenwefuckin::visual::esp_style.text_el[4].font, g_espTextFont ? g_espTextFont : (g_verdanaFont ? g_verdanaFont : ImGui::GetFont()));
            float fs = thenwefuckin::visual::esp_style.health_font_size;
            ImVec2 ts = font->CalcTextSizeA(fs, FLT_MAX, 0.0f, buf);
            float cx, cy;
            if (thenwefuckin::settings::health_follow_bar) {
                // Follow the bar's fill position (top of the filled portion), centered on the bar.
                cx = std::floor(bx0 + (bx1 - bx0) * 0.5f - ts.x * 0.5f);
                cy = std::floor(fillTop - ts.y * 0.5f);
                cy = std::clamp(cy, by0 - ts.y * 0.5f, by1 - ts.y);
            }
            else {
                // Default: place to the left of the bar, 1px gap, top-left anchored, matching bar height.
                cx = thenwefuckin::visual::esp_style.health_position == 2
                    ? std::floor(bx1 + 2.0f) : std::floor(bx0 - 2.0f - ts.x);
                cy = std::floor(by0);
            }
            const auto& bgStyle = thenwefuckin::visual::esp_style.text_el[4];
            if (bgStyle.background)
                thenwefuckin::visual::DrawHealthTextBackground(dl,
                    ImVec2(cx - 3.f, cy - 3.f), ImVec2(ts.x + 6.f, ts.y + 6.f), bgStyle);
            const float ot = (std::max)(1.0f, thenwefuckin::visual::esp_style.text_outline_thickness);
            const ImVec2 offsets[8] = {
                ImVec2(-ot, -ot), ImVec2(0.0f, -ot), ImVec2(ot, -ot),
                ImVec2(-ot,  0.0f),                  ImVec2(ot,  0.0f),
                ImVec2(-ot,  ot), ImVec2(0.0f,  ot), ImVec2(ot,  ot)
            };
            const int textDeco = std::clamp(thenwefuckin::visual::esp_style.text_deco[4], 0, 2);
            if (textDeco == 0) {
                for (int i = 0; i < 8; ++i)
                    dl->AddText(font, fs, ImVec2(cx + offsets[i].x, cy + offsets[i].y),
                        IM_COL32(0, 0, 0, 255), buf);
            }
            else if (textDeco == 1) {
                dl->AddText(font, fs, ImVec2(cx + ot, cy + ot), IM_COL32(0, 0, 0, 180), buf);
            }
            const auto& hs = thenwefuckin::visual::esp_style.text_el[4];
            if (hs.gradient) {
                const ImVec4 e4(hs.color_end[0], hs.color_end[1], hs.color_end[2], hs.color_end[3]);
                const float phase = hs.animated ? fmodf((float)ImGui::GetTime() * (std::max)(0.05f, hs.speed) * 0.5f, 2.0f) : 0.0f;
                float cur = cx;
                const float total = (std::max)(1.0f, ts.x);
                for (const char* c = buf; *c; ++c) {
                    char g[2] = { *c, 0 };
                    float gw = font->CalcTextSizeA(fs, FLT_MAX, 0.0f, g).x;
                    float u = (cur - cx + gw * 0.5f) / total;
                    if (hs.animated) { float v = fmodf(u + phase, 2.0f); u = v > 1.0f ? 2.0f - v : v; }
                    ImVec4 col(1.0f + (e4.x - 1.0f) * u, 1.0f + (e4.y - 1.0f) * u, 1.0f + (e4.z - 1.0f) * u, 1.0f);
                    dl->AddText(font, fs, ImVec2(cur, cy), ImGui::ColorConvertFloat4ToU32(col), g);
                    cur += gw;
                }
            }
            else
                dl->AddText(font, fs, ImVec2(cx, cy), IM_COL32(255, 255, 255, 255), buf);
        }
    }
    void draw(ImDrawList* dl, const data::rect& rc, float hp, float maxHp, bool outline, ImU32 outlineCol, bool gradient, bool showText, ImU32 barCol, bool boxOutline, float gap, int mode, ImU32 lowCol, ImU32 highCol)
    {
        if (!dl) return;
        float f = (maxHp > 0.01f) ? (hp / maxHp) : 1.f;
        if (!std::isfinite(f)) f = 1.f;
        f = std::clamp(f, 0.0f, 1.0f);
        const int side = std::clamp(thenwefuckin::visual::esp_style.health_position, 0, 3);
        const float thickness = (std::max)(1.0f, thenwefuckin::visual::esp_style.health_thickness);
        if (side == 0 || side == 3)
        {
            // Horizontal bars fill left to right. Text lanes reserve this space.
            // Integer-aligned horizontal bar with an independent 2px box gap.
            const float barThick = (std::max)(1.0f, std::round(thickness));
            const float boxGap = (std::max)(2.0f, gap + 1.0f + (boxOutline ? 1.0f : 0.0f));
            const float x0 = std::floor(rc.x0);
            const float x1 = (std::max)(x0 + 1.0f, std::ceil(rc.x1) - 1.0f);
            const float y0 = side == 0 ? std::floor(rc.y0 - boxGap - barThick)
                : std::ceil(rc.y1 + boxGap);
            const float y1 = y0 + barThick;
            const float barWidth = x1 - x0;
            const float fillRight = f > 0.0f
                ? (std::min)(x1, (std::max)(x0 + 1.0f, std::floor(x0 + barWidth * f + 0.5f))) : x0;
            const ImVec2 start(x0, y0), end(x1, y1);
            auto lerpColor = [](ImU32 a, ImU32 b, float t) -> ImU32 {
                const ImVec4 c = ImGui::ColorConvertU32ToFloat4(a);
                const ImVec4 d = ImGui::ColorConvertU32ToFloat4(b);
                t = (std::clamp)(t, 0.0f, 1.0f);
                return ImGui::ColorConvertFloat4ToU32(ImVec4(
                    c.x + (d.x - c.x) * t, c.y + (d.y - c.y) * t,
                    c.z + (d.z - c.z) * t, c.w + (d.w - c.w) * t));
                };
            const bool ramp = mode == 1 || (mode == 0 && gradient);
            const ImU32 rampStart = mode == 1 ? lowCol : IM_COL32(255, 0, 0, 255);
            const ImU32 rampEnd = mode == 1 ? highCol : IM_COL32(0, 255, 0, 255);
            const ImU32 solidColor = mode == 2 ? barCol : lerpColor(lowCol, highCol, f);
            const ImU32 drawStart = ramp ? rampStart : solidColor;
            const ImU32 drawEnd = ramp ? lerpColor(rampStart, rampEnd, f) : solidColor;
            // Glow goes behind the filled rectangle, not over it (no darkening).
            const auto& es = thenwefuckin::visual::esp_style;
            if (es.health_glow && fillRight > x0)
            {
                ImU32 glowStart = es.health_glow_match_bar ? drawStart :
                    ImGui::ColorConvertFloat4ToU32(ImVec4(es.health_glow_color[0],
                        es.health_glow_color[1], es.health_glow_color[2], es.health_glow_color[3]));
                ImU32 glowEnd = es.health_glow_match_bar ? drawEnd : glowStart;
                for (int layer = 4; layer >= 1; --layer)
                {
                    const float expand = (std::clamp)(es.health_glow_size, 1.0f, 12.0f) * layer * 0.30f;
                    ImVec4 a = ImGui::ColorConvertU32ToFloat4(glowStart);
                    ImVec4 b = ImGui::ColorConvertU32ToFloat4(glowEnd);
                    a.w *= (5.0f - layer) * 0.035f;
                    b.w *= (5.0f - layer) * 0.035f;
                    dl->AddRectFilledMultiColor(ImVec2(x0 - expand, y0 - expand),
                        ImVec2(fillRight + expand, y1 + expand),
                        ImGui::ColorConvertFloat4ToU32(a), ImGui::ColorConvertFloat4ToU32(b),
                        ImGui::ColorConvertFloat4ToU32(b), ImGui::ColorConvertFloat4ToU32(a));
                }
            }
            dl->AddRectFilled(start, end, IM_COL32(0, 0, 0, 205));
            if (fillRight > x0)
            {
                if (ramp)
                    dl->AddRectFilledMultiColor(start, ImVec2(fillRight, y1),
                        drawStart, drawEnd, drawEnd, drawStart);
                else
                    dl->AddRectFilled(start, ImVec2(fillRight, y1), solidColor);
            }
            if (outline)
            {
                const ImU32 oc = outlineCol ? outlineCol : IM_COL32(0, 0, 0, 255);
                dl->AddRect(ImVec2(x0 - 1.0f, y0 - 1.0f),
                    ImVec2(x1 + 1.0f, y1 + 1.0f), oc, 0.0f, 0, 1.0f);
            }
            if (showText && !(thenwefuckin::visual::esp_style.health_hide_max && f >= .999f))
            {
                char buf[24];
                const int value = (int)std::round(f * 100.f);
                const int suffix = thenwefuckin::settings::health_suffix_mode;
                snprintf(buf, sizeof(buf), suffix == 0 ? "%dHP" : suffix == 1 ? "%d%%" : "%d", value);
                ImFont* font = ResolveEspFont(thenwefuckin::visual::esp_style.text_el[4].font,
                    g_espTextFont ? g_espTextFont : ImGui::GetFont());
                const float fs = thenwefuckin::visual::esp_style.health_font_size;
                const ImVec2 ts = font->CalcTextSizeA(fs, FLT_MAX, 0.0f, buf);
                // Follow mode centers the number on the fill; otherwise it sits at the end.
                const float tx = thenwefuckin::settings::health_follow_bar ?
                    std::clamp(fillRight - ts.x * .5f, x0, (std::max)(x0, x1 - ts.x)) : x1 + 3.f;
                const float ty = y0 + (thickness - ts.y) * .5f;
                const auto& hs = thenwefuckin::visual::esp_style.text_el[4];
                if (hs.background) thenwefuckin::visual::DrawHealthTextBackground(dl,
                    ImVec2(tx - 3.f, ty - 3.f), ImVec2(ts.x + 6.f, ts.y + 6.f), hs);
                const int deco = std::clamp(thenwefuckin::visual::esp_style.text_deco[4], 0, 2);
                const float shadow = (std::max)(1.0f, thenwefuckin::visual::esp_style.text_outline_thickness);
                if (deco != 2) {
                    if (deco == 1) dl->AddText(font, fs, ImVec2(tx + shadow, ty + shadow), IM_COL32(0, 0, 0, 220), buf);
                    else {
                        for (int dx = -1;dx <= 1;++dx) for (int dy = -1;dy <= 1;++dy)
                            if (dx || dy) dl->AddText(font, fs, ImVec2(tx + dx * shadow, ty + dy * shadow), IM_COL32(0, 0, 0, 230), buf);
                    }
                }
                if (!hs.gradient) dl->AddText(font, fs, ImVec2(tx, ty), IM_COL32(255, 255, 255, 255), buf);
                else {
                    float xx = tx;
                    const float phase = hs.animated ? (float)ImGui::GetTime() * hs.speed * .45f : 0.f;
                    for (const char* c = buf;*c;++c) {
                        char glyph[2] = { *c,0 };
                        const float gw = font->CalcTextSizeA(fs, FLT_MAX, 0.f, glyph).x;
                        float u = (xx - tx + gw * .5f) / (std::max)(1.f, ts.x);
                        if (hs.animated) { u = fmodf(u + phase, 2.f); if (u > 1.f) u = 2.f - u; }
                        dl->AddText(font, fs, ImVec2(xx, ty), ImGui::ColorConvertFloat4ToU32(ImVec4(
                            1.f + (hs.color_end[0] - 1.f) * u, 1.f + (hs.color_end[1] - 1.f) * u,
                            1.f + (hs.color_end[2] - 1.f) * u, 1.f)), glyph);
                        xx += gw;
                    }
                }
            }
            return;
        }
        if (side == 2)
        {
            const float bx0 = std::floor(rc.x1 + gap + (boxOutline ? 1.f : 0.f));
            draw_bar(dl, bx0, bx0 + thickness, rc.y0, rc.y1, f, outline, outlineCol,
                gradient, showText, barCol, mode, lowCol, highCol);
            return;
        }
        float boxLeft = rc.x0 - (boxOutline ? 1.0f : 0.0f);
        float barRight = boxLeft - gap - (outline ? 1.0f : 0.0f);
        const float bx1 = std::floor(barRight);
        const float bx0 = bx1 - (std::max)(1.0f, thenwefuckin::visual::esp_style.health_thickness);
        draw_bar(dl, bx0, bx1, rc.y0, rc.y1, f, outline, outlineCol, gradient, showText, barCol, mode, lowCol, highCol);
    }
}

namespace thenwefuckin::visual::name
{
    void draw(ImDrawList* dl, const data::rect& rc, const std::string& str)
    {
        if (!dl || str.empty()) return;
        ImFont* font = g_verdanaFont ? g_verdanaFont : ImGui::GetFont();
        float fs = 13.0f;
        ImVec2 ts = font->CalcTextSizeA(fs, FLT_MAX, 0.0f, str.c_str());
        float tx = std::floor(rc.x0 + (rc.x1 - rc.x0) * 0.5f - ts.x * 0.5f);
        float ty = std::floor(rc.y0 - ts.y - 3.0f);
        ImU32 col = ImGui::ColorConvertFloat4ToU32(ImVec4(thenwefuckin::settings::name_color[0], thenwefuckin::settings::name_color[1], thenwefuckin::settings::name_color[2], 1.0f));
        if (thenwefuckin::settings::name_outline) {
            ImU32 oc = ImGui::ColorConvertFloat4ToU32(ImVec4(thenwefuckin::settings::name_outline_color[0], thenwefuckin::settings::name_outline_color[1], thenwefuckin::settings::name_outline_color[2], 1.0f));
            static const ImVec2 offsets[8] = {
                ImVec2(-1.0f, -1.0f), ImVec2(0.0f, -1.0f), ImVec2(1.0f, -1.0f),
                ImVec2(-1.0f,  0.0f),                      ImVec2(1.0f,  0.0f),
                ImVec2(-1.0f,  1.0f), ImVec2(0.0f,  1.0f), ImVec2(1.0f,  1.0f)
            };
            for (int i = 0; i < 8; i++) {
                dl->AddText(font, fs, ImVec2(tx + offsets[i].x, ty + offsets[i].y), oc, str.c_str());
            }
        }
        dl->AddText(font, fs, ImVec2(tx, ty), col, str.c_str());
    }
}

namespace thenwefuckin::visual::oof
{
    void draw(ImDrawList* dl, const math::vec3& worldPos, const math::view_matrix& view, int screenW, int screenH, ImU32 col, bool outline, ImU32 outlineCol, float size, float radius)
    {
        if (!dl) return;
        math::vec2 sp;
        bool onScreen = projection::to_screen(worldPos, view, (float)screenW, (float)screenH, sp);
        float cx = screenW * 0.5f;
        float cy = screenH * 0.5f;
        bool off = !onScreen || sp.x < 0 || sp.x > screenW || sp.y < 0 || sp.y > screenH;
        if (!off) return;
        float dx, dy;
        math::vec4 clip = view.transform(worldPos);
        if (clip.w < 0.1f) {
            clip.x = -clip.x; clip.y = -clip.y;
        }
        float inv = 1.0f / (fabsf(clip.w) < 0.001f ? 0.001f : clip.w);
        float nx = clip.x * inv;
        float ny = clip.y * inv;
        float sx = (screenW * 0.5f * nx) + cx;
        float sy = -(screenH * 0.5f * ny) + cy;
        dx = sx - cx;
        dy = sy - cy;
        if (clip.w < 0.1f) { dx = -dx; dy = -dy; }
        float len = sqrtf(dx * dx + dy * dy);
        if (len < 1.0f) return;
        dx /= len; dy /= len;
        float ex = cx + dx * radius;
        float ey = cy + dy * radius;
        ex = std::clamp(ex, 30.0f, (float)screenW - 30.0f);
        ey = std::clamp(ey, 30.0f, (float)screenH - 30.0f);
        float ang = atan2f(dy, dx);
        float s = size;
        float ca = cosf(ang), sa = sinf(ang);
        float px = -sa, py = ca;
        if (settings::oof_arrow_style == 1)
        {
            float H = s * 2.0f;
            float W = H * 0.76f;
            ImVec2 pts[4] = {
                ImVec2(ex + ca * (H * 0.50f), ey + sa * (H * 0.50f)),
                ImVec2(ex - ca * (H * 0.50f) + px * (W * 0.50f), ey - sa * (H * 0.50f) + py * (W * 0.50f)),
                ImVec2(ex - ca * (H * 0.20f), ey - sa * (H * 0.20f)),
                ImVec2(ex - ca * (H * 0.50f) - px * (W * 0.50f), ey - sa * (H * 0.50f) - py * (W * 0.50f))
            };
            dl->AddTriangleFilled(pts[0], pts[1], pts[2], col);
            dl->AddTriangleFilled(pts[0], pts[2], pts[3], col);
            if (outline)
                dl->AddPolyline(pts, 4, outlineCol, ImDrawFlags_Closed, 1.0f);
        }
        else if (settings::oof_arrow_style == 2)
        {
            float H = s * 2.0f;
            float W = H * 0.76f;
            ImVec2 t = ImVec2(ex + ca * (H * 0.50f), ey + sa * (H * 0.50f));
            ImVec2 l = ImVec2(ex - ca * (H * 0.50f) + px * (W * 0.50f), ey - sa * (H * 0.50f) + py * (W * 0.50f));
            ImVec2 r = ImVec2(ex - ca * (H * 0.50f) - px * (W * 0.50f), ey - sa * (H * 0.50f) - py * (W * 0.50f));
            dl->AddTriangleFilled(t, l, r, col);
            if (outline) {
                ImVec2 e[3] = { t, l, r };
                dl->AddPolyline(e, 3, outlineCol, ImDrawFlags_Closed, 1.0f);
            }
        }
        else
        {
            float H = s * 2.0f;
            float W = H * 0.76f;
            ImVec2 pts[7] = {
                ImVec2(ex + ca * (H * 0.50f), ey + sa * (H * 0.50f)),
                ImVec2(ex - ca * (H * 0.15f) + px * (W * 0.50f), ey - sa * (H * 0.15f) + py * (W * 0.50f)),
                ImVec2(ex - ca * (H * 0.32f) + px * (W * 0.50f), ey - sa * (H * 0.32f) + py * (W * 0.50f)),
                ImVec2(ex - ca * (H * 0.50f) + px * (W * 0.28f), ey - sa * (H * 0.50f) + py * (W * 0.28f)),
                ImVec2(ex - ca * (H * 0.50f) - px * (W * 0.28f), ey - sa * (H * 0.50f) - py * (W * 0.28f)),
                ImVec2(ex - ca * (H * 0.32f) - px * (W * 0.50f), ey - sa * (H * 0.32f) - py * (W * 0.50f)),
                ImVec2(ex - ca * (H * 0.15f) - px * (W * 0.50f), ey - sa * (H * 0.15f) - py * (W * 0.50f))
            };
            dl->AddConvexPolyFilled(pts, 7, col);
            if (outline)
                dl->AddPolyline(pts, 7, outlineCol, ImDrawFlags_Closed, 1.0f);
        }
    }
}

namespace thenwefuckin::visual::tracer
{
    void draw(ImDrawList* dl, float x0, float y0, float x1, float y1, ImU32 col, bool outline, ImU32 outlineCol, float thickness, int screenW, int screenH, int origin)
    {
        if (!dl) return;
        float targetX = (x0 + x1) * 0.5f;
        float targetY = y1;
        float startX = screenW * 0.5f;
        float startY = (float)screenH;
        if (origin == 1) startY = 0;
        else if (origin == 2) { startX = ImGui::GetIO().MousePos.x; startY = ImGui::GetIO().MousePos.y; }
        else if (origin == 3) startY = screenH * 0.5f;
        if (thenwefuckin::visual::esp_style.tracer_glow) {
            const auto& e = thenwefuckin::visual::esp_style;
            ImVec4 gc(e.tracer_glow_color[0], e.tracer_glow_color[1], e.tracer_glow_color[2], e.tracer_glow_color[3]);
            for (int i = 4; i >= 1; --i) {
                gc.w = e.tracer_glow_color[3] * (0.08f * i);
                dl->AddLine(ImVec2(startX, startY), ImVec2(targetX, targetY), ImGui::ColorConvertFloat4ToU32(gc), thickness + e.tracer_glow_size * i / 4.0f);
            }
        }
        if (outline) {
            dl->AddLine(ImVec2(startX, startY), ImVec2(targetX, targetY), outlineCol, thickness + 1.5f);
        }
        dl->AddLine(ImVec2(startX, startY), ImVec2(targetX, targetY), col, thickness);
    }
}
static constexpr float kStaticBoxAspect = 0.72f;
static constexpr float kStaticBoxPadY = 5.0f;
namespace thenwefuckin::visual
{
    namespace role_style = thenwefuckin::visual::players::role_style;

    static inline ImU32 EspColor(const float* c, float alphaMul = 1.0f) {
        return ImGui::ColorConvertFloat4ToU32(ImVec4(c[0], c[1], c[2], c[3] * alphaMul));
    }
    // Read the Team instance via the same Player.Team pointer used elsewhere.
    // TeamColor is stored as a BrickColor numeric ID, not an RGB float triplet.
    static inline bool EspReadTeamColor(std::uintptr_t playerAddress, float out[4])
    {
        if (!playerAddress || !g_proc || !g_proc->connected()) return false;
        const std::uintptr_t team = g_proc->read<std::uintptr_t>(playerAddress + Offsets::Player::Team);
        if (team < 0x10000) return false;
        const std::int32_t brickId = g_proc->read<std::int32_t>(team + role_style::team_color_offset);
        if (role_style::brick_color_rgb(brickId, out)) return true;
        // Older builds stored this in the Team instance at a different offset.
        const std::int32_t legacyId = g_proc->read<std::int32_t>(team + 0xD0);
        return role_style::brick_color_rgb(legacyId, out);
    }

    static inline bool EspRoleVisible(players::friends::PlayerRole role) {
        using PlayerRole = players::friends::PlayerRole;
        return (!role_style::only_priority && !role_style::only_whitelist) ||
            (role_style::only_priority && role == PlayerRole::Priority) ||
            (role_style::only_whitelist && role == PlayerRole::Whitelist);
    }
    static inline ImU32 EspApplyRoleColor(ImU32 base, const float* tint) {
        if (!tint) return base;
        ImVec4 c = ImGui::ColorConvertU32ToFloat4(base);
        c.x = std::clamp(tint[0], 0.0f, 1.0f);
        c.y = std::clamp(tint[1], 0.0f, 1.0f);
        c.z = std::clamp(tint[2], 0.0f, 1.0f);
        c.w *= std::clamp(tint[3], 0.0f, 1.0f);
        return ImGui::ColorConvertFloat4ToU32(c);
    }
    static inline void EspSoftLine(ImDrawList* dl, ImVec2 a, ImVec2 b, ImU32 col, float thickness, float spread) {
        if (!dl || spread <= 0.0f) return;
        ImVec4 c = ImGui::ColorConvertU32ToFloat4(col);
        for (int k = 4; k >= 1; --k) {
            c.w = ImGui::ColorConvertU32ToFloat4(col).w * (0.04f + 0.022f * (4 - k));
            dl->AddLine(a, b, ImGui::ColorConvertFloat4ToU32(c), thickness + spread * k / 4.0f);
        }
    }
    static inline float EspBoxT(float x, float y, float cx, float cy, float angle) {
        float a = angle * (3.14159265359f / 180.0f);
        return std::clamp(0.5f + (cosf(a) * (x - cx) + sinf(a) * (y - cy)) * 0.003f, 0.0f, 1.0f);
    }
    static inline ImU32 EspMixColor(ImU32 a, ImU32 b, float t) {
        ImVec4 x = ImGui::ColorConvertU32ToFloat4(a), y = ImGui::ColorConvertU32ToFloat4(b);
        return ImGui::ColorConvertFloat4ToU32(ImVec4(x.x + (y.x - x.x) * t, x.y + (y.y - x.y) * t, x.z + (y.z - x.z) * t, x.w + (y.w - x.w) * t));
    }
    static inline float EspStrokePhase(float u) {
        if (!esp_style.box_gradient_animated) return std::clamp(u, 0.0f, 1.0f);
        const float speed = std::clamp(esp_style.box_gradient_speed, 0.1f, 6.0f);
        const float p = fmodf(u + (float)ImGui::GetTime() * speed * 0.30f, 2.0f);
        return p > 1.0f ? 2.0f - p : p;
    }
    static inline ImU32 EspStrokeAt(const data::rect& r, ImU32 first,
        ImU32 last, float x, float y, bool gradient) {
        if (!gradient) return first;
        const float a = esp_style.box_gradient_angle * (3.14159265359f / 180.0f);
        const float cx = (r.x0 + r.x1) * 0.5f, cy = (r.y0 + r.y1) * 0.5f;
        const float hw = (std::max)(1.0f, (r.x1 - r.x0) * 0.5f);
        const float hh = (std::max)(1.0f, (r.y1 - r.y0) * 0.5f);
        const float u = 0.5f + 0.5f * (((x - cx) / hw) * cosf(a) + ((y - cy) / hh) * sinf(a));
        return EspMixColor(first, last, EspStrokePhase(std::clamp(u, 0.0f, 1.0f)));
    }
    // Rounded caps/joins and per-segment palette sampling make the feathered
    // halo track both a solid stroke and a rotating/animated angled gradient.
    static inline void DrawEspBoxGlow(ImDrawList* dl, const data::rect& r,
        ImU32 first, bool gradient, float thickness, float spread, const float* roleTint = nullptr) {
        if (!dl || spread <= 0.0f) return;
        const ImU32 last = EspApplyRoleColor(EspColor(esp_style.box_gradient_end), roleTint);
        const float x0 = r.x0, y0 = r.y0, x1 = r.x1, y1 = r.y1;
        const ImVec2 corners[4] = { {x0,y0}, {x1,y0}, {x1,y1}, {x0,y1} };
        for (int layer = 4; layer >= 1; --layer) {
            const float width = thickness + spread * (float)layer * 0.65f;
            const float fade = (5.0f - (float)layer) * 0.023f;
            for (int side = 0; side < 4; ++side) {
                const ImVec2 a = corners[side], b = corners[(side + 1) % 4];
                const int steps = std::clamp((int)(hypotf(b.x - a.x, b.y - a.y) / 12.0f), 2, 48);
                for (int k = 0; k < steps; ++k) {
                    const float u0 = (float)k / steps, u1 = (float)(k + 1) / steps;
                    const ImVec2 p(a.x + (b.x - a.x) * u0, a.y + (b.y - a.y) * u0);
                    const ImVec2 q(a.x + (b.x - a.x) * u1, a.y + (b.y - a.y) * u1);
                    ImVec4 c = ImGui::ColorConvertU32ToFloat4(EspStrokeAt(r, first, last,
                        (p.x + q.x) * 0.5f, (p.y + q.y) * 0.5f, gradient));
                    c.w *= fade;
                    dl->AddLine(p, q, ImGui::ColorConvertFloat4ToU32(c), width);
                }
            }
            // Soft round corners, not squared-off expanded rectangles.
            for (const ImVec2& p : corners) {
                ImVec4 c = ImGui::ColorConvertU32ToFloat4(EspStrokeAt(r, first, last, p.x, p.y, gradient));
                c.w *= fade;
                dl->AddCircleFilled(p, width * 0.5f, ImGui::ColorConvertFloat4ToU32(c), 16);
            }
        }
    }

    // 3D bounds use world-space body corners, rotated with the torso when its
    // transform is available. AABB fallback is reserved for missing part data.
    // Both 3D styles render the same 12 actual projected box edges.
    template <typename CachedPlayer>
    static inline bool DrawEspPlayerBox3D(ImDrawList* dl, const CachedPlayer& player,
        const math::view_matrix& view, float screenW, float screenH,
        const data::rect& screenRect, ImU32 stroke, ImU32 outline, bool useOutline,
        bool cornersOnly, const float* roleTint = nullptr)
    {
        if (!dl) return false;
        auto dot = [](const math::vec3& a, const math::vec3& b) -> float {
            return a.x * b.x + a.y * b.y + a.z * b.z;
            };
        auto normalized = [](math::vec3 a) -> math::vec3 {
            const float len = sqrtf(a.x * a.x + a.y * a.y + a.z * a.z);
            if (len < 0.001f) return { 0.f,0.f,0.f };
            return { a.x / len,a.y / len,a.z / len };
            };
        const math::vec3 origin = player.root;
        math::vec3 right{ 1.f,0.f,0.f }, up{ 0.f,1.f,0.f };
        if (player.hasTorsoFrame) {
            right = normalized(player.torsoFrame.right());
            up = normalized(player.torsoFrame.up());
            if (dot(right, right) < .5f || dot(up, up) < .5f) {
                right = { 1.f,0.f,0.f };up = { 0.f,1.f,0.f };
            }
        }
        const math::vec3 front = normalized(math::vec3{
            right.y * up.z - right.z * up.y, right.z * up.x - right.x * up.z,
            right.x * up.y - right.y * up.x });
        float lo[3] = { 1e8f,1e8f,1e8f }, hi[3] = { -1e8f,-1e8f,-1e8f };
        const math::vec3 basis[3] = { right,up,front };
        auto accept = [&](const math::vec3& pt) {
            const math::vec3 delta{ pt.x - origin.x,pt.y - origin.y,pt.z - origin.z };
            for (int j = 0;j < 3;++j) {
                const float value = dot(delta, basis[j]);
                if (!std::isfinite(value) || fabsf(value) > 500.f) return;
                lo[j] = (std::min)(lo[j], value);hi[j] = (std::max)(hi[j], value);
            }
            };
        if (player.hasPts3d && !player.pts3d.empty()) {
            for (const auto& pt : player.pts3d) accept(pt);
        }
        // Missing geometry: use available body centers, with character-sized
        // padding. Keeping this in 3D avoids a fake perspective 2D rectangle.
        if (hi[0] < lo[0]) {
            accept(player.head); accept(player.root);
            accept(player.leftArm); accept(player.rightArm);
            accept(player.leftLeg); accept(player.rightLeg);
            if (hi[0] < lo[0]) return false;
            lo[0] -= 0.8f; hi[0] += 0.8f;
            lo[1] -= 0.65f; hi[1] += 0.65f;
            lo[2] -= 0.75f; hi[2] += 0.75f;
        }
        // Do not allow one missing limb to collapse a face.
        for (int j = 0;j < 3;++j) {
            const float minimum = j == 1 ? 3.0f : (j == 2 ? 1.1f : 1.6f);
            const float length = hi[j] - lo[j];
            if (length < minimum) {
                const float center = (lo[j] + hi[j]) * .5f;
                lo[j] = center - minimum * .5f; hi[j] = center + minimum * .5f;
            }
            if (hi[j] - lo[j] > 24.f) return false;
        }
        ImVec2 projected[8]{};
        for (int i = 0;i < 8;++i) {
            const float x = (i & 1) ? hi[0] : lo[0];
            const float y = (i & 2) ? hi[1] : lo[1];
            const float z = (i & 4) ? hi[2] : lo[2];
            math::vec3 world{
                origin.x + right.x * x + up.x * y + front.x * z,
                origin.y + right.y * x + up.y * y + front.y * z,
                origin.z + right.z * x + up.z * y + front.z * z
            };
            math::vec2 pt{};
            if (!projection::to_screen(world, view, screenW, screenH, pt) ||
                !std::isfinite(pt.x) || !std::isfinite(pt.y)) return false;
            projected[i] = ImVec2(pt.x, pt.y);
        }
        const int edges[12][2] = {
            {0,1},{1,3},{3,2},{2,0},
            {4,5},{5,7},{7,6},{6,4},
            {0,4},{1,5},{2,6},{3,7}
        };
        const ImU32 last = EspApplyRoleColor(EspColor(esp_style.box_gradient_end), roleTint);
        const float thickness = (std::max)(.7f, esp_style.box_line_thickness);
        const bool grad = esp_style.box_gradient;
        auto paint = [&](ImVec2 a, ImVec2 b) {
            const int steps = std::clamp((int)(hypotf(b.x - a.x, b.y - a.y) / 10.f), 1, 50);
            for (int s = 0;s < steps;++s) {
                const float t0 = (float)s / steps, t1 = (float)(s + 1) / steps;
                ImVec2 u(a.x + (b.x - a.x) * t0, a.y + (b.y - a.y) * t0);
                ImVec2 v(a.x + (b.x - a.x) * t1, a.y + (b.y - a.y) * t1);
                const ImU32 col = EspStrokeAt(screenRect, stroke, last,
                    (u.x + v.x) * .5f, (u.y + v.y) * .5f, grad);
                if (esp_style.box_glow) {
                    ImVec4 glow = ImGui::ColorConvertU32ToFloat4(col);
                    for (int layer = 4;layer >= 1;--layer) {
                        glow.w = ImGui::ColorConvertU32ToFloat4(col).w * (5.f - layer) * .025f;
                        dl->AddLine(u, v, ImGui::ColorConvertFloat4ToU32(glow),
                            thickness + esp_style.box_glow_size * layer * .5f);
                    }
                }
                if (useOutline) dl->AddLine(u, v, outline, thickness + 2.f);
                dl->AddLine(u, v, col, thickness);
            }
            };
        const float frac = std::clamp(esp_style.box_corner_length, .08f, .45f);
        for (const auto& edge : edges) {
            const ImVec2 a = projected[edge[0]], b = projected[edge[1]];
            if (!cornersOnly) paint(a, b);
            else {
                ImVec2 c(a.x + (b.x - a.x) * frac, a.y + (b.y - a.y) * frac);
                ImVec2 d(b.x + (a.x - b.x) * frac, b.y + (a.y - b.y) * frac);
                paint(a, c); paint(d, b);
            }
        }
        return true;
    }

    static inline void DrawEspGradientBox(ImDrawList* dl, const data::rect& r, ImU32 first, float thickness, const float* roleTint = nullptr) {
        const ImU32 last = EspApplyRoleColor(EspColor(esp_style.box_gradient_end), roleTint);
        const float t = (std::max)(1.0f, floorf(thickness + 0.5f));
        const float X0 = r.x0, Y0 = r.y0, X1 = r.x1 - 1.0f, Y1 = r.y1 - 1.0f;
        if (X1 - X0 < 2.0f * t || Y1 - Y0 < 2.0f * t) return;
        auto C = [&](float x, float y) {
            return EspStrokeAt(r, first, last, x, y, true);
            };
        auto strip = [&](float xa, float ya, float xb, float yb) {
            // Piecewise interpolation is needed for an animated back-and-forth
            // gradient: a single quad would interpolate straight past the wave.
            const bool horizontal = (xb - xa) >= (yb - ya);
            const float length = horizontal ? xb - xa : yb - ya;
            const int pieces = std::clamp((int)std::ceil(length / 10.0f), 1, 96);
            for (int i = 0; i < pieces; ++i) {
                const float a = (float)i / pieces, b = (float)(i + 1) / pieces;
                const float px0 = horizontal ? xa + (xb - xa) * a : xa;
                const float py0 = horizontal ? ya : ya + (yb - ya) * a;
                const float px1 = horizontal ? xa + (xb - xa) * b : xb;
                const float py1 = horizontal ? yb : ya + (yb - ya) * b;
                dl->AddRectFilledMultiColor(ImVec2(px0, py0), ImVec2(px1, py1),
                    C(px0, py0), C(px1, py0), C(px1, py1), C(px0, py1));
            }
            };
        strip(X0, Y0, X1, Y0 + t);
        strip(X0, Y1 - t, X1, Y1);
        strip(X0, Y0 + t, X0 + t, Y1 - t);
        strip(X1 - t, Y0 + t, X1, Y1 - t);
    }

    static inline void DrawEspGradientFillBox(ImDrawList* dl, const data::rect& r, const float* roleTint = nullptr) {
        const ImU32 first = EspApplyRoleColor(EspColor(esp_style.box_fill_grad_top), roleTint);
        const ImU32 last = EspApplyRoleColor(EspColor(esp_style.box_fill_grad_bottom), roleTint);
        const float cx = (r.x0 + r.x1) * 0.5f, cy = (r.y0 + r.y1) * 0.5f;
        const float rad = esp_style.box_gradient_angle * (3.14159265359f / 180.0f);
        const float dxn = cosf(rad), dyn = sinf(rad);
        const float hw = (std::max)(1.0f, (r.x1 - r.x0) * 0.5f), hh = (std::max)(1.0f, (r.y1 - r.y0) * 0.5f);
        auto T = [&](float x, float y) {
            float u = ((x - cx) / hw) * dxn + ((y - cy) / hh) * dyn;
            return std::clamp(0.5f + 0.5f * u, 0.0f, 1.0f);
            };
        const ImU32 colTL = EspMixColor(first, last, T(r.x0, r.y0));
        const ImU32 colTR = EspMixColor(first, last, T(r.x1, r.y0));
        const ImU32 colBR = EspMixColor(first, last, T(r.x1, r.y1));
        const ImU32 colBL = EspMixColor(first, last, T(r.x0, r.y1));
        dl->AddRectFilledMultiColor(ImVec2(r.x0, r.y0), ImVec2(r.x1, r.y1), colTL, colTR, colBR, colBL);
    }
    static inline std::string EspCase(const char* text) {
        std::string out = text ? text : "";
        if (esp_style.text_case == 1) for (char& ch : out) if ((unsigned char)ch < 128) ch = (char)std::toupper((unsigned char)ch);
        if (esp_style.text_case == 2) for (char& ch : out) if ((unsigned char)ch < 128) ch = (char)std::tolower((unsigned char)ch);
        return out;
    }
    static inline float EspCross(ImVec2 a, ImVec2 b, ImVec2 c) {
        return (b.x - a.x) * (c.y - a.y) - (b.y - a.y) * (c.x - a.x);
    }

    namespace cham_detail {
        struct Part { std::vector<ImVec2> poly; std::vector<ImVec2> c8; };
        struct Edge { ImVec2 a, b; };
        struct Tri { ImVec2 a, b, c; float depth; };

        inline ImVec2 add(ImVec2 a, ImVec2 b) { return ImVec2(a.x + b.x, a.y + b.y); }
        inline ImVec2 sub(ImVec2 a, ImVec2 b) { return ImVec2(a.x - b.x, a.y - b.y); }
        inline ImVec2 mul(ImVec2 a, float t) { return ImVec2(a.x * t, a.y * t); }
        inline float dot(ImVec2 a, ImVec2 b) { return a.x * b.x + a.y * b.y; }
        inline float cross(ImVec2 a, ImVec2 b) { return a.x * b.y - a.y * b.x; }
        inline float dist2(ImVec2 a, ImVec2 b) { const ImVec2 d = sub(a, b);return dot(d, d); }
        inline float area(const std::vector<ImVec2>& p) {
            float a = 0.0f; for (size_t i = 0;i < p.size();++i) a += cross(p[i], p[(i + 1) % p.size()]); return a * 0.5f;
        }
        inline bool is_valid_world(const math::vec3& v) {
            return std::isfinite(v.x) && std::isfinite(v.y) && std::isfinite(v.z) &&
                (fabsf(v.x) + fabsf(v.y) + fabsf(v.z) > 0.0001f);
        }
        inline bool project(const math::vec3& p, const math::view_matrix& view,
            float w, float h, ImVec2& result) {
            if (!is_valid_world(p)) return false;
            math::vec2 xy{};
            if (!projection::to_screen(p, view, w, h, xy) ||
                !std::isfinite(xy.x) || !std::isfinite(xy.y) ||
                fabsf(xy.x) > w * 4.0f || fabsf(xy.y) > h * 4.0f) return false;
            result = ImVec2(xy.x, xy.y); return true;
        }
        inline std::vector<ImVec2> hull(std::vector<ImVec2> p) {
            std::sort(p.begin(), p.end(), [](ImVec2 a, ImVec2 b) {return a.x < b.x || (a.x == b.x && a.y < b.y);});
            p.erase(std::unique(p.begin(), p.end(), [](ImVec2 a, ImVec2 b) {return dist2(a, b) < 0.05f;}), p.end());
            if (p.size() < 3) return p;
            std::vector<ImVec2> out;out.reserve(p.size() * 2);
            for (ImVec2 v : p) { while (out.size() > 1 && cross(sub(out.back(), out[out.size() - 2]), sub(v, out.back())) <= 0.0f)out.pop_back();out.push_back(v); }
            const size_t lower = out.size();
            for (int i = (int)p.size() - 2;i >= 0;--i) { ImVec2 v = p[(size_t)i];while (out.size() > lower && cross(sub(out.back(), out[out.size() - 2]), sub(v, out.back())) <= 0.0f)out.pop_back();out.push_back(v); }
            out.pop_back();return out;
        }
        inline void append_ellipse(std::vector<Part>& parts, ImVec2 center, float rx, float ry) {
            if (rx < 1.2f || ry < 1.2f) return;
            Part p; p.poly.reserve(16);
            for (int i = 0;i < 16;++i) { const float t = 6.283185307f * i / 16.0f;p.poly.emplace_back(center.x + cosf(t) * rx, center.y + sinf(t) * ry); }
            parts.emplace_back(std::move(p));
        }
        inline void append_capsule(std::vector<Part>& parts, ImVec2 a, ImVec2 b, float ra, float rb) {
            if (dist2(a, b) < 0.16f) { append_ellipse(parts, a, ra, ra);return; }
            std::vector<ImVec2> verts;verts.reserve(24);
            for (int k = 0;k < 12;++k) { float t = 6.283185307f * k / 12.0f;const ImVec2 unit(cosf(t), sinf(t));verts.push_back(add(a, mul(unit, ra)));verts.push_back(add(b, mul(unit, rb))); }
            auto poly = hull(std::move(verts));if (poly.size() >= 3)parts.push_back(Part{ std::move(poly) });
        }
        inline void append_rect(std::vector<Part>& parts, const data::rect& box) {
            parts.push_back(Part{ {ImVec2(box.x0,box.y0),ImVec2(box.x1,box.y0),ImVec2(box.x1,box.y1),ImVec2(box.x0,box.y1)} });
        }

        struct CachedPartGeometry {
            std::uintptr_t primitive = 0;
            math::vec3 size{};
            std::array<math::vec3, 8> corners{};
            std::array<ImVec2, 8> projected{};
            std::array<bool, 8> valid{};
            std::chrono::steady_clock::time_point lastTransform{};
            std::chrono::steady_clock::time_point lastSize{};
            std::chrono::steady_clock::time_point lastProjection{};
            float projectionWidth = 0.0f, projectionHeight = 0.0f;
            bool ready = false;
            bool hasSize = false;
        };
        struct CachedPlayerGeometry {
            std::array<CachedPartGeometry, 15> parts{};
            std::chrono::steady_clock::time_point lastSeen{};
        };
        static std::unordered_map<std::uintptr_t, CachedPlayerGeometry> g_playerGeometry;
        static std::chrono::steady_clock::time_point g_lastGeometryPrune{};

        inline void clear_geometry_cache() {
            g_playerGeometry.clear();
            g_lastGeometryPrune = {};
        }
        inline void prune_geometry_cache(std::chrono::steady_clock::time_point now) {
            if (now - g_lastGeometryPrune < std::chrono::seconds(2)) return;
            g_lastGeometryPrune = now;
            for (auto it = g_playerGeometry.begin(); it != g_playerGeometry.end();) {
                if (now - it->second.lastSeen > std::chrono::seconds(5))
                    it = g_playerGeometry.erase(it);
                else ++it;
            }
        }
        inline bool refresh_part(CachedPartGeometry& c, std::uintptr_t prim,
            std::chrono::steady_clock::time_point now) {
            if (!prim || !g_proc) return false;
            if (c.primitive != prim) {
                c = CachedPartGeometry{};
                c.primitive = prim;
            }
            // Sample every part in the same render pass. A 16ms per-part
            // cooldown staggered limbs across adjacent frames and caused
            // visible seam/coverage jitter between poses.
            if (c.ready && c.lastTransform == now)
                return true;
            if (!c.hasSize || now - c.lastSize >= std::chrono::seconds(1)) {
                const auto size = g_proc->read<math::vec3>(prim + Offsets::Primitive::Size);
                if (!std::isfinite(size.x) || !std::isfinite(size.y) || !std::isfinite(size.z) ||
                    size.x <= .01f || size.y <= .01f || size.z <= .01f) {
                    // Keep a very recent known-good pose for a transient
                    // failed size read, rather than blinking the whole limb.
                    if (c.ready && now - c.lastTransform <= std::chrono::milliseconds(100))
                        return true;
                    c.ready = false;
                    c.hasSize = false;
                    return false;
                }
                c.size = size;
                c.hasSize = true;
                c.lastSize = now;
            }
            const math::vec3 pos = g_proc->read<math::vec3>(prim + Offsets::Primitive::Position);
            const math::frame rot = g_proc->read<math::frame>(prim + Offsets::Primitive::Rotation);
            // A single transient read failure must not make an entire cham
            // polygon blink away. Reuse the last good pose for at most 100 ms.
            const bool recentValid = c.ready &&
                (now - c.lastTransform <= std::chrono::milliseconds(100));
            if (!std::isfinite(pos.x) || !std::isfinite(pos.y) || !std::isfinite(pos.z))
                return recentValid;
            bool validRot = true;
            for (int k = 0; k < 9; ++k) validRot &= std::isfinite(rot.rot[k]);
            if (!validRot) return recentValid;
            const math::vec3 right{ rot.rot[0], rot.rot[3], rot.rot[6] };
            const math::vec3 up{ rot.rot[1], rot.rot[4], rot.rot[7] };
            const math::vec3 look{ rot.rot[2], rot.rot[5], rot.rot[8] };
            const float hx = c.size.x * .5f, hy = c.size.y * .5f, hz = c.size.z * .5f;
            static constexpr float signs[8][3] = {
                {-1,-1,-1},{1,-1,-1},{1,1,-1},{-1,1,-1},
                {-1,-1,1},{1,-1,1},{1,1,1},{-1,1,1}
            };
            for (int i = 0; i < 8; ++i)
                c.corners[i] = pos + right * (signs[i][0] * hx) +
                up * (signs[i][1] * hy) + look * (signs[i][2] * hz);
            c.lastTransform = now;
            c.ready = true;
            return true;
        }

        inline void ensure_projected(CachedPartGeometry& cache,
            const math::view_matrix& view, float screenW, float screenH,
            std::chrono::steady_clock::time_point now) {
            if (!cache.ready) return;
            if (cache.lastProjection == now && cache.projectionWidth == screenW &&
                cache.projectionHeight == screenH) return;
            cache.lastProjection = now;
            cache.projectionWidth = screenW;
            cache.projectionHeight = screenH;
            for (size_t i = 0; i < cache.corners.size(); ++i) {
                ImVec2 screen{};
                cache.valid[i] = project(cache.corners[i], view, screenW, screenH, screen);
                cache.projected[i] = screen;
            }
        }
        inline std::array<std::uintptr_t, 15> player_primitives(const WorldCache& wc) {
            const auto& lc = wc.lc;
            if (lc.isR6) return { lc.headPrim,lc.torsoPrim,lc.leftArmPrim,lc.rightArmPrim,
                                 lc.leftLegPrim,lc.rightLegPrim };
            return { lc.headPrim,lc.upperPrim,lc.lowerPrim,
                lc.leftUpperArmPrim,lc.leftLowerArmPrim,lc.leftHandPrim,
                lc.rightUpperArmPrim,lc.rightLowerArmPrim,lc.rightHandPrim,
                lc.leftUpperLegPrim,lc.leftLowerLegPrim,lc.leftFootPrim,
                lc.rightUpperLegPrim,lc.rightLowerLegPrim,lc.rightFootPrim };
        }

        inline data::rect project_dynamic_bounds(const WorldCache& wc,
            const math::view_matrix& view, float screenW, float screenH,
            std::chrono::steady_clock::time_point now) {
            if (!g_proc) return {};
            const auto primitives = player_primitives(wc);
            CachedPlayerGeometry ephemeral{};
            auto& player = wc.playerAddr ? g_playerGeometry[wc.playerAddr] : ephemeral;
            player.lastSeen = now;
            float minX = 1e30f, minY = 1e30f, maxX = -1e30f, maxY = -1e30f;
            bool anyValid = false;
            for (size_t i = 0; i < primitives.size(); ++i) {
                if (!primitives[i]) continue;
                auto& pc = player.parts[i];
                if (!refresh_part(pc, primitives[i], now)) continue;
                ensure_projected(pc, view, screenW, screenH, now);
                for (size_t c = 0; c < 8; ++c) {
                    if (!pc.valid[c]) continue;
                    const auto& s = pc.projected[c];
                    if (!std::isfinite(s.x) || !std::isfinite(s.y)) continue;
                    minX = (std::min)(minX, s.x);
                    minY = (std::min)(minY, s.y);
                    maxX = (std::max)(maxX, s.x);
                    maxY = (std::max)(maxY, s.y);
                    anyValid = true;
                }
            }
            if (!anyValid || maxX - minX < 7.0f || maxY - minY < 7.0f)
                return {};
            minX = roundf(minX); minY = roundf(minY);
            maxX = roundf(maxX); maxY = roundf(maxY);
            if (maxX - minX < 8.0f) {
                const float cx = (minX + maxX) * .5f;
                minX = roundf(cx - 4.0f); maxX = minX + 8.0f;
            }
            if (maxY - minY < 8.0f) {
                const float cy = (minY + maxY) * .5f;
                minY = roundf(cy - 4.0f); maxY = minY + 8.0f;
            }
            if (maxX - minX > screenW * 1.5f ||
                maxY - minY > screenH * 1.5f) return {};
            data::rect rc{};
            rc.x0 = minX; rc.y0 = minY; rc.x1 = maxX; rc.y1 = maxY;
            return rc;
        }
        inline void append_cached_part(std::vector<Part>& parts, CachedPartGeometry& cache,
            std::uintptr_t primitive, const math::view_matrix& view,
            float screenW, float screenH,
            std::chrono::steady_clock::time_point now) {
            if (!refresh_part(cache, primitive, now)) return;
            ensure_projected(cache, view, screenW, screenH, now);
            std::vector<ImVec2> pts;
            pts.reserve(8);
            bool all8 = true;
            for (size_t i = 0; i < 8; ++i) {
                if (cache.valid[i]) pts.push_back(cache.projected[i]);
                else all8 = false;
            }
            if (pts.size() < 3) return;
            std::vector<ImVec2> c8;
            if (all8) {
                c8 = pts;
                for (auto& p : c8) {
                    p.x = roundf(p.x * 4.0f) * .25f;
                    p.y = roundf(p.y * 4.0f) * .25f;
                }
            }
            auto poly = hull(std::move(pts));
            if (poly.size() >= 3) {
                for (auto& p : poly) {
                    p.x = roundf(p.x * 4.0f) * .25f;
                    p.y = roundf(p.y * 4.0f) * .25f;
                }
                parts.push_back(Part{ std::move(poly), std::move(c8) });
            }
        }
        inline std::vector<Part> build_parts(const WorldCache& wc, const math::view_matrix& view,
            float screenW, float screenH, const data::rect& box,
            std::chrono::steady_clock::time_point now) {
            std::vector<Part> parts;
            parts.reserve(20);
            const auto primitives = player_primitives(wc);
            CachedPlayerGeometry ephemeral{};
            CachedPlayerGeometry& player = wc.playerAddr ? g_playerGeometry[wc.playerAddr] : ephemeral;
            player.lastSeen = now;
            for (size_t i = 0; i < primitives.size(); ++i) {
                if (primitives[i])
                    append_cached_part(parts, player.parts[i], primitives[i], view, screenW, screenH, now);
            }
            if (parts.empty()) {

                ImVec2 head{}, upper{}, root{};
                const bool haveHead = project(wc.head, view, screenW, screenH, head);
                const bool haveUpper = project(wc.isR6 ? wc.torso : wc.upper, view, screenW, screenH, upper) ||
                    project(wc.torso, view, screenW, screenH, upper);
                const bool haveRoot = project(wc.root, view, screenW, screenH, root);
                const float bw = (std::max)(7.0f, box.x1 - box.x0);
                const float bh = (std::max)(14.0f, box.y1 - box.y0);
                if (haveHead) append_ellipse(parts, head, bw * 0.17f, bh * 0.090f);
                if (haveUpper) append_ellipse(parts, upper, bw * .27f, bh * .18f);
                if (haveRoot && !haveUpper) append_ellipse(parts, root, bw * .25f, bh * .20f);
                if (parts.empty())append_rect(parts, box);
            }
            return parts;
        }

        inline bool clip_inside(ImVec2 a, ImVec2 b, const std::vector<ImVec2>& poly, float& tin, float& tout, float sign) {
            if (poly.size() < 3)return false;
            tin = 0.0f;tout = 1.0f;
            const ImVec2 d = sub(b, a);
            for (size_t j = 0;j < poly.size();++j) {
                const ImVec2 e0 = poly[j], e1 = poly[(j + 1) % poly.size()];
                const ImVec2 edge = sub(e1, e0), normal = mul(ImVec2(-edge.y, edge.x), sign);
                const float d0 = dot(normal, sub(a, e0)), dv = dot(normal, d);
                if (fabsf(dv) < 1e-6f) { if (d0 < -.01f)return false;continue; }
                const float t = -d0 / dv;
                if (dv > 0.f)tin = (std::max)(tin, t);else tout = (std::min)(tout, t);
                if (tin > tout + 1e-5f)return false;
            }
            return tin < tout && tout>0.f && tin < 1.f;
        }
        inline std::vector<Edge> union_boundary(const std::vector<Part>& parts) {
            std::vector<Edge> result;result.reserve(200);
            std::vector<std::pair<float, float>> covered;
            struct PartInfo { float x0, y0, x1, y1, sign; };
            std::vector<PartInfo> info(parts.size());
            for (size_t i = 0;i < parts.size();++i) {
                const auto& pl = parts[i].poly;
                PartInfo pf{ 1e30f,1e30f,-1e30f,-1e30f, area(pl) >= 0.0f ? 1.0f : -1.0f };
                for (const ImVec2& p : pl) {
                    pf.x0 = (std::min)(pf.x0, p.x);pf.y0 = (std::min)(pf.y0, p.y);
                    pf.x1 = (std::max)(pf.x1, p.x);pf.y1 = (std::max)(pf.y1, p.y);
                }
                info[i] = pf;
            }
            for (size_t pi = 0;pi < parts.size();++pi) {
                const auto& poly = parts[pi].poly;
                for (size_t j = 0;j < poly.size();++j) {
                    ImVec2 a = poly[j], b = poly[(j + 1) % poly.size()];
                    covered.clear();
                    const float sx0 = (std::min)(a.x, b.x) - .05f, sx1 = (std::max)(a.x, b.x) + .05f;
                    const float sy0 = (std::min)(a.y, b.y) - .05f, sy1 = (std::max)(a.y, b.y) + .05f;
                    for (size_t other = 0;other < parts.size();++other) {
                        if (other == pi)continue;
                        const PartInfo& oi = info[other];
                        if (sx1 < oi.x0 || sx0 > oi.x1 || sy1 < oi.y0 || sy0 > oi.y1)continue;

                        bool keepCoplanar = false;
                        if (pi < other) {
                            const ImVec2 v = sub(b, a);const float len2 = dot(v, v);
                            if (len2 > .01f) {
                                const auto& q = parts[other].poly;
                                for (size_t k = 0;k < q.size();++k) {
                                    const ImVec2 p0 = q[k], p1 = q[(k + 1) % q.size()], e = sub(p1, p0);
                                    const float lenE = dot(e, e);
                                    if (lenE < .01f || dot(v, e) <= 0.f)continue;
                                    const float threshold = .012f * sqrtf(len2 * lenE);
                                    if (fabsf(cross(v, e)) > threshold ||
                                        fabsf(cross(v, sub(p0, a))) > .012f * sqrtf(len2))continue;
                                    const float t0 = dot(sub(p0, a), v) / len2;
                                    const float t1 = dot(sub(p1, a), v) / len2;
                                    if ((std::min)(1.f, t1) > (std::max)(0.f, t0) + .002f) {
                                        keepCoplanar = true;break;
                                    }
                                }
                            }
                        }
                        if (keepCoplanar)continue;
                        float t0, t1;
                        if (clip_inside(a, b, parts[other].poly, t0, t1, oi.sign))
                            covered.emplace_back((std::max)(t0, 0.f), (std::min)(t1, 1.f));
                    }
                    std::sort(covered.begin(), covered.end());
                    float cur = 0.f;
                    auto put = [&](float u, float v) {
                        if (v - u < .002f)return;
                        ImVec2 d = sub(b, a);
                        Edge e{ add(a,mul(d,u)),add(a,mul(d,v)) };
                        if (dist2(e.a, e.b) > .08f)result.push_back(e);
                        };
                    for (const auto& interval : covered) {
                        if (interval.first > cur)put(cur, interval.first);
                        cur = (std::max)(cur, interval.second);
                        if (cur >= 1.f)break;
                    }
                    if (cur < 1.f)put(cur, 1.f);
                }
            }
            return result;
        }
        inline std::vector<std::vector<ImVec2>> trace_loops(const std::vector<Edge>& edges) {
            std::vector<std::vector<ImVec2>> loops;
            // Deterministic ordering (independent of parts/edge insertion order, which
            // can vary subtly frame-to-frame) keeps traversal stable and avoids the
            // fill popping between different valid topologies.
            std::vector<size_t> order(edges.size());
            for (size_t i = 0;i < order.size();++i) order[i] = i;
            std::sort(order.begin(), order.end(), [&](size_t a, size_t b) {
                if (edges[a].a.x != edges[b].a.x) return edges[a].a.x < edges[b].a.x;
                return edges[a].a.y < edges[b].a.y;
                });
            std::vector<unsigned char> used(edges.size(), 0);
            constexpr float kCloseTol = 2.25f; // ~1.5px, generous enough to survive quantization
            for (size_t oi = 0;oi < order.size();++oi) {
                const size_t i = order[oi];
                if (used[i])continue;
                std::vector<ImVec2> points;points.reserve(64);
                used[i] = 1;points.push_back(edges[i].a);points.push_back(edges[i].b);
                bool closed = false;
                for (size_t k = 0;k < edges.size();++k) {
                    if (points.size() > 3 && dist2(points.back(), points.front()) < kCloseTol) { closed = true;break; }
                    size_t best = edges.size();float bd = kCloseTol;bool flip = false;
                    for (size_t j = 0;j < edges.size();++j) {
                        if (used[j])continue;
                        float a = dist2(points.back(), edges[j].a);
                        if (a < bd) { best = j;bd = a;flip = false; }
                        float b = dist2(points.back(), edges[j].b);
                        if (b < bd) { best = j;bd = b;flip = true; }
                    }
                    if (best == edges.size())break;
                    used[best] = 1;points.push_back(flip ? edges[best].a : edges[best].b);
                }
                // A loop that failed to close is a broken/degenerate fragment (gap in the
                // union boundary) - dropping it (instead of leaving a dangling open
                // chain) is what was causing per-frame fill pop-in/pop-out.
                if (!closed)continue;
                if (points.size() > 3) { points.pop_back();loops.emplace_back(std::move(points)); }
            }
            return loops;
        }
        inline bool inside_triangle(ImVec2 p, ImVec2 a, ImVec2 b, ImVec2 c) {
            const float c0 = cross(sub(b, a), sub(p, a));
            const float c1 = cross(sub(c, b), sub(p, b));
            const float c2 = cross(sub(a, c), sub(p, c));
            return (c0 >= -.02f && c1 >= -.02f && c2 >= -.02f) || (c0 <= .02f && c1 <= .02f && c2 <= .02f);
        }
        // Ear clipping for simple union boundaries. Fails safely for pathological
        // self-intersections instead of issuing invalid ImDrawList triangles.
        inline std::vector<std::array<ImVec2, 3>> triangulate(const std::vector<ImVec2>& polygon) {
            std::vector<std::array<ImVec2, 3>> result;
            if (polygon.size() < 3 || polygon.size() > 256)return result;
            std::vector<size_t> ids(polygon.size());for (size_t i = 0;i < ids.size();++i)ids[i] = i;
            const float sign = area(polygon) >= 0.f ? 1.f : -1.f;
            size_t guard = 0;
            while (ids.size() >= 3 && guard++ < 600) {
                bool clipped = false;
                for (size_t i = 0;i < ids.size();++i) {
                    const ImVec2 a = polygon[ids[(i + ids.size() - 1) % ids.size()]];
                    const ImVec2 b = polygon[ids[i]];
                    const ImVec2 c = polygon[ids[(i + 1) % ids.size()]];
                    if (sign * cross(sub(b, a), sub(c, b)) <= .05f)continue;
                    bool contains = false;
                    for (size_t j = 0;j < ids.size();++j) {
                        if (j == i || j == (i + 1) % ids.size() || j == (i + ids.size() - 1) % ids.size())continue;
                        if (inside_triangle(polygon[ids[j]], a, b, c)) { contains = true;break; }
                    }
                    if (contains)continue;
                    result.push_back({ a,b,c });ids.erase(ids.begin() + i);clipped = true;break;
                }
                if (!clipped)break;
            }
            if (ids.size() > 2)result.clear();
            return result;
        }
        inline ImU32 shaded_color(ImVec2 p, const data::rect& box, float clock, ImU32 normal, int mode, const float* secondary) {
            const float speed = 1.0f;
            if (mode == 0)return normal; // flat
            const float x = (p.x - box.x0) / ((std::max)(1.f, box.x1 - box.x0));
            const float y = (p.y - box.y0) / ((std::max)(1.f, box.y1 - box.y0));
            if (mode == 1)return EspMixColor(normal, EspColor(secondary), std::clamp(x, 0.f, 1.f));
            if (mode == 2) { float t = .55f + .45f * sinf(clock * speed * 3.f);return EspMixColor(normal, EspColor(secondary), t); }
            if (mode == 3) { float r, g, b;ImGui::ColorConvertHSVtoRGB(fmodf(x + y * .4f + clock * speed * .2f, 1.f), .8f, 1.f, r, g, b);return ImGui::ColorConvertFloat4ToU32(ImVec4(r, g, b, ImGui::ColorConvertU32ToFloat4(normal).w)); }
            if (mode == 4) { float t = .5f + .5f * sinf(y * 16.f * 3.14159f + clock * speed * 4.f);return EspMixColor(normal, EspColor(secondary), t * .72f); }
            float t = .4f + .6f * fabsf(sinf(x * 3.14159f + y * 2.f - clock * speed));
            return EspMixColor(normal, EspColor(secondary), t);
        }
        inline void fill_poly(ImDrawList* dl, const std::vector<ImVec2>& poly, ImU32 color) {
            if (poly.size() < 3)return;
            // Reject slivers/degenerate loops: a near-zero-area polygon is numerically
            // unstable frame-to-frame and is the other half of the fill-flicker (it
            // would alternate between being present and absent/inverted winding).
            if (fabsf(area(poly)) < 4.0f)return;
            dl->AddConcavePolyFilled(poly.data(), (int)poly.size(), color);
        }
        inline void draw_segment(ImDrawList* dl, ImVec2 a, ImVec2 b, bool glow, const float* roleTint = nullptr) {
            const ImU32 base = EspApplyRoleColor(EspColor(esp_style.chams_color), roleTint);
            const float thickness = (std::max)(.5f, esp_style.chams_thickness);
            if (glow)EspSoftLine(dl, a, b, base, thickness, esp_style.chams_glow_size);
            dl->AddLine(a, b, base, thickness);
        }
        // Mode 0: raw per-part 8-corner box wireframe (no hull, no union) - shows the
        // true oriented box edges of every live part exactly as read from memory.
        inline void fill_unified(ImDrawList* dl, const std::vector<Part>& parts, const std::vector<Edge>& edges, const float* roleTint = nullptr) {
            (void)edges; // Fill is independent of the unstable traced boundary topology.
            if (!esp_style.chams_fill || !dl || parts.empty()) return;
            const ImU32 fillcol = EspApplyRoleColor(EspColor(esp_style.chams_fill_color), roleTint);
            float yMin = FLT_MAX, yMax = -FLT_MAX;
            for (const Part& part : parts) {
                for (const ImVec2 p : part.poly) {
                    yMin = (std::min)(yMin, p.y);
                    yMax = (std::max)(yMax, p.y);
                }
            }
            const ImVec2 screen = ImGui::GetIO().DisplaySize;
            const int top = (int)std::floor(std::clamp(yMin, 0.0f, screen.y));
            const int bottom = (int)std::ceil(std::clamp(yMax, 0.0f, screen.y));
            std::vector<std::pair<float, float>> spans;
            spans.reserve(parts.size() * 2);
            std::vector<float> intersections;
            intersections.reserve(32);
            for (int iy = top; iy < bottom; ++iy) {
                const float y = (float)iy + .5f;
                spans.clear();
                for (const Part& part : parts) {
                    const auto& poly = part.poly;
                    intersections.clear();
                    if (poly.size() < 3) continue;
                    for (size_t j = 0; j < poly.size(); ++j) {
                        const ImVec2 a = poly[j], b = poly[(j + 1) % poly.size()];
                        if ((a.y <= y && b.y > y) || (b.y <= y && a.y > y)) {
                            const float x = a.x + (y - a.y) * (b.x - a.x) / (b.y - a.y);
                            if (std::isfinite(x)) intersections.push_back(x);
                        }
                    }
                    std::sort(intersections.begin(), intersections.end());
                    for (size_t k = 1; k < intersections.size(); k += 2) {
                        const float a = std::clamp(intersections[k - 1], 0.0f, screen.x);
                        const float b = std::clamp(intersections[k], 0.0f, screen.x);
                        if (b > a) spans.emplace_back(a, b);
                    }
                }
                if (spans.empty()) continue;
                std::sort(spans.begin(), spans.end());
                float left = spans[0].first, right = spans[0].second;
                auto emit = [&] {
                    if (right > left) dl->AddRectFilled(ImVec2(left, (float)iy),
                        ImVec2(right, (float)iy + 1.f), fillcol);
                    };
                for (size_t i = 1; i < spans.size(); ++i) {
                    if (spans[i].first <= right + .01f)
                        right = (std::max)(right, spans[i].second);
                    else {
                        emit(); left = spans[i].first; right = spans[i].second;
                    }
                }
                emit();
            }
        }
        // Mode 0: true 3D box wireframe - all 12 edges of every part's oriented box.
        inline void draw_parts_raw_boxes(ImDrawList* dl, const std::vector<Part>& parts, const float* roleTint) {
            if (esp_style.chams_fill)
                fill_unified(dl, parts, union_boundary(parts), roleTint);
            static const int e[12][2] = { {0,1},{1,2},{2,3},{3,0},{4,5},{5,6},{6,7},{7,4},{0,4},{1,5},{2,6},{3,7} };
            for (const auto& part : parts) {
                if (part.c8.size() == 8) {
                    for (auto& ed : e) draw_segment(dl, part.c8[ed[0]], part.c8[ed[1]], esp_style.chams_glow, roleTint);
                }
                else if (part.poly.size() >= 3) {
                    for (size_t i = 0;i < part.poly.size();++i)
                        draw_segment(dl, part.poly[i], part.poly[(i + 1) % part.poly.size()], esp_style.chams_glow, roleTint);
                }
            }
        }
        // Mode 1: per-part silhouette - each limb's hulled outer outline only.
        inline void draw_parts_silhouette(ImDrawList* dl, const std::vector<Part>& parts, const float* roleTint) {
            if (esp_style.chams_fill)
                fill_unified(dl, parts, union_boundary(parts), roleTint);
            for (const auto& part : parts) {
                if (part.poly.size() < 3)continue;
                for (size_t i = 0;i < part.poly.size();++i)
                    draw_segment(dl, part.poly[i], part.poly[(i + 1) % part.poly.size()], esp_style.chams_glow, roleTint);
            }
        }
        // Mode 2 (default): unified outline - merges all limbs into a single silhouette.
        inline void draw_parts_unified(ImDrawList* dl, const std::vector<Part>& parts, const float* roleTint) {
            const auto edges = union_boundary(parts);
            fill_unified(dl, parts, edges, roleTint);
            for (const auto& e : edges)draw_segment(dl, e.a, e.b, esp_style.chams_glow, roleTint);
        }
        inline void draw_parts(ImDrawList* dl, const std::vector<Part>& parts, int mode, const float* roleTint) {
            if (parts.empty())return;
            switch (mode) {
            case 0: draw_parts_raw_boxes(dl, parts, roleTint); return;
            case 1: draw_parts_silhouette(dl, parts, roleTint); return;
            default: draw_parts_unified(dl, parts, roleTint); return;
            }
        }
    } // namespace cham_detail

    static inline void DrawEspChams(ImDrawList* dl, const WorldCache& wc,
        const math::view_matrix& view, float w, float h, const data::rect& box,
        std::chrono::steady_clock::time_point now, const float* roleTint = nullptr) {
        if (!esp_style.chams) return;
        const auto parts = cham_detail::build_parts(wc, view, w, h, box, now);
        cham_detail::draw_parts(dl, parts, esp_style.chams_mode, roleTint);
    }
    static inline void DrawEspAvatar(ImDrawList* dl, const WorldCache& wc, const data::rect& rc, float topY, const float* roleTint = nullptr) {
        const auto& es = esp_style;
        if (!es.avatar_enabled || wc.userId == 0) return;
        ID3D11Device* dev = Overlay::GetDeviceStatic();
        if (dev) AvatarLoader::RequestAvatar(wc.userId, dev);
        ID3D11ShaderResourceView* srv = dev ? AvatarLoader::GetAvatar(wc.userId) : nullptr;
        const float r = es.avatar_size * 0.5f;
        const ImVec2 c(roundf((rc.x0 + rc.x1) * 0.5f), roundf(topY - r - 4.0f));
        if (es.avatar_glow) {
            const int gs = (std::max)(1, (int)es.avatar_glow_size);
            ImVec4 gc = ImGui::ColorConvertU32ToFloat4(EspApplyRoleColor(EspColor(es.avatar_glow_color), roleTint));
            for (int i = gs; i > 0; --i) {
                ImVec4 cc = gc; cc.w *= (float)i / (float)gs * 0.5f;
                dl->AddCircle(c, r + (float)(gs - i + 1), ImGui::ColorConvertFloat4ToU32(cc), 32, 1.0f);
            }
        }
        dl->AddCircleFilled(c, r, EspApplyRoleColor(EspColor(es.avatar_bg_color), roleTint), 32);
        if (srv) dl->AddImageRounded((ImTextureID)srv, ImVec2(c.x - r, c.y - r), ImVec2(c.x + r, c.y + r), ImVec2(0, 0), ImVec2(1, 1), IM_COL32(255, 255, 255, 255), r, 0);
        if (es.avatar_outline) dl->AddCircle(c, r, EspApplyRoleColor(EspColor(es.avatar_outline_color), roleTint), 32, 1.5f);
    }
    static inline void DrawEspHeadDot(ImDrawList* dl, const math::vec3& worldPos, const math::view_matrix& view, float w, float h, float scale, const float* roleTint = nullptr) {
        if (!settings::headdot_enabled || !dl) return;
        math::vec2 p{};
        if (!projection::to_screen(worldPos, view, w, h, p)) return;
        const ImVec2 center(std::round(p.x), std::round(p.y));
        const float r = (std::max)(2.0f, settings::headdot_thickness * scale);
        const ImU32 col = EspApplyRoleColor(EspColor(settings::headdot_color), roleTint);
        const ImU32 outline = EspColor(settings::headdot_outline_color);
        const bool cross = esp_style.headdot_style == 1;
        const float mainThickness = 1.5f;
        auto paint = [&](ImU32 color, float thickness, float extend) {
            if (cross) {
                // Two crisp axis-aligned arms, a small center gap and round tips.
                const float gap = (std::min)(2.0f, r * .28f);
                auto segment = [&](ImVec2 a, ImVec2 b) {
                    dl->AddLine(a, b, color, thickness);
                    dl->AddCircleFilled(a, thickness * .5f, color, 12);
                    dl->AddCircleFilled(b, thickness * .5f, color, 12);
                    };
                segment(ImVec2(center.x - r - extend, center.y), ImVec2(center.x - gap, center.y));
                segment(ImVec2(center.x + gap, center.y), ImVec2(center.x + r + extend, center.y));
                segment(ImVec2(center.x, center.y - r - extend), ImVec2(center.x, center.y - gap));
                segment(ImVec2(center.x, center.y + gap), ImVec2(center.x, center.y + r + extend));
            }
            else {
                dl->AddCircle(center, r + extend, color, 48, thickness);
            }
            };
        if (esp_style.headdot_glow) {
            const ImVec4 src = ImGui::ColorConvertU32ToFloat4(col);
            for (int layer = 4; layer >= 1; --layer) {
                ImVec4 c = src;
                c.w *= (5.0f - layer) * 0.045f;
                paint(ImGui::ColorConvertFloat4ToU32(c),
                    mainThickness + esp_style.headdot_glow_size * layer * .55f, 0.0f);
            }
        }
        if (settings::headdot_outline) paint(outline, mainThickness + 2.0f, 0.0f);
        if (!cross && settings::headdot_fill) {
            ImVec4 c = ImGui::ColorConvertU32ToFloat4(col); c.w *= .22f;
            dl->AddCircleFilled(center, r, ImGui::ColorConvertFloat4ToU32(c), 48);
        }
        paint(col, mainThickness, 0.0f);
    }

    static inline float EspTextPadding(int el, bool forceBg = false) {
        return (el >= 0 && el < 9 && (esp_style.text_el[el].background || forceBg)) ? 2.0f : 0.0f;
    }
    static inline ImVec2 EspReservedTextSize(ImVec2 measured, int el,
        float extraWidth = 0.f, bool forceBg = false) {
        const float pad = EspTextPadding(el, forceBg);
        return ImVec2(measured.x + 2.f * pad + extraWidth, measured.y + 2.f * pad);
    }
    static inline void EspTextBackground(ImDrawList* dl, ImVec2 topLeft,
        ImVec2 size, const EspStyle::TextStyle& ts) {
        if (!dl || size.x <= 0 || size.y <= 0) return;
        const ImVec2 end(topLeft.x + size.x, topLeft.y + size.y);
        if (ts.background_glow) {
            const ImU32 rgba = EspColor(ts.background_glow_color);
            const ImVec4 base = ImGui::ColorConvertU32ToFloat4(rgba);
            const float spread = std::clamp(ts.background_glow_size, 1.f, 14.f);
            for (int layer = 4;layer >= 1;--layer) {
                const float expand = spread * (float)layer * .65f;
                ImVec4 c = base; c.w *= .06f * (5 - layer);
                dl->AddRectFilled(ImVec2(topLeft.x - expand, topLeft.y - expand),
                    ImVec2(end.x + expand, end.y + expand),
                    ImGui::ColorConvertFloat4ToU32(c), 4.0f + expand);
            }
        }
        dl->AddRectFilled(topLeft, end, EspColor(ts.background_color), 4.0f);
    }
    static inline void EspFilledHeart(ImDrawList* dl, ImVec2 center, float size, ImU32 col) {
        if (!dl || size <= 2.f) return;
        const float r = size * .5f;
        // Cubic Bezier silhouette, not a font character (works with every font).
        dl->PathClear();
        dl->PathLineTo(ImVec2(center.x, center.y + r * .84f));
        dl->PathBezierCubicCurveTo(ImVec2(center.x - r * .30f, center.y + r * .55f),
            ImVec2(center.x - r * 1.25f, center.y - r * .18f),
            ImVec2(center.x - r * .75f, center.y - r * .67f), 12);
        dl->PathBezierCubicCurveTo(ImVec2(center.x - r * .35f, center.y - r * 1.10f),
            ImVec2(center.x - r * .03f, center.y - r * .60f), ImVec2(center.x, center.y - r * .45f), 10);
        dl->PathBezierCubicCurveTo(ImVec2(center.x + r * .03f, center.y - r * .60f),
            ImVec2(center.x + r * .35f, center.y - r * 1.10f), ImVec2(center.x + r * .75f, center.y - r * .67f), 10);
        dl->PathBezierCubicCurveTo(ImVec2(center.x + r * 1.25f, center.y - r * .18f),
            ImVec2(center.x + r * .30f, center.y + r * .55f),
            ImVec2(center.x, center.y + r * .84f), 12);
        dl->PathFillConvex(col);
    }

    static inline void DrawVisualText(ImDrawList* dl, ImFont* font, float fontSize, float x, float y, ImU32 col, bool outline, ImU32 outlineCol, const char* text, bool forceNormalCase = false, int el = -1, float trailingBg = 0.0f, bool forceBackground = false)
    {
        if (!dl || !text || !text[0]) return;
        if (!font) font = g_verdanaFont ? g_verdanaFont : ImGui::GetFont();
        if (fontSize <= 0.f) fontSize = ImGui::GetFontSize();
        std::string label(text);
        {
            const int cm = (el >= 0 && el < 9) ? esp_style.text_el[el].tcase : (forceNormalCase ? 0 : esp_style.text_case);
            if (cm == 1) for (auto& c : label) c = (char)toupper((unsigned char)c);
            else if (cm == 2) for (auto& c : label) c = (char)tolower((unsigned char)c);
        }
        const float pad = EspTextPadding(el, forceBackground);
        ImVec2 p(floorf(x + pad), floorf(y + pad));
        if (pad > 0.f) {
            const ImVec2 dim = font->CalcTextSizeA(fontSize, FLT_MAX, 0.0f, label.c_str());
            EspTextBackground(dl, ImVec2(floorf(x), floorf(y)),
                ImVec2(dim.x + pad * 2.f + trailingBg, dim.y + pad * 2.f), esp_style.text_el[el]);
        }
        const float t = (std::max)(1.f, esp_style.text_outline_thickness);
        const int deco = (el >= 0 && el < 9) ? esp_style.text_deco[el] : (esp_style.text_shadow ? 1 : 0);
        if (deco == 1) {
            dl->AddText(font, fontSize, ImVec2(p.x + t, p.y + t), IM_COL32(0, 0, 0, 175), label.c_str());
        }
        else if (deco == 0 && outline) {
            for (int d = 1; d <= (int)t; ++d) {
                dl->AddText(font, fontSize, ImVec2(p.x - d, p.y - d), outlineCol, label.c_str());
                dl->AddText(font, fontSize, ImVec2(p.x + d, p.y - d), outlineCol, label.c_str());
                dl->AddText(font, fontSize, ImVec2(p.x - d, p.y + d), outlineCol, label.c_str());
                dl->AddText(font, fontSize, ImVec2(p.x + d, p.y + d), outlineCol, label.c_str());
                dl->AddText(font, fontSize, ImVec2(p.x - d, p.y), outlineCol, label.c_str());
                dl->AddText(font, fontSize, ImVec2(p.x + d, p.y), outlineCol, label.c_str());
                dl->AddText(font, fontSize, ImVec2(p.x, p.y - d), outlineCol, label.c_str());
                dl->AddText(font, fontSize, ImVec2(p.x, p.y + d), outlineCol, label.c_str());
            }
        }
        const bool useGrad = (el >= 0 && el < 9) ? esp_style.text_el[el].gradient : esp_style.text_gradient;
        if (!useGrad) { dl->AddText(font, fontSize, p, col, label.c_str());return; }
        const float* endArr = (el >= 0 && el < 9) ? esp_style.text_el[el].color_end : esp_style.text_gradient_end;
        const ImU32 end = EspColor(endArr);
        const bool anim = (el >= 0 && el < 9) && esp_style.text_el[el].animated;
        const float phase = anim ? fmodf((float)ImGui::GetTime() * (std::max)(0.05f, esp_style.text_el[el].speed) * 0.5f, 2.0f) : 0.0f;
        const float total = font->CalcTextSizeA(fontSize, FLT_MAX, 0, label.c_str()).x;
        if (total <= 1.f) { dl->AddText(font, fontSize, p, col, label.c_str());return; }
        float cur = p.x;
        for (size_t i = 0;i < label.size();) {
            const unsigned char ch = (unsigned char)label[i];
            size_t len = ch >= 0xF0 ? 4 : ch >= 0xE0 ? 3 : ch >= 0xC0 ? 2 : 1;
            len = (std::min)(len, label.size() - i);
            const std::string glyph = label.substr(i, len);
            const float gw = font->CalcTextSizeA(fontSize, FLT_MAX, 0, glyph.c_str()).x;
            float u = (cur - p.x + gw * 0.5f) / total;
            if (anim) { float v = fmodf(u + phase, 2.0f); u = v > 1.0f ? 2.0f - v : v; }
            dl->AddText(font, fontSize, ImVec2(cur, p.y), EspMixColor(col, end, u), glyph.c_str());
            cur += gw;i += len;
        }
    }
    static inline data::rect projectBoxPoints(const std::vector<math::vec3>& pts, const math::view_matrix& view, float screenW, float screenH)
    {
        if (pts.empty()) return {};
        float minX = 1e9f, minY = 1e9f, maxX = -1e9f, maxY = -1e9f;
        int valid = 0;
        for (auto& p : pts) {

            // W2S already rejects points behind the camera; the reference does
            // not reject individual corners solely for being near the camera.
            math::vec2 s;
            if (!projection::to_screen(p, view, screenW, screenH, s)) continue;
            if (s.x == 0 && s.y == 0) continue;
            if (!std::isfinite(s.x) || !std::isfinite(s.y)) continue;
            minX = (std::min)(minX, s.x);
            minY = (std::min)(minY, s.y);
            maxX = (std::max)(maxX, s.x);
            maxY = (std::max)(maxY, s.y);
            ++valid;
        }
        // Match reference Visuals.h boundingBoxMode: use the projected extrema
        // from all available part corners; do not add padding or clamp to screen.
        // At least a 7x7 projected bbox is required before selecting dynamic mode.
        if (valid == 0 || minX == 1e9f) return {};
        const float bw = maxX - minX, bh = maxY - minY;
        if (bw < 7.0f || bh < 7.0f) return {};
        minX = roundf(minX); minY = roundf(minY); maxX = roundf(maxX); maxY = roundf(maxY);
        if ((maxX - minX) < 8.0f) { float c = (minX + maxX) * .5f; minX = roundf(c - 4.0f); maxX = minX + 8.0f; }
        if ((maxY - minY) < 8.0f) { float c = (minY + maxY) * .5f; minY = roundf(c - 4.0f); maxY = minY + 8.0f; }
        if ((maxX - minX) > screenW * 1.5f || (maxY - minY) > screenH * 1.5f) return {};
        data::rect rc{}; rc.x0 = minX; rc.y0 = minY; rc.x1 = maxX; rc.y1 = maxY;
        return rc;
    }
    void on_game_joined()
    {
        wcache::clear();
        cham_detail::clear_geometry_cache();
        AvatarLoader::Clear();
        pcache::clear();
        PfCache::on_game_joined();
        thenwefuckin::aim::on_game_joined();
        ore::clear();
        plants::clear();
        bots::clear();
        worldgeo::clear();
        animals::clear();
        tools::clear();
        crates::clear();
        keycards::clear();
        players::friends::clear_session();
    }
    void render(ImDrawList* dl, int w, int h)
    {
        if (!dl) return;
        if (settings::aim_show_fov && settings::aim_fov > 0.0f)
        {
            float cx = (float)w * 0.5f;
            float cy = (float)h * 0.5f;
            if (role_style::aim_fov_follow_cursor) {
                math::vec2 cursor{};
                if (aim::get_mouse_reference_point(w, h, cursor)) {
                    cx = cursor.x; cy = cursor.y;
                }
            }
            float r = settings::aim_fov;
            if (settings::aim_fov_fill) {
                ImU32 fc = ImGui::ColorConvertFloat4ToU32(ImVec4(settings::aim_fov_fill_color[0], settings::aim_fov_fill_color[1], settings::aim_fov_fill_color[2], settings::aim_fov_fill_color[3]));
                int style = settings::aim_fov_style;
                if (style == 2)
                    dl->AddRectFilled(ImVec2(cx - r, cy - r), ImVec2(cx + r, cy + r), fc);
                else if (style == 3)
                {
                    ImVec2 hex[6];
                    for (int i = 0; i < 6; ++i)
                    {
                        float a = 6.2831853f * (float)i / 6.0f - 1.5707963f;
                        hex[i] = ImVec2(cx + cosf(a) * r, cy + sinf(a) * r);
                    }
                    dl->AddConvexPolyFilled(hex, 6, fc);
                }
                else if (style == 4)
                    dl->AddQuadFilled(ImVec2(cx, cy - r), ImVec2(cx + r, cy), ImVec2(cx, cy + r), ImVec2(cx - r, cy), fc);
                else
                    dl->AddCircleFilled(ImVec2(cx, cy), r, fc, 64);
            }
            ImU32 mc = ImGui::ColorConvertFloat4ToU32(ImVec4(settings::aim_fov_color[0], settings::aim_fov_color[1], settings::aim_fov_color[2], settings::aim_fov_color[3]));
            ImU32 oc = ImGui::ColorConvertFloat4ToU32(ImVec4(settings::aim_fov_outline_color[0], settings::aim_fov_outline_color[1], settings::aim_fov_outline_color[2], settings::aim_fov_outline_color[3]));
            if (settings::aim_fov_style == 1)
            {
                int n = (int)(r * 0.9f);
                if (n < 12) n = 12;
                if (n > 64) n = 64;
                for (int i = 0; i < n; ++i)
                {
                    float a = (float)i * 6.2831853f / (float)n;
                    ImVec2 p{ cx + cosf(a) * r, cy + sinf(a) * r };
                    if (settings::aim_fov_outline)
                        dl->AddCircleFilled(p, 2.5f, oc);
                    dl->AddCircleFilled(p, 1.5f, mc);
                }
            }
            else if (settings::aim_fov_style == 2)
            {
                if (settings::aim_fov_outline) {
                    dl->AddRect(ImVec2(cx - r - 1.0f, cy - r - 1.0f), ImVec2(cx + r + 1.0f, cy + r + 1.0f), oc);
                    dl->AddRect(ImVec2(cx - r + 1.0f, cy - r + 1.0f), ImVec2(cx + r - 1.0f, cy + r - 1.0f), oc);
                }
                dl->AddRect(ImVec2(cx - r, cy - r), ImVec2(cx + r, cy + r), mc);
            }
            else if (settings::aim_fov_style == 3)
            {
                ImVec2 hex[6];
                for (int i = 0; i < 6; ++i)
                {
                    float a = 6.2831853f * (float)i / 6.0f - 1.5707963f;
                    hex[i] = ImVec2(cx + cosf(a) * r, cy + sinf(a) * r);
                }
                if (settings::aim_fov_outline)
                    dl->AddPolyline(hex, 6, oc, 2.0f, ImDrawFlags_Closed);
                dl->AddPolyline(hex, 6, mc, 1.0f, ImDrawFlags_Closed);
            }
            else if (settings::aim_fov_style == 4)
            {
                ImVec2 dia[4] = { ImVec2(cx, cy - r), ImVec2(cx + r, cy), ImVec2(cx, cy + r), ImVec2(cx - r, cy) };
                if (settings::aim_fov_outline)
                    dl->AddPolyline(dia, 4, oc, 2.0f, ImDrawFlags_Closed);
                dl->AddPolyline(dia, 4, mc, 1.0f, ImDrawFlags_Closed);
            }
            else
            {
                if (settings::aim_fov_outline) {
                    dl->AddCircle(ImVec2(cx, cy), r - 1.0f, oc, 64, 1.0f);
                    dl->AddCircle(ImVec2(cx, cy), r + 1.0f, oc, 64, 1.0f);
                }
                dl->AddCircle(ImVec2(cx, cy), r, mc, 64, 1.0f);
            }
        }
        if (!esp_style.enabled) return;
        if (!g_ctx.ready) return;
        float fw = (float)w;
        float fh = (float)h;
        auto now = std::chrono::steady_clock::now();

        wcache::update(fw, fh);
        cham_detail::prune_geometry_cache(now);
        bool any_flags = settings::flags_enabled && (settings::flags_team || settings::flags_state || settings::flags_health);
        if (!settings::box_enabled && !settings::skeleton_enabled && !settings::health_enabled && !settings::name_enabled && !settings::headdot_enabled && !settings::distance_enabled && !settings::tool_enabled && !any_flags && !settings::tracer_enabled && !settings::oof_enabled && !esp_style.chams && !esp_style.avatar_enabled && !settings::aim_tracer && !settings::aim_enabled && !settings::aim_autoshoot && !role_style::show_team_text && !role_style::show_priority_text && !role_style::show_whitelist_text) return;
        if (!wcache::viewValid) return;
        const math::view_matrix& view = wcache::view;
        const math::vec3& camPos = wcache::camPos;
        ImU32 boxCol = 0, boxOutlineCol = 0, boxFill1 = 0, boxFill2 = 0;
        if (settings::box_enabled)
        {
            boxCol = ImGui::ColorConvertFloat4ToU32(ImVec4(settings::box_color[0], settings::box_color[1], settings::box_color[2], 1.0f));
            boxOutlineCol = ImGui::ColorConvertFloat4ToU32(ImVec4(settings::box_outline_color[0], settings::box_outline_color[1], settings::box_outline_color[2], 1.0f));
            if (settings::box_filled) {
                boxFill1 = ImGui::ColorConvertFloat4ToU32(ImVec4(settings::box_fill_color[0], settings::box_fill_color[1], settings::box_fill_color[2], settings::box_fill_color[3]));
                if (settings::box_fill_gradient)
                    boxFill2 = ImGui::ColorConvertFloat4ToU32(ImVec4(settings::box_fill_color2[0], settings::box_fill_color2[1], settings::box_fill_color2[2], settings::box_fill_color2[3]));
            }
        }
        ImU32 skelCol = 0, skelOutlineCol = 0;
        if (settings::skeleton_enabled)
        {
            skelCol = ImGui::ColorConvertFloat4ToU32(ImVec4(settings::skeleton_color[0], settings::skeleton_color[1], settings::skeleton_color[2], 1.0f));
            skelOutlineCol = ImGui::ColorConvertFloat4ToU32(ImVec4(settings::skeleton_outline_color[0], settings::skeleton_outline_color[1], settings::skeleton_outline_color[2], 1.0f));
        }
        ImFont* verdana = g_verdanaFont ? g_verdanaFont : ImGui::GetFont();
        for (auto& wc : wcache::entries)
        {
            if (!wc.valid) continue;
            using PlayerRole = thenwefuckin::visual::players::friends::PlayerRole;
            PlayerRole playerRole = players::friends::get_role(wc.playerAddr, (uint64_t)wc.userId);
            if (thenwefuckin::settings::is_priority_uid(wc.userId))
                playerRole = PlayerRole::Priority;
            if (!EspRoleVisible(playerRole)) continue;
            const float* roleOverrideColor = nullptr;
            const float* roleTextColor = nullptr;
            const char* roleText = nullptr;
            bool showRoleText = false;
            switch (playerRole) {
            case PlayerRole::Priority:
                roleText = "Priority"; roleTextColor = role_style::priority_color;
                showRoleText = role_style::show_priority_text;
                if (role_style::priority_override) roleOverrideColor = role_style::priority_color;
                break;
            case PlayerRole::Whitelist:
                roleText = "Whitelist"; roleTextColor = role_style::whitelist_color;
                showRoleText = role_style::show_whitelist_text;
                if (role_style::whitelist_override) roleOverrideColor = role_style::whitelist_color;
                break;
            case PlayerRole::Friend:
                // Friend markers remain compatible with existing role data, but are not shown as ESP text.
                break;
            default:
                break;
            }
            float nativeTeamColor[4]{};
            // TeamColor is used for the team label only. It must never recolor
            // every ESP feature; role overrides remain independent.
            if (role_style::team_color_enabled && !wc.team.empty())
                EspReadTeamColor(wc.playerAddr, nativeTeamColor);
            auto roleTint = [&](ImU32 base) { return EspApplyRoleColor(base, roleOverrideColor); };
            data::rect rc{};
            if (thenwefuckin::settings::box_mode == 1) {
                // Use the reference's eight-corners-per-part bounding geometry.
                // The exact same cached projections are reused by chams below.
                rc = cham_detail::project_dynamic_bounds(wc, view, fw, fh, now);
                if (rc.empty() && wc.hasPts3d && !wc.pts3d.empty())
                    rc = projectBoxPoints(wc.pts3d, view, fw, fh);
            }
            if (rc.empty()) {

                if ((wc.head - camPos).length() < 2.5f || (wc.root - camPos).length() < 2.5f)
                    continue;
                math::vec3 top3{ wc.head.x, wc.head.y + 0.6f, wc.head.z };
                float drop = wc.isR6 ? 3.0f : 2.5f;
                math::vec3 bot3{ wc.root.x, wc.root.y - drop, wc.root.z };
                math::vec2 top{};
                math::vec2 bot{};
                bool a = projection::to_screen(top3, view, fw, fh, top);
                bool b = projection::to_screen(bot3, view, fw, fh, bot);
                if (!a || !b) continue;
                float rBoxH = fabsf(bot.y - top.y);
                if (rBoxH < 8.0f) rBoxH = 8.0f;
                rBoxH = roundf(rBoxH);
                float rBoxW = (std::max)(8.0f, roundf(rBoxH * 0.55f));
                float vShift = roundf(rBoxH * 0.06f);
                float midX = roundf((top.x + bot.x) * 0.5f);
                rc.x0 = midX - roundf(rBoxW * 0.5f);
                rc.x1 = rc.x0 + rBoxW;
                rc.y0 = roundf((std::min)(top.y, bot.y)) + vShift;
                rc.y1 = rc.y0 + rBoxH;
            }
            rc.x0 = roundf(rc.x0);
            rc.x1 = roundf(rc.x1);
            rc.y0 = roundf(rc.y0);
            rc.y1 = roundf(rc.y1);
            if ((rc.x1 - rc.x0) < 8.f) { float c = (rc.x0 + rc.x1) * .5f; rc.x0 = roundf(c - 4.f); rc.x1 = rc.x0 + 8.f; }
            if ((rc.y1 - rc.y0) < 8.f) { float c = (rc.y0 + rc.y1) * .5f; rc.y0 = roundf(c - 4.f); rc.y1 = rc.y0 + 8.f; }

            {
                float ccx = (rc.x0 + rc.x1) * 0.5f;
                float ccy = (rc.y0 + rc.y1) * 0.5f;
                if (ccx < -12.0f || ccx > fw + 12.0f || ccy < -12.0f || ccy > fh + 12.0f)
                    continue;
            }
            float studsDist = (wc.root - g_ctx.local_pos).length();
            if (studsDist < 0.1f) studsDist = (wc.head - g_ctx.local_pos).length();
            if (studsDist > settings::visual_maxdist)
                continue;
            float metersDist = studsDist * 0.28f;
            auto distOk = [&](int i) { return !esp_style.dist_on[i] || studsDist <= esp_style.dist_max[i]; };
            float distScale = std::clamp(18.0f / (studsDist + 8.0f) + 0.55f, 0.55f, 1.45f);

            const float rcW = rc.x1 - rc.x0;
            const float rcH = rc.y1 - rc.y0;
            // Reject unusably huge boxes before any ESP draw path.
            const bool oversize = (rcW > fw * 1.5f || rcH > fh * 1.5f);
            if (oversize) continue;
            if (esp_style.chams && !oversize && distOk(1)) DrawEspChams(dl, wc, view, fw, fh, rc, now, roleOverrideColor);
            if (settings::box_enabled && !oversize && distOk(0))
            {
                ImU32 drawCol = roleTint(boxCol);
                if (settings::box_style == 2 || settings::box_style == 3) {
                    DrawEspPlayerBox3D(dl, wc, view, fw, fh, rc, drawCol, boxOutlineCol,
                        settings::box_outline, settings::box_style == 3, roleOverrideColor);
                }
                else {
                    if (esp_style.box_glow && settings::box_style != 1)
                        DrawEspBoxGlow(dl, rc, drawCol, esp_style.box_gradient,
                            esp_style.box_line_thickness, esp_style.box_glow_size, roleOverrideColor);
                    if (settings::box_filled) {
                        if (esp_style.box_fill_grad) {
                            DrawEspGradientFillBox(dl, rc, roleOverrideColor);
                        }
                        else if (settings::box_fill_gradient) {
                            box::draw_fill_gradient(dl, rc.x0, rc.y0, rc.x1, rc.y1, roleTint(boxFill1), roleTint(boxFill2));
                        }
                        else {
                            box::draw_fill(dl, rc.x0, rc.y0, rc.x1, rc.y1, roleTint(boxFill1));
                        }
                    }
                    if (settings::box_style == 1) {
                        // Draw original corner segments; adjustable line/corner sizing below.
                        box::draw_corner(dl, rc.x0, rc.y0, rc.x1, rc.y1, drawCol, settings::box_outline, boxOutlineCol);
                    }
                    else if (esp_style.box_gradient) {
                        // Gradient mode: the gradient line itself replaces the plain
                        // box line drawn exactly at rc bounds - no offset duplicate
                        // rectangles, no position/size change. A thin dark backing
                        // line drawn at the SAME bounds (not expanded/contracted)
                        // gives the gradient line a subtle outline without the
                        // mismatched double-rect look.
                        if (settings::box_outline) {
                            const float gt = (std::max)(1.0f, floorf(esp_style.box_line_thickness + 0.5f));
                            dl->AddRect(ImVec2(rc.x0 - 1, rc.y0 - 1), ImVec2(rc.x1, rc.y1), boxOutlineCol);
                            dl->AddRect(ImVec2(rc.x0 + gt, rc.y0 + gt), ImVec2(rc.x1 - 1 - gt, rc.y1 - 1 - gt), boxOutlineCol);
                        }
                        DrawEspGradientBox(dl, rc, drawCol, esp_style.box_line_thickness, roleOverrideColor);
                    }
                    else {
                        if (settings::box_outline) {
                            dl->AddRect(ImVec2(rc.x0 - 1, rc.y0 - 1), ImVec2(rc.x1 + 1, rc.y1 + 1), boxOutlineCol);
                            dl->AddRect(ImVec2(rc.x0 + 1, rc.y0 + 1), ImVec2(rc.x1 - 1, rc.y1 - 1), boxOutlineCol);
                        }
                        dl->AddRect(ImVec2(rc.x0, rc.y0), ImVec2(rc.x1, rc.y1), drawCol, 0, 0, esp_style.box_line_thickness);
                    }
                } // 2D box styles
            }
            if (settings::health_enabled && distOk(3)) {
                ImU32 hoc = ImGui::ColorConvertFloat4ToU32(ImVec4(settings::health_outline_color[0], settings::health_outline_color[1], settings::health_outline_color[2], 1.0f));
                ImU32 hcol = ImGui::ColorConvertFloat4ToU32(ImVec4(settings::health_color[0], settings::health_color[1], settings::health_color[2], 1.0f));
                ImU32 hlow = ImGui::ColorConvertFloat4ToU32(ImVec4(settings::health_low_color[0], settings::health_low_color[1], settings::health_low_color[2], 1.0f));
                ImU32 hhigh = ImGui::ColorConvertFloat4ToU32(ImVec4(settings::health_high_color[0], settings::health_high_color[1], settings::health_high_color[2], 1.0f));
                health::draw(dl, rc, wc.hp, wc.maxHp, settings::health_outline, hoc, settings::health_gradient,
                    settings::health_text && !(esp_style.health_next_to_name && settings::name_enabled && !wc.name.empty() && distOk(4)),
                    hcol, settings::box_enabled && settings::box_outline, 1.0f, settings::health_bar_mode, hlow, hhigh);
            }
            const bool showingHealth = settings::health_enabled && distOk(3);
            const int hpPosition = showingHealth ? std::clamp(esp_style.health_position, 0, 3) : -1;
            const float hpThickness = std::round((std::max)(1.0f, esp_style.health_thickness));
            const float hpOutline = (showingHealth && settings::health_outline) ? 1.0f : 0.0f;
            const float boxOutline = (settings::box_enabled && settings::box_outline) ? 1.0f : 0.0f;
            // Match health::draw's exact horizontal gap and pixel-aligned bar bounds.
            const float horizontalGap = (std::max)(2.0f, 2.0f + boxOutline);
            const float barTop = std::floor(rc.y0 - horizontalGap - hpThickness) - hpOutline;
            const float barBottom = std::ceil(rc.y1 + horizontalGap) + hpThickness + hpOutline;
            const float sideBarRight = std::floor(rc.x0 - boxOutline - 1.0f - hpOutline);
            const float sideBarLeftEdge = sideBarRight - hpThickness - hpOutline;
            const float sideBarLeft = std::floor(rc.x1 + 1.0f + boxOutline);
            const float sideBarRightEdge = sideBarLeft + hpThickness + hpOutline;
            // Exactly 2px between the healthbar outer edge and the adjacent text.
            float topTextY = hpPosition == 0 ? barTop - 2.0f : rc.y0 - 3.0f;
            float bottomTextY = hpPosition == 3 ? barBottom + 2.0f : rc.y1 + 3.0f;
            float leftTextY = rc.y0, rightTextY = rc.y0;
            auto placeText = [&](int which, const ImVec2& size) -> ImVec2 {
                const int lane = std::clamp(esp_style.text_position[which], 0, 3);
                const float stackGap = 1.0f;
                if (lane == 0) {
                    topTextY -= size.y;
                    const ImVec2 p(rc.x0 + (rc.x1 - rc.x0 - size.x) * .5f, topTextY);
                    topTextY -= stackGap;
                    return p;
                }
                if (lane == 3) {
                    const ImVec2 p(rc.x0 + (rc.x1 - rc.x0 - size.x) * .5f, bottomTextY);
                    bottomTextY += size.y + stackGap;
                    return p;
                }
                if (lane == 1) {
                    const ImVec2 p((hpPosition == 1 ? sideBarLeftEdge - 2.0f : rc.x0 - 2.0f) - size.x, leftTextY);
                    leftTextY += size.y + stackGap;
                    return p;
                }
                const ImVec2 p(hpPosition == 2 ? sideBarRightEdge + 2.0f : rc.x1 + 2.0f, rightTextY);
                rightTextY += size.y + stackGap;
                return p;
                };
            const bool drawName = settings::name_enabled && !wc.name.empty() && distOk(4);
            float nameTopY = rc.y0 - 3.0f;
            if (drawName)
            {
                ImU32 nameCol = roleTint(ImGui::ColorConvertFloat4ToU32(ImVec4(settings::name_color[0], settings::name_color[1], settings::name_color[2], settings::name_color[3])));
                ImU32 nameOutlineCol = ImGui::ColorConvertFloat4ToU32(ImVec4(settings::name_outline_color[0], settings::name_outline_color[1], settings::name_outline_color[2], 1.0f));
                ImFont* nameFont = ResolveEspFont(esp_style.text_el[0].font, g_espNameFont ? g_espNameFont : verdana);
                float fontSize = esp_style.name_font_size;
                std::string measuredName = wc.name;
                const int nameCase = esp_style.text_el[0].tcase;
                if (nameCase == 1)
                    for (char& ch : measuredName) ch = (char)std::toupper((unsigned char)ch);
                else if (nameCase == 2)
                    for (char& ch : measuredName) ch = (char)std::tolower((unsigned char)ch);
                const bool badge = esp_style.health_next_to_name && showingHealth;
                char hpLabel[32]{};
                float hpFraction = 1.0f;
                if (badge) {
                    const int hp = (int)std::round((std::max)(0.f, wc.hp));
                    const int maxHealth = (int)std::round((std::max)(1.f, wc.maxHp));
                    hpFraction = std::clamp(wc.hp / (float)maxHealth, 0.f, 1.f);
                    const int suffix = settings::health_suffix_mode;
                    snprintf(hpLabel, sizeof(hpLabel), suffix == 0 ? "%dHP" : suffix == 1 ? "%d%%" : "%d",
                        suffix == 1 ? (int)std::round(100.f * hpFraction) : hp);
                }
                // Measure separately so the HP digits can have a different color.
                const ImVec2 nameSize = nameFont->CalcTextSizeA(fontSize, FLT_MAX, 0.f, measuredName.c_str());
                const ImVec2 hpSize = badge ? nameFont->CalcTextSizeA(fontSize, FLT_MAX, 0.f, hpLabel) : ImVec2(0.f, 0.f);
                const float gap = badge ? 7.f : 0.f;
                const float heartSize = (badge && esp_style.health_name_show_heart)
                    ? std::clamp(fontSize * .82f, 8.f, 18.f) : 0.f;
                const float heartExtra = heartSize > 0.f ? heartSize + 7.f : 0.f;
                const float extra = gap + hpSize.x + heartExtra;
                const ImVec2 p = placeText(0, EspReservedTextSize(nameSize, 0, extra, badge));
                const float tx = p.x, ty = p.y;
                nameTopY = topTextY;
                DrawVisualText(dl, nameFont, fontSize, tx, ty, nameCol, settings::name_outline,
                    nameOutlineCol, wc.name.c_str(), false, 0, extra, badge);
                if (badge) {
                    const float pad = EspTextPadding(0, true);
                    const ImVec2 hpPos(std::floor(tx + pad + nameSize.x + gap), std::floor(ty + pad));
                    const ImU32 hpCol = esp_style.health_name_dynamic_color
                        ? EspMixColor(EspColor(settings::health_low_color),
                            EspColor(settings::health_high_color), hpFraction)
                        : nameCol;
                    // Same decoration as name, but no second background or gradient.
                    const float thick = (std::max)(1.f, esp_style.text_outline_thickness);
                    if (esp_style.text_deco[0] == 1)
                        dl->AddText(nameFont, fontSize, ImVec2(hpPos.x + thick, hpPos.y + thick),
                            IM_COL32(0, 0, 0, 175), hpLabel);
                    else if (esp_style.text_deco[0] == 0 && settings::name_outline) {
                        for (int d = 1; d <= (int)thick; ++d) {
                            dl->AddText(nameFont, fontSize, ImVec2(hpPos.x - d, hpPos.y), nameOutlineCol, hpLabel);
                            dl->AddText(nameFont, fontSize, ImVec2(hpPos.x + d, hpPos.y), nameOutlineCol, hpLabel);
                            dl->AddText(nameFont, fontSize, ImVec2(hpPos.x, hpPos.y - d), nameOutlineCol, hpLabel);
                            dl->AddText(nameFont, fontSize, ImVec2(hpPos.x, hpPos.y + d), nameOutlineCol, hpLabel);
                        }
                    }
                    dl->AddText(nameFont, fontSize, hpPos, hpCol, hpLabel);
                    if (heartSize > 0.f) {
                        const ImVec2 center(std::floor(hpPos.x + hpSize.x + 4.f + heartSize * .5f),
                            std::floor(hpPos.y + nameSize.y * .52f));
                        EspFilledHeart(dl, center, heartSize, EspColor(esp_style.health_heart_color));
                    }
                }
            }
            // Place the avatar ABOVE the rendered name, or above the box if
            // names are hidden. It no longer overlaps the first line of text.
            if (esp_style.avatar_enabled && !oversize && distOk(4))
                DrawEspAvatar(dl, wc, rc, nameTopY - 3.0f, roleOverrideColor);
            if (settings::skeleton_enabled && distOk(2))
            {
                const float baseThick = esp_style.skeleton_thickness * distScale;
                const float outlineThick = (std::max)(baseThick + 0.5f * distScale, esp_style.skeleton_outline_thickness * distScale);
                const ImDrawListFlags prevSkelFlags = dl->Flags;
                dl->Flags &= ~ImDrawListFlags_AntiAliasedLines;
                dl->Flags &= ~ImDrawListFlags_AntiAliasedLinesUseTex;
                if (wc.isR6)
                {
                    skeleton::pose_r6 pose{};
                    pose.head = wc.head;
                    pose.torso = wc.torso.x != 0 ? wc.torso : wc.root;
                    if (wc.leftArm.x != 0) { pose.arm_l = wc.leftArm; pose.has_arm_l = true; }
                    if (wc.rightArm.x != 0) { pose.arm_r = wc.rightArm; pose.has_arm_r = true; }
                    if (wc.leftLeg.x != 0) { pose.leg_l = wc.leftLeg; pose.has_leg_l = true; }
                    if (wc.rightLeg.x != 0) { pose.leg_r = wc.rightLeg; pose.has_leg_r = true; }
                    if (wc.hasTorsoFrame) { pose.torsoFrame = wc.torsoFrame; pose.has_torsoFrame = true; }
                    // Rotated R6 parts determine their own top/bottom bone points.
                    // Reuse the same per-player part cache as 3D boxes and chams.
                    auto limbPoints = [&](std::uintptr_t primitive, int partIndex,
                        math::vec3& pointTop, math::vec3& pointBottom, bool& available) {
                            if (!primitive || !g_proc) return;
                            cham_detail::CachedPartGeometry scratch{};
                            auto& geo = wc.playerAddr
                                ? cham_detail::g_playerGeometry[wc.playerAddr].parts[(size_t)partIndex]
                                : scratch;
                            if (!cham_detail::refresh_part(geo, primitive, now)) return;
                            // Sign ordering in refresh_part: top corners are 2,3,6,7.
                            pointTop = (geo.corners[2] + geo.corners[3] + geo.corners[6] + geo.corners[7]) * 0.25f;
                            pointBottom = (geo.corners[0] + geo.corners[1] + geo.corners[4] + geo.corners[5]) * 0.25f;
                            const math::vec3 axis = pointTop - pointBottom;
                            const float axisLen = axis.length();
                            if (axisLen > 0.4f) {
                                const math::vec3 inset = axis * (0.2f / axisLen);
                                pointTop = pointTop - inset;
                                pointBottom = pointBottom + inset;
                                available = true;
                            }
                        };
                    limbPoints(wc.lc.leftArmPrim, 2, pose.arm_l_top, pose.arm_l_bottom, pose.has_arm_l_points);
                    limbPoints(wc.lc.rightArmPrim, 3, pose.arm_r_top, pose.arm_r_bottom, pose.has_arm_r_points);
                    limbPoints(wc.lc.leftLegPrim, 4, pose.leg_l_top, pose.leg_l_bottom, pose.has_leg_l_points);
                    limbPoints(wc.lc.rightLegPrim, 5, pose.leg_r_top, pose.leg_r_bottom, pose.has_leg_r_points);
                    auto out = skeleton::build_r6(pose, view, fw, fh);
                    if (esp_style.skeleton_glow) for (int i = 0;i < out.count;++i)
                        EspSoftLine(dl, ImVec2(out.items[i].a.x, out.items[i].a.y), ImVec2(out.items[i].b.x, out.items[i].b.y), roleTint(EspColor(esp_style.skeleton_glow_color)), baseThick, esp_style.skeleton_glow_size);
                    if (settings::skeleton_outline) for (int i = 0;i < out.count;++i) dl->AddLine(ImVec2(out.items[i].a.x, out.items[i].a.y), ImVec2(out.items[i].b.x, out.items[i].b.y), skelOutlineCol, outlineThick);
                    for (int i = 0;i < out.count;++i) dl->AddLine(ImVec2(out.items[i].a.x, out.items[i].a.y), ImVec2(out.items[i].b.x, out.items[i].b.y), roleTint(skelCol), baseThick);
                }
                else
                {
                    skeleton::pose_r15 pose{};
                    pose.head = wc.head;
                    pose.upper = wc.upper.x != 0 ? wc.upper : wc.root;
                    pose.lower = wc.lower;
                    pose.has_lower = wc.hasLower;
                    if (pose.lower.x == 0) pose.lower = pose.upper;
                    pose.l_upArm = wc.leftUpperArm;
                    pose.r_upArm = wc.rightUpperArm;
                    pose.l_lowArm = wc.leftLowerArm;
                    pose.r_lowArm = wc.rightLowerArm;
                    pose.hand_l = wc.leftHand;
                    pose.hand_r = wc.rightHand;
                    pose.l_upLeg = wc.leftUpperLeg;
                    pose.r_upLeg = wc.rightUpperLeg;
                    pose.l_lowLeg = wc.leftLowerLeg;
                    pose.r_lowLeg = wc.rightLowerLeg;
                    pose.foot_l = wc.leftFoot;
                    pose.foot_r = wc.rightFoot;
                    pose.elbow_l = pose.l_lowArm;
                    pose.elbow_r = pose.r_lowArm;
                    pose.knee_l = pose.l_lowLeg;
                    pose.knee_r = pose.r_lowLeg;
                    if (pose.hand_l.x == 0 && pose.l_lowArm.x != 0) pose.hand_l = pose.l_lowArm;
                    else if (pose.hand_l.x == 0 && pose.l_upArm.x != 0) pose.hand_l = pose.l_upArm;
                    if (pose.hand_r.x == 0 && pose.r_lowArm.x != 0) pose.hand_r = pose.r_lowArm;
                    else if (pose.hand_r.x == 0 && pose.r_upArm.x != 0) pose.hand_r = pose.r_upArm;
                    if (pose.foot_l.x == 0 && pose.l_lowLeg.x != 0) pose.foot_l = pose.l_lowLeg;
                    else if (pose.foot_l.x == 0 && pose.l_upLeg.x != 0) pose.foot_l = pose.l_upLeg;
                    if (pose.foot_r.x == 0 && pose.r_lowLeg.x != 0) pose.foot_r = pose.r_lowLeg;
                    else if (pose.foot_r.x == 0 && pose.r_upLeg.x != 0) pose.foot_r = pose.r_upLeg;
                    auto out = skeleton::build_r15(pose, view, fw, fh);
                    if (esp_style.skeleton_glow) for (int i = 0;i < out.count;++i)
                        EspSoftLine(dl, ImVec2(out.items[i].a.x, out.items[i].a.y), ImVec2(out.items[i].b.x, out.items[i].b.y), roleTint(EspColor(esp_style.skeleton_glow_color)), baseThick, esp_style.skeleton_glow_size);
                    if (settings::skeleton_outline) for (int i = 0;i < out.count;++i) dl->AddLine(ImVec2(out.items[i].a.x, out.items[i].a.y), ImVec2(out.items[i].b.x, out.items[i].b.y), skelOutlineCol, outlineThick);
                    for (int i = 0;i < out.count;++i) dl->AddLine(ImVec2(out.items[i].a.x, out.items[i].a.y), ImVec2(out.items[i].b.x, out.items[i].b.y), roleTint(skelCol), baseThick);
                }
                dl->Flags = prevSkelFlags;
            }
            if (distOk(8)) DrawEspHeadDot(dl, wc.head, view, fw, fh, distScale, roleOverrideColor);
            ImVec2 distTs{};
            // Stacking / anti-crowd cannot silently hide the distance or tool.
            // The running baseline advances only for labels actually drawn.
            const bool crowdOk = true;
            if (settings::distance_enabled && distOk(5) && crowdOk)
            {
                char buf[32];
                if (metersDist < 10.0f) snprintf(buf, sizeof(buf), "%.1fm", metersDist);
                else snprintf(buf, sizeof(buf), "%.0fm", metersDist);
                ImFont* font = ResolveEspFont(esp_style.text_el[1].font, g_espTextFont ? g_espTextFont : (g_verdanaFont ? g_verdanaFont : ImGui::GetFont()));
                float fontSize = esp_style.distance_font_size;
                std::string measuredDistance(buf);
                if (esp_style.text_el[1].tcase == 1)
                    for (char& ch : measuredDistance) ch = (char)std::toupper((unsigned char)ch);
                else if (esp_style.text_el[1].tcase == 2)
                    for (char& ch : measuredDistance) ch = (char)std::tolower((unsigned char)ch);
                distTs = font->CalcTextSizeA(fontSize, FLT_MAX, 0.0f, measuredDistance.c_str());
                const ImVec2 p = placeText(1, EspReservedTextSize(distTs, 1));
                float tx = p.x, ty = p.y;
                ImU32 dcol = roleTint(ImGui::ColorConvertFloat4ToU32(ImVec4(settings::distance_color[0], settings::distance_color[1], settings::distance_color[2], settings::distance_color[3])));
                ImU32 doc = ImGui::ColorConvertFloat4ToU32(ImVec4(settings::distance_outline_color[0], settings::distance_outline_color[1], settings::distance_outline_color[2], 1.0f));
                DrawVisualText(dl, font, fontSize, tx, ty, dcol, settings::distance_outline, doc, buf, false, 1);

            }
            if (settings::tool_enabled && distOk(6) && crowdOk &&
                !wc.tool.empty() && wc.tool != "None" && wc.tool != "none")
            {
                bool inRange = true;
                if (settings::tool_distance_check && studsDist > settings::tool_distance_value)
                    inRange = false;
                if (inRange)
                {
                    const char* toolTxt = wc.tool.c_str();
                    ImFont* font = ResolveEspFont(esp_style.text_el[2].font, g_espTextFont ? g_espTextFont : (g_verdanaFont ? g_verdanaFont : ImGui::GetFont()));
                    float fontSize = esp_style.tool_font_size;
                    std::string measuredTool(toolTxt);
                    if (esp_style.text_el[2].tcase == 1)
                        for (char& ch : measuredTool) ch = (char)std::toupper((unsigned char)ch);
                    else if (esp_style.text_el[2].tcase == 2)
                        for (char& ch : measuredTool) ch = (char)std::tolower((unsigned char)ch);
                    ImVec2 ts = font->CalcTextSizeA(fontSize, FLT_MAX, 0.0f, measuredTool.c_str());
                    const ImVec2 p = placeText(2, EspReservedTextSize(ts, 2));
                    float tx = p.x, ty = p.y;
                    ImU32 tcol = roleTint(ImGui::ColorConvertFloat4ToU32(ImVec4(settings::tool_color[0], settings::tool_color[1], settings::tool_color[2], settings::tool_color[3])));
                    ImU32 tocol = ImGui::ColorConvertFloat4ToU32(ImVec4(settings::tool_outline_color[0], settings::tool_outline_color[1], settings::tool_outline_color[2], 1.0f));
                    DrawVisualText(dl, font, fontSize, tx, ty, tcol, settings::tool_outline, tocol, toolTxt, false, 2);

                }
            }
            // Draw role labels with the same font, case, gradient, backdrop and
            // positioning engine as the other ESP text elements.
            auto drawRoleLabel = [&](const char* label, const float* rgba, int styleIndex, int posIndex) {
                if (!label || !rgba) return;
                ImFont* font = ResolveEspFont(esp_style.text_el[styleIndex].font,
                    g_espTextFont ? g_espTextFont : verdana);
                const float fs = role_style::font_size[posIndex];
                std::string measured(label);
                const int cm = esp_style.text_el[styleIndex].tcase;
                if (cm == 1) for (char& ch : measured) ch = (char)std::toupper((unsigned char)ch);
                else if (cm == 2) for (char& ch : measured) ch = (char)std::tolower((unsigned char)ch);
                const ImVec2 measuredSize = EspReservedTextSize(font->CalcTextSizeA(fs, FLT_MAX, 0.f, measured.c_str()), styleIndex);
                const int lane = std::clamp(role_style::text_position[posIndex], 0, 3);
                const float roleLeftEdge = (hpPosition == 1) ? sideBarLeftEdge : rc.x0;
                const float roleRightEdge = (hpPosition == 2) ? sideBarRightEdge : rc.x1;
                ImVec2 pos{};
                if (lane == 0) {
                    topTextY -= measuredSize.y;
                    pos = ImVec2(rc.x0 + (rc.x1 - rc.x0 - measuredSize.x) * .5f, topTextY);
                    topTextY -= 2.f;
                }
                else if (lane == 3) {
                    pos = ImVec2(rc.x0 + (rc.x1 - rc.x0 - measuredSize.x) * .5f, bottomTextY);
                    bottomTextY += measuredSize.y + 2.f;
                }
                else if (lane == 1) {
                    pos = ImVec2(roleLeftEdge - 2.f - measuredSize.x, leftTextY);
                    leftTextY += measuredSize.y + 2.f;
                }
                else {
                    pos = ImVec2(roleRightEdge + 2.f, rightTextY);
                    rightTextY += measuredSize.y + 2.f;
                }
                const ImU32 color = EspColor(rgba);
                DrawVisualText(dl, font, fs, pos.x, pos.y, color, true,
                    IM_COL32(0, 0, 0, 230), label, false, styleIndex);
                };
            if ((showRoleText || (roleText && esp_style.text_el[
                playerRole == PlayerRole::Priority ? 5 : playerRole == PlayerRole::Whitelist ? 6 : 8].background))
                && roleText && roleTextColor) {
                const int idx = playerRole == PlayerRole::Priority ? 0 :
                    playerRole == PlayerRole::Whitelist ? 1 : 3;
                drawRoleLabel(roleText, roleTextColor, 5 + idx, idx);
            }
            if ((role_style::show_team_text || esp_style.text_el[7].background) && !wc.team.empty()) {
                float nativeTextColor[4]{};
                const float* teamTextColor = (role_style::team_color_enabled &&
                    EspReadTeamColor(wc.playerAddr, nativeTextColor))
                    ? nativeTextColor : role_style::team_color;
                drawRoleLabel(wc.team.c_str(), teamTextColor, 7, 2);
            }
            if (settings::flags_enabled && distOk(7) && crowdOk && (settings::flags_team || settings::flags_state || settings::flags_health))
            {
                ImFont* font = ResolveEspFont(esp_style.text_el[3].font, g_espTextFont ? g_espTextFont : (g_verdanaFont ? g_verdanaFont : ImGui::GetFont()));
                float fontSize = esp_style.team_font_size;
                float fx = 0.0f;
                float fy = 0.0f;
                if (settings::flags_team && !role_style::show_team_text && !wc.team.empty())
                {
                    float nativeFlagTeamColor[4]{};
                    // The team name uses the player's real TeamColor whenever known.
                    const ImU32 fallbackTeamText = roleTint(settings::flags_global
                        ? EspColor(settings::flags_color) : EspColor(settings::flags_team_color));
                    ImU32 fcol = EspReadTeamColor(wc.playerAddr, nativeFlagTeamColor)
                        ? EspApplyRoleColor(fallbackTeamText, nativeFlagTeamColor)
                        : fallbackTeamText;
                    ImU32 focol = settings::flags_global
                        ? ImGui::ColorConvertFloat4ToU32(ImVec4(settings::flags_outline_color[0], settings::flags_outline_color[1], settings::flags_outline_color[2], 1.0f))
                        : ImGui::ColorConvertFloat4ToU32(ImVec4(settings::flags_team_outline_color[0], settings::flags_team_outline_color[1], settings::flags_team_outline_color[2], 1.0f));
                    bool use_outline = settings::flags_global ? settings::flags_outline : settings::flags_team_outline;
                    const ImVec2 pp = placeText(3, EspReservedTextSize(font->CalcTextSizeA(fontSize, FLT_MAX, 0.0f, wc.team.c_str()), 3));
                    DrawVisualText(dl, font, fontSize, pp.x, pp.y, fcol, use_outline, focol, wc.team.c_str(), false, 3);
                }
                if (settings::flags_state && !wc.state.empty())
                {
                    ImU32 fcol = roleTint(settings::flags_global
                        ? ImGui::ColorConvertFloat4ToU32(ImVec4(settings::flags_color[0], settings::flags_color[1], settings::flags_color[2], settings::flags_color[3]))
                        : ImGui::ColorConvertFloat4ToU32(ImVec4(settings::flags_state_color[0], settings::flags_state_color[1], settings::flags_state_color[2], settings::flags_state_color[3])));
                    ImU32 focol = settings::flags_global
                        ? ImGui::ColorConvertFloat4ToU32(ImVec4(settings::flags_outline_color[0], settings::flags_outline_color[1], settings::flags_outline_color[2], 1.0f))
                        : ImGui::ColorConvertFloat4ToU32(ImVec4(settings::flags_state_outline_color[0], settings::flags_state_outline_color[1], settings::flags_state_outline_color[2], 1.0f));
                    bool use_outline = settings::flags_global ? settings::flags_outline : settings::flags_state_outline;
                    const ImVec2 pp = placeText(3, EspReservedTextSize(font->CalcTextSizeA(fontSize, FLT_MAX, 0.0f, wc.state.c_str()), 3));
                    DrawVisualText(dl, font, fontSize, pp.x, pp.y, fcol, use_outline, focol, wc.state.c_str(), false, 3);
                }
                if (settings::flags_health)
                {
                    ImU32 fcol = roleTint(settings::flags_global
                        ? ImGui::ColorConvertFloat4ToU32(ImVec4(settings::flags_color[0], settings::flags_color[1], settings::flags_color[2], settings::flags_color[3]))
                        : ImGui::ColorConvertFloat4ToU32(ImVec4(settings::flags_health_color[0], settings::flags_health_color[1], settings::flags_health_color[2], settings::flags_health_color[3])));
                    ImU32 focol = settings::flags_global
                        ? ImGui::ColorConvertFloat4ToU32(ImVec4(settings::flags_outline_color[0], settings::flags_outline_color[1], settings::flags_outline_color[2], 1.0f))
                        : ImGui::ColorConvertFloat4ToU32(ImVec4(settings::flags_health_outline_color[0], settings::flags_health_outline_color[1], settings::flags_health_outline_color[2], 1.0f));
                    bool use_outline = settings::flags_global ? settings::flags_outline : settings::flags_health_outline;
                    char buf[16];
                    snprintf(buf, sizeof(buf), "%.0f%%", (double)wc.hp);
                    if (!(esp_style.health_hide_max && wc.hp >= wc.maxHp - 0.5f)) {
                        const ImVec2 pp = placeText(3, EspReservedTextSize(font->CalcTextSizeA(fontSize, FLT_MAX, 0.0f, buf), 3));
                        DrawVisualText(dl, font, fontSize, pp.x, pp.y, fcol, use_outline, focol, buf, false, 3);
                    }
                }
            }
            if (settings::tracer_enabled && distOk(9)) {
                ImU32 tcol = roleTint(ImGui::ColorConvertFloat4ToU32(ImVec4(settings::tracer_color[0], settings::tracer_color[1], settings::tracer_color[2], settings::tracer_color[3])));
                ImU32 tocol = ImGui::ColorConvertFloat4ToU32(ImVec4(settings::tracer_outline_color[0], settings::tracer_outline_color[1], settings::tracer_outline_color[2], 1.0f));
                math::vec2 hsp;
                bool hasHead = projection::to_screen(wc.head, view, fw, fh, hsp);
                if (hasHead && hsp.x >= 0 && hsp.x <= w && hsp.y >= 0 && hsp.y <= h) {
                    tracer::draw(dl, hsp.x - 1, hsp.y - 1, hsp.x + 1, hsp.y + 1, tcol, settings::tracer_outline, tocol, settings::tracer_thickness * distScale, w, h, settings::tracer_origin);
                }
                else {
                    tracer::draw(dl, rc.x0, rc.y0, rc.x1, rc.y1, tcol, settings::tracer_outline, tocol, settings::tracer_thickness * distScale, w, h, settings::tracer_origin);
                }
            }
        }
        if (settings::aim_tracer)
        {
            math::vec3 aw{};
            if (thenwefuckin::aim::debug_target(aw))
            {
                math::vec2 asp;
                if (projection::to_screen(aw, view, fw, fh, asp)
                    && asp.x >= -100.0f && asp.x <= (float)w + 100.0f
                    && asp.y >= -100.0f && asp.y <= (float)h + 100.0f)
                {
                    float thick = settings::aim_tracer_thickness;
                    if (thick < 0.5f) thick = 0.5f;
                    if (thick > 8.0f) thick = 8.0f;
                    ImVec2 a{ (float)w * 0.5f, (float)h * 0.5f };
                    ImVec2 b{ asp.x, asp.y };
                    if (settings::aim_tracer_outline)
                    {
                        ImU32 oc = ImGui::ColorConvertFloat4ToU32(ImVec4(
                            settings::aim_tracer_outline_color[0], settings::aim_tracer_outline_color[1],
                            settings::aim_tracer_outline_color[2], 1.0f));
                        dl->AddLine(a, b, oc, thick + 1.5f);
                    }
                    ImU32 tc = ImGui::ColorConvertFloat4ToU32(ImVec4(
                        settings::aim_tracer_color[0], settings::aim_tracer_color[1],
                        settings::aim_tracer_color[2], 1.0f));
                    dl->AddLine(a, b, tc, thick);
                    dl->AddCircleFilled(b, 3.0f, tc);
                }
            }
        }
        if (settings::oof_enabled) {
            auto drawOofExtra = [&](WorldCache& wc2) {
                using PlayerRole = thenwefuckin::visual::players::friends::PlayerRole;
                PlayerRole extraRole = players::friends::get_role(wc2.playerAddr, (uint64_t)wc2.userId);
                if (thenwefuckin::settings::is_priority_uid(wc2.userId))
                    extraRole = PlayerRole::Priority;

                const float* extraTint = nullptr;
                if (extraRole == PlayerRole::Priority && role_style::priority_override)
                    extraTint = role_style::priority_color;
                else if (extraRole == PlayerRole::Whitelist && role_style::whitelist_override)
                    extraTint = role_style::whitelist_color;
                float extraTeamColor[4]{};
                if (!extraTint && role_style::team_color_enabled && !wc2.team.empty())
                    extraTint = EspReadTeamColor(wc2.playerAddr, extraTeamColor)
                    ? extraTeamColor : role_style::team_color;

                auto offRoleTint = [&](ImU32 base) {
                    return EspApplyRoleColor(base, extraTint);
                    };

                math::vec4 clip = view.transform(wc2.head);
                float cx = w * 0.5f, cy = h * 0.5f;
                if (clip.w < 0.1f) { clip.x = -clip.x; clip.y = -clip.y; }
                float inv = 1.0f / (fabsf(clip.w) < 0.001f ? 0.001f : clip.w);
                float nx = clip.x * inv; float ny = clip.y * inv;
                float sx = (w * 0.5f * nx) + cx; float sy = -(h * 0.5f * ny) + cy;
                float dx = sx - cx, dy = sy - cy;
                if (clip.w < 0.1f) { dx = -dx; dy = -dy; }
                float len = sqrtf(dx * dx + dy * dy); if (len < 1) return;
                dx /= len; dy /= len;
                float ex = cx + dx * settings::oof_radius;
                float ey = cy + dy * settings::oof_radius;
                ex = std::clamp(ex, 30.0f, (float)w - 30.0f); ey = std::clamp(ey, 30.0f, (float)h - 30.0f);
                ImFont* f = g_verdanaSmallFont ? g_verdanaSmallFont : (g_verdanaFont ? g_verdanaFont : ImGui::GetFont());
                float fs = 10.0f;
                float yOff = 0;
                float inwardX = -dx * 18.0f;
                float inwardY = -dy * 18.0f;
                float baseX = std::floor(ex + inwardX);
                float baseY = std::floor(ey + inwardY);
                if (settings::oof_avatar) {
                    constexpr float rad = 8.0f;
                    const ImVec2 avPos(baseX, baseY);
                    if (ID3D11Device* device = Overlay::GetDeviceStatic()) {
                        AvatarLoader::RequestAvatar(wc2.userId, device);
                        if (auto* texture = AvatarLoader::GetAvatar(wc2.userId))
                            dl->AddImageRounded((ImTextureID)texture,
                                ImVec2(baseX - rad, baseY - rad), ImVec2(baseX + rad, baseY + rad),
                                ImVec2(0, 0), ImVec2(1, 1), IM_COL32(255, 255, 255, 255), rad, 0);
                        else
                            dl->AddCircleFilled(avPos, rad, IM_COL32(55, 55, 55, 220), 24);
                    }
                    else dl->AddCircleFilled(avPos, rad, IM_COL32(55, 55, 55, 220), 24);
                    dl->AddCircle(avPos, rad, IM_COL32(0, 0, 0, 255), 24, 1.0f);
                    baseY += 18.0f;
                }
                if (settings::oof_names && !wc2.name.empty()) {
                    ImU32 nc = offRoleTint(ImGui::ColorConvertFloat4ToU32(ImVec4(settings::oof_name_color[0], settings::oof_name_color[1], settings::oof_name_color[2], settings::oof_name_color[3])));
                    ImVec2 ts = f->CalcTextSizeA(fs, FLT_MAX, 0.0f, wc2.name.c_str());
                    float tx = baseX - ts.x * 0.5f, ty = baseY;
                    DrawVisualText(dl, f, fs, tx, ty, nc, true, IM_COL32(0, 0, 0, 255), wc2.name.c_str());
                    baseY += 12;
                }
                if (settings::oof_health) {
                    ImU32 hc = offRoleTint(ImGui::ColorConvertFloat4ToU32(ImVec4(settings::oof_health_color[0], settings::oof_health_color[1], settings::oof_health_color[2], settings::oof_health_color[3])));
                    char buf[16]; int pct = (int)(wc2.hp / wc2.maxHp * 100 + 0.5f); snprintf(buf, sizeof(buf), "%d%%", pct);
                    ImVec2 ts = f->CalcTextSizeA(fs, FLT_MAX, 0.0f, buf);
                    float tx = baseX - ts.x * 0.5f, ty = baseY;
                    DrawVisualText(dl, f, fs, tx, ty, hc, true, IM_COL32(0, 0, 0, 255), buf);
                    baseY += 12;
                }
                if (settings::oof_distance) {
                    ImU32 dc = offRoleTint(ImGui::ColorConvertFloat4ToU32(ImVec4(settings::oof_distance_color[0], settings::oof_distance_color[1], settings::oof_distance_color[2], settings::oof_distance_color[3])));
                    float d = (wc2.root - g_ctx.local_pos).length() * 0.28f;
                    char buf[16]; snprintf(buf, sizeof(buf), "%.0fm", d);
                    ImVec2 ts = f->CalcTextSizeA(fs, FLT_MAX, 0.0f, buf);
                    float tx = baseX - ts.x * 0.5f, ty = baseY;
                    DrawVisualText(dl, f, fs, tx, ty, dc, true, IM_COL32(0, 0, 0, 255), buf);
                }
                };
            for (auto& wc2 : wcache::entries) {
                using PlayerRole = thenwefuckin::visual::players::friends::PlayerRole;
                PlayerRole offRole = players::friends::get_role(wc2.playerAddr, (uint64_t)wc2.userId);
                if (thenwefuckin::settings::is_priority_uid(wc2.userId)) offRole = PlayerRole::Priority;
                if (!EspRoleVisible(offRole)) continue;
                const float* offTint = nullptr;
                if (offRole == PlayerRole::Priority && role_style::priority_override) offTint = role_style::priority_color;
                else if (offRole == PlayerRole::Whitelist && role_style::whitelist_override) offTint = role_style::whitelist_color;
                float arrowTeamColor[4]{};
                if (!offTint && role_style::team_color_enabled && !wc2.team.empty())
                    offTint = EspReadTeamColor(wc2.playerAddr, arrowTeamColor)
                    ? arrowTeamColor : role_style::team_color;
                math::vec2 sp; bool on = projection::to_screen(wc2.head, view, fw, fh, sp);
                bool off = !on || sp.x < 0 || sp.x > w || sp.y < 0 || sp.y > h || !wc2.valid;
                if (!off) continue;
                if (wc2.head.x == 0 && wc2.head.y == 0 && wc2.head.z == 0) continue;
                ImU32 oofBaseColor = ImGui::ColorConvertFloat4ToU32(ImVec4(settings::oof_color[0], settings::oof_color[1], settings::oof_color[2], settings::oof_color[3]));
                ImU32 ocol = EspApplyRoleColor(oofBaseColor, offTint);
                ImU32 oocol = ImGui::ColorConvertFloat4ToU32(ImVec4(settings::oof_outline_color[0], settings::oof_outline_color[1], settings::oof_outline_color[2], 1.0f));
                if (esp_style.arrow_blink) {
                    const float blink = 0.40f + 0.60f * (0.5f + 0.5f * sinf((float)ImGui::GetTime() * esp_style.arrow_blink_speed * 6.2831853f));
                    ImVec4 a = ImGui::ColorConvertU32ToFloat4(ocol); a.w *= blink;
                    ocol = ImGui::ColorConvertFloat4ToU32(a);
                }
                oof::draw(dl, wc2.head, view, w, h, ocol, settings::oof_outline, oocol, settings::oof_size, settings::oof_radius);
                drawOofExtra(wc2);
            }
        }
    }
}

