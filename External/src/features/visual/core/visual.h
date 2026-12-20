#pragma once
// Compile visual.cpp only; this header provides the public ESP API and style.
#include "../../../menu/imgui/imgui.h"
#include "../../../utility/struct/structs.h"
#include <cstdint>
#include <vector>

namespace thenwefuckin::visual::box {
    void draw(ImDrawList* dl, float x0, float y0, float x1, float y1, ImU32 col,
        bool outline = true, ImU32 outlineCol = IM_COL32(0, 0, 0, 255));
    void draw_corner(ImDrawList* dl, float x0, float y0, float x1, float y1, ImU32 col,
        bool outline = true, ImU32 outlineCol = IM_COL32(0, 0, 0, 255));
    void draw_fill(ImDrawList* dl, float x0, float y0, float x1, float y1, ImU32 fill);
    void draw_fill_gradient(ImDrawList* dl, float x0, float y0, float x1, float y1, ImU32 top, ImU32 bottom);
}
namespace thenwefuckin::visual::health {
    void draw_bar(ImDrawList* dl, float bx0, float bx1, float by0, float by1, float frac,
        bool outline, ImU32 outlineCol, bool gradient, bool showText,
        ImU32 barCol = IM_COL32(0, 255, 0, 255), int mode = 0,
        ImU32 lowCol = IM_COL32(255, 0, 0, 255),
        ImU32 highCol = IM_COL32(0, 255, 0, 255));
    void draw(ImDrawList* dl, const data::rect& rc, float hp, float maxHp,
        bool outline, ImU32 outlineCol, bool gradient, bool showText,
        ImU32 barCol = IM_COL32(0, 255, 0, 255), bool boxOutline = false,
        float gap = 1.0f, int mode = 0,
        ImU32 lowCol = IM_COL32(255, 0, 0, 255),
        ImU32 highCol = IM_COL32(0, 255, 0, 255));
}

namespace thenwefuckin::visual {
    struct EspStyle {
        bool enabled = true;
        bool box_gradient = false;
        float box_gradient_angle = 90.0f;
        float box_gradient_end[4] = { 0.30f, 0.75f, 1.0f, 1.0f };
        bool box_gradient_animated = false;
        float box_gradient_speed = 1.0f;
        float box_line_thickness = 1.0f;
        float box_corner_length = 0.25f;
        bool box_glow = false;
        float box_glow_size = 4.0f;
        // Retained for backwards compatibility with older configs. Glow now tracks the stroke.
        float box_glow_color[4] = { 1.0f, 0.24f, 0.64f, 0.55f };

        bool chams = false;
        // 0 = raw 3D edges, 1 = per-part silhouette, 2 = unified outline
        int chams_mode = 2;
        bool chams_fill = false;
        float chams_color[4] = { 1.0f, 0.35f, 0.67f, 1.0f };
        float chams_fill_color[4] = { 1.0f, 0.35f, 0.67f, 0.25f };
        float chams_thickness = 1.5f;
        bool chams_glow = false;
        float chams_glow_size = 4.0f;

        float skeleton_thickness = 1.5f;
        float skeleton_outline_thickness = 2.5f;
        bool skeleton_glow = false;
        float skeleton_glow_size = 4.0f;
        float skeleton_glow_color[4] = { 1.0f, 0.35f, 0.67f, 0.45f };

        // Text lanes: 0=top, 1=left, 2=right, 3=bottom.
        int text_position[4] = { 0, 3, 3, 2 }; // name, distance, tool, flags
        int health_position = 1; // 0=top, 1=left, 2=right, 3=bottom
        // Health number + colored heart are attached to the name in one backdrop.
        bool health_next_to_name = false;
        bool health_name_dynamic_color = true;
        bool health_name_show_heart = true;
        float health_heart_color[4] = { 1.0f, 0.12f, 0.18f, 1.0f };
        float health_thickness = 3.0f;
        bool text_gradient = false;
        float text_gradient_end[4] = { 1.0f, 0.35f, 0.67f, 1.0f };
        int text_case = 1;
        int name_text_case = 0;
        bool text_shadow = false;
        float text_outline_thickness = 1.0f;

        float name_font_size = 13.0f;
        float distance_font_size = 13.0f;
        float tool_font_size = 13.0f;
        float team_font_size = 13.0f;
        float health_font_size = 13.0f;

        // 0=name, 1=distance, 2=tool, 3=flags, 4=health, 5=priority, 6=whitelist, 7=team, 8=friend
        struct TextStyle {
            int font = 0;
            bool background = false;
            float background_color[4] = { 0.07f, 0.055f, 0.09f, 0.79f };
            bool background_glow = false;
            float background_glow_color[4] = { 1.0f, 0.38f, 0.65f, 0.55f };
            float background_glow_size = 4.0f;
            bool gradient = false;
            float color_end[4] = { 1.0f, 0.35f, 0.67f, 1.0f };
            bool animated = false;
            float speed = 1.0f;
            int tcase = 1;
        };
        TextStyle text_el[9]{};
        EspStyle() { text_el[0].tcase = 0; }
        bool health_hide_max = false;
        bool health_glow = false;
        bool health_glow_match_bar = true;
        float health_glow_color[4] = { 0.2f, 1.0f, 0.3f, 0.6f };
        float health_glow_size = 4.0f;
        // box, chams, skeleton, health, name, distance, tool, flags, headdot, tracer
        bool dist_on[10]{};
        float dist_max[10] = { 500,500,500,500,500,500,500,500,500,500 };

        bool tracer_glow = false;
        float tracer_glow_color[4] = { 1.0f, 0.35f, 0.67f, 0.45f };
        float tracer_glow_size = 5.0f;
        bool arrow_blink = false;
        float arrow_blink_speed = 2.0f;

        // Fill independent of the box stroke, normalized in box coordinates.
        bool box_fill_grad = false;
        float box_fill_grad_top[4] = { 1.0f, 0.35f, 0.67f, 0.25f };
        float box_fill_grad_bottom[4] = { 0.30f, 0.75f, 1.0f, 0.25f };

        bool corner_glow = false;
        float corner_glow_size = 4.0f;
        float corner_glow_color[4] = { 1.0f, 0.24f, 0.64f, 0.55f };
        bool corner_gradient = false;
        float corner_gradient_end[4] = { 0.30f, 0.75f, 1.0f, 1.0f };

        // 0 = circular ring, 1 = crosshair. Uses the existing head-dot color.
        int headdot_style = 0;
        bool headdot_glow = false;
        float headdot_glow_size = 4.0f;

        int text_deco[9]{}; // 0=outline, 1=shadow, 2=none
        bool avatar_enabled = false;
        float avatar_size = 26.0f;
        bool avatar_glow = false;
        float avatar_glow_size = 4.0f;
        float avatar_glow_color[4] = { 1.0f, 0.24f, 0.64f, 0.55f };
        bool avatar_outline = true;
        float avatar_outline_color[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
        float avatar_bg_color[4] = { 0.08f, 0.08f, 0.08f, 0.85f };
        bool player_list_avatars = true; // additional list-only toggle
    };

    inline EspStyle esp_style{};
    void render(ImDrawList* dl, int w, int h);
    void on_game_joined();
}

// Asynchronous Roblox headshot -> Direct3D 11 ImGui texture loader.
// Include from visual.cpp and player-list UI, compile as C++17 or newer.
// D3D device is retained while background requests run. A call to Clear()
// invalidates in-flight downloads and releases textures between sessions.
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <Windows.h>
#include <winhttp.h>
#include <d3d11.h>
#include <gdiplus.h>
#include <objidl.h>
#include <algorithm>
#include <chrono>
#include <cstdint>
#include <cstring>
#include <cwchar>
#include <memory>
#include <mutex>
#include <string>
#include <thread>
#include <unordered_map>
#include <unordered_set>
#include <vector>

#pragma comment(lib, "winhttp.lib")
#pragma comment(lib, "gdiplus.lib")
#pragma comment(lib, "ole32.lib")

namespace AvatarLoader {
    inline std::unordered_map<int64_t, ID3D11ShaderResourceView*> g_avatarCache;
    inline std::unordered_set<int64_t> g_avatarPending;
    inline std::unordered_map<int64_t, std::chrono::steady_clock::time_point> g_avatarRetryAfter;
    inline std::mutex g_avatarMutex;
    inline uint64_t g_generation = 0;
    inline std::once_flag g_gdiplusOnce;
    inline ULONG_PTR g_gdiplusToken = 0;
    inline bool g_gdiplusReady = false;

    inline bool Initialize() {
        std::call_once(g_gdiplusOnce, [] {
            Gdiplus::GdiplusStartupInput startup;
            g_gdiplusReady = Gdiplus::GdiplusStartup(&g_gdiplusToken, &startup, nullptr) == Gdiplus::Ok;
            });
        return g_gdiplusReady;
    }

    inline bool FetchHttps(const std::wstring& host, const std::wstring& path,
        std::vector<BYTE>& out, size_t maxBytes) {
        // No TLS certificate bypass: thumbnails and CDN textures are untrusted bytes.
        HINTERNET session = WinHttpOpen(L"ESPAvatar/2.0",
            WINHTTP_ACCESS_TYPE_DEFAULT_PROXY,
            WINHTTP_NO_PROXY_NAME, WINHTTP_NO_PROXY_BYPASS, 0);
        if (!session) return false;
        WinHttpSetTimeouts(session, 5000, 5000, 5000, 7000);
        HINTERNET connect = WinHttpConnect(session, host.c_str(), INTERNET_DEFAULT_HTTPS_PORT, 0);
        if (!connect) { WinHttpCloseHandle(session); return false; }
        HINTERNET request = WinHttpOpenRequest(connect, L"GET", path.c_str(), nullptr,
            WINHTTP_NO_REFERER, WINHTTP_DEFAULT_ACCEPT_TYPES, WINHTTP_FLAG_SECURE);
        bool ok = false;
        if (request && WinHttpSendRequest(request, WINHTTP_NO_ADDITIONAL_HEADERS, 0,
            WINHTTP_NO_REQUEST_DATA, 0, 0, 0) && WinHttpReceiveResponse(request, nullptr)) {
            DWORD status = 0, len = sizeof(status);
            if (WinHttpQueryHeaders(request, WINHTTP_QUERY_STATUS_CODE | WINHTTP_QUERY_FLAG_NUMBER,
                WINHTTP_HEADER_NAME_BY_INDEX, &status, &len, WINHTTP_NO_HEADER_INDEX)
                && status == 200) {
                ok = true;
                for (;;) {
                    DWORD available = 0;
                    if (!WinHttpQueryDataAvailable(request, &available)) { ok = false; break; }
                    if (available == 0) break;
                    if (static_cast<size_t>(available) > maxBytes - out.size()) { ok = false; break; }
                    const size_t oldSize = out.size();
                    out.resize(oldSize + available);
                    DWORD got = 0;
                    if (!WinHttpReadData(request, out.data() + oldSize, available, &got) || !got) {
                        out.resize(oldSize); ok = false; break;
                    }
                    out.resize(oldSize + got);
                }
                ok = ok && !out.empty();
            }
        }
        if (request) WinHttpCloseHandle(request);
        WinHttpCloseHandle(connect);
        WinHttpCloseHandle(session);
        if (!ok) out.clear();
        return ok;
    }

    inline std::wstring ParseImageUrl(const std::string& json) {
        // Roblox returns {"data":[{"imageUrl":"https://tr.rbxcdn.com/..."}]}.
        // A pending thumbnail has a null/empty URL and is retried after a delay.
        const std::string key = "\"imageUrl\"";
        auto i = json.find(key);
        if (i == std::string::npos) return {};
        i = json.find(':', i + key.size());
        if (i == std::string::npos) return {};
        i = json.find('"', i + 1);
        if (i == std::string::npos) return {};
        const auto j = json.find('"', i + 1);
        if (j == std::string::npos || j <= i + 1) return {};
        const std::string value = json.substr(i + 1, j - (i + 1));
        return std::wstring(value.begin(), value.end());
    }

    inline bool SplitTrustedUrl(const std::wstring& url, std::wstring& host,
        std::wstring& path) {
        if (url.rfind(L"https://", 0) != 0) return false;
        const size_t start = 8;
        const size_t slash = url.find(L'/', start);
        if (slash == std::wstring::npos) return false;
        host = url.substr(start, slash - start);
        path = url.substr(slash);
        if (host.empty() || host.find_first_of(L"@:\\?#") != std::wstring::npos) return false;
        constexpr wchar_t suffix[] = L".rbxcdn.com";
        return host == L"rbxcdn.com" ||
            (host.size() > wcslen(suffix) &&
                host.compare(host.size() - wcslen(suffix), wcslen(suffix), suffix) == 0);
    }

    inline ID3D11ShaderResourceView* CreateTextureFromPng(ID3D11Device* device,
        const std::vector<BYTE>& bytes) {
        if (!device || bytes.empty() || !Initialize()) return nullptr;
        HGLOBAL hmem = GlobalAlloc(GMEM_MOVEABLE, bytes.size());
        if (!hmem) return nullptr;
        void* dst = GlobalLock(hmem);
        if (!dst) { GlobalFree(hmem); return nullptr; }
        memcpy(dst, bytes.data(), bytes.size());
        GlobalUnlock(hmem);
        IStream* stream = nullptr;
        if (FAILED(CreateStreamOnHGlobal(hmem, TRUE, &stream)) || !stream) {
            GlobalFree(hmem); return nullptr;
        }
        // Keep the source stream alive until Bitmap is entirely decoded.
        std::unique_ptr<Gdiplus::Bitmap> bmp(Gdiplus::Bitmap::FromStream(stream));
        if (!bmp || bmp->GetLastStatus() != Gdiplus::Ok) {
            bmp.reset(); stream->Release(); return nullptr;
        }
        const UINT w = bmp->GetWidth(), h = bmp->GetHeight();
        // The API requests 150px headshots, but reject unexpectedly huge decodes.
        if (!w || !h || w > 1024 || h > 1024) {
            bmp.reset(); stream->Release(); return nullptr;
        }
        Gdiplus::Rect area(0, 0, static_cast<INT>(w), static_cast<INT>(h));
        Gdiplus::BitmapData bits{};
        if (bmp->LockBits(&area, Gdiplus::ImageLockModeRead,
            PixelFormat32bppARGB, &bits) != Gdiplus::Ok) {
            bmp.reset(); stream->Release(); return nullptr;
        }
        std::vector<BYTE> pixels(static_cast<size_t>(w) * h * 4);
        const auto* src = static_cast<const BYTE*>(bits.Scan0);
        for (UINT y = 0; y < h; ++y) {
            const BYTE* row = bits.Stride >= 0
                ? src + static_cast<size_t>(y) * bits.Stride
                : src + static_cast<size_t>(h - 1 - y) * static_cast<size_t>(-bits.Stride);
            for (UINT x = 0; x < w; ++x) {
                const size_t o = (static_cast<size_t>(y) * w + x) * 4;
                const auto* px = row + static_cast<size_t>(x) * 4;
                pixels[o + 0] = px[2]; pixels[o + 1] = px[1];
                pixels[o + 2] = px[0]; pixels[o + 3] = px[3];
            }
        }
        bmp->UnlockBits(&bits);
        bmp.reset();
        stream->Release();
        D3D11_TEXTURE2D_DESC desc{};
        desc.Width = w; desc.Height = h;
        desc.MipLevels = desc.ArraySize = 1;
        desc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
        desc.SampleDesc.Count = 1;
        desc.Usage = D3D11_USAGE_DEFAULT;
        desc.BindFlags = D3D11_BIND_SHADER_RESOURCE;
        D3D11_SUBRESOURCE_DATA init{};
        init.pSysMem = pixels.data(); init.SysMemPitch = w * 4;
        ID3D11Texture2D* texture = nullptr;
        if (FAILED(device->CreateTexture2D(&desc, &init, &texture)) || !texture) return nullptr;
        ID3D11ShaderResourceView* srv = nullptr;
        device->CreateShaderResourceView(texture, nullptr, &srv);
        texture->Release();
        return srv;
    }

    inline void RequestAvatar(int64_t userId, ID3D11Device* device) {
        if (userId <= 0 || !device) return;
        uint64_t gen = 0;
        {
            std::lock_guard<std::mutex> lock(g_avatarMutex);
            if (g_avatarCache.count(userId) || g_avatarPending.count(userId)) return;
            auto retry = g_avatarRetryAfter.find(userId);
            if (retry != g_avatarRetryAfter.end() &&
                std::chrono::steady_clock::now() < retry->second) return;
            g_avatarPending.insert(userId);
            gen = g_generation;
        }
        device->AddRef();
        std::thread([userId, device, gen]() {
            ID3D11ShaderResourceView* srv = nullptr;
            try {
                std::vector<BYTE> json;
                const std::wstring api = L"/v1/users/avatar-headshot?userIds=" +
                    std::to_wstring(userId) + L"&size=150x150&format=Png&isCircular=false";
                if (FetchHttps(L"thumbnails.roblox.com", api, json, 128 * 1024)) {
                    const std::wstring url = ParseImageUrl(std::string(json.begin(), json.end()));
                    std::wstring host, path;
                    if (SplitTrustedUrl(url, host, path)) {
                        std::vector<BYTE> png;
                        if (FetchHttps(host, path, png, 4 * 1024 * 1024))
                            srv = CreateTextureFromPng(device, png);
                    }
                }
            }
            catch (...) { /* Retry later instead of terminating the host. */ }
            {
                std::lock_guard<std::mutex> lock(g_avatarMutex);
                if (gen == g_generation) {
                    if (srv) {
                        g_avatarCache[userId] = srv;
                        g_avatarRetryAfter.erase(userId);
                    }
                    else {
                        g_avatarRetryAfter[userId] = std::chrono::steady_clock::now() +
                            std::chrono::seconds(10);
                    }
                    g_avatarPending.erase(userId);
                    srv = nullptr; // ownership transferred to cache
                }
            }
            if (srv) srv->Release();
            device->Release();
            }).detach();
    }

    // Use only on the UI/render thread. The returned pointer is owned by the cache.
    inline ID3D11ShaderResourceView* GetAvatar(int64_t userId) {
        std::lock_guard<std::mutex> lock(g_avatarMutex);
        const auto it = g_avatarCache.find(userId);
        return it == g_avatarCache.end() ? nullptr : it->second;
    }
    inline bool IsPending(int64_t userId) {
        std::lock_guard<std::mutex> lock(g_avatarMutex);
        return g_avatarPending.count(userId) != 0;
    }
    // Call from the render thread on game change / before D3D device destruction.
    inline void Clear() {
        std::lock_guard<std::mutex> lock(g_avatarMutex);
        ++g_generation;
        for (auto& pair : g_avatarCache) if (pair.second) pair.second->Release();
        g_avatarCache.clear();
        g_avatarRetryAfter.clear();
        g_avatarPending.clear();
    }
}

#include "../../../utility/cache/cache.h"
#include "../../../utility/cache/math.h"
#include "../../../menu/overlay/settings.h"
#include <vector>
#include <string>
#include <queue>
#include <chrono>
namespace thenwefuckin::world
{
    struct Entry
    {
        std::string name;
        math::vec3 pos{};
        math::vec3 headPos{};
        math::vec3 rootPos{};
        float dist = 0.0f;
        int idx = -1;
        bool plant = false;
        bool bots = false;
        bool animal = false;
        bool tool = false;
        bool crate = false;
        bool keycard = false;
        float hp = 0.0f;
        float maxHp = 0.0f;
        bool hpValid = false;
        std::uintptr_t humanoid = 0;
        std::uintptr_t inst = 0;
        std::uintptr_t headPart = 0;
        std::uintptr_t rootPart = 0;
        std::uintptr_t headPrim = 0;
        std::uintptr_t rootPrim = 0;
        std::uintptr_t torsoPrim = 0;
        std::uintptr_t hpValue = 0;
        std::uintptr_t maxHpValue = 0;
        bool hpValueIsInt = false;
        bool maxHpValueIsInt = false;
        std::uintptr_t armLPrim = 0;
        std::uintptr_t armRPrim = 0;
        std::uintptr_t legLPrim = 0;
        std::uintptr_t legRPrim = 0;
        bool npcR6 = true;
        int zeroStreak = 0;
    };
    inline std::vector<Entry> g_entries;
    inline std::chrono::steady_clock::time_point g_lastScan{};
    inline std::chrono::steady_clock::time_point g_lastFast{};
    inline std::queue<std::uintptr_t> g_scanQ;
    inline std::vector<Entry> g_scanOut;
    inline bool g_scanning = false;
    inline std::uintptr_t g_scanWs = 0;
    inline math::vec3 g_scanLp{};
    inline std::size_t g_scanned = 0;
    inline std::uintptr_t g_scanLocalChar = 0;
    inline constexpr std::size_t kSliceNodes = 150;
    constexpr std::size_t kMaxScan = 12000;
    constexpr std::size_t kMaxQueue = 8000;
    constexpr float kMaxDist = 20000.0f;
    inline const char* kOreNames[3] = { "Stone_Node", "Phosphate Ore", "Metal_Node" };
    inline const char* kOreDisplay[3] = { "Stone", "Phosphate", "Metal" };
    inline const char* kPlantNames[7] = { "Wool Plant", "Blueberry Plant", "Raspberry Plant", "Lemon Plant", "Corn Plant", "Pumpkin Plant", "Tomato Plant" };
    inline const char* kBotsNames[4] = { "MilitaryHitbox", "ZombieHitbox", "BTR", "Heli" };
    inline const char* kBotsDisplay[4] = { "Military", "Zombie", "BTR", "Heli" };
    inline const char* kAnimalNames[3] = { "PREFAB_ANIMAL_DEER", "PREFAB_ANIMAL_WILDBOAR", "PREFAB_ANIMAL_WOLF" };
    inline const char* kAnimalDisplay[3] = { "Deer", "WildBoar", "Wolf" };
    inline const char* kToolNames[7] = { "Base Cabinet", "Small Storage Box", "Large Storage Box", "Anvil", "Furnace", "Storage Cabinet", "Sleeping Bag" };
    inline const char* kCrateNames[8] = { "Care Package", "Food Crate", "Wooden Crate", "Locked Wooden Crate", "Locked Steel Crate", "Locked Metal Crate", "Timed Crate", "Brutus Locker" };
    inline const char* kKeycardNames[5] = { "Yellow", "Purple", "Red", "Pink", "Black" };
}

#include "../../../menu/imgui/imgui.h"
namespace thenwefuckin::world
{
    bool fetch_view(math::view_matrix& out);
    void draw_text(ImDrawList* dl, ImFont* font, float x, float y, ImU32 col, const char* text);
}

#include <string>
namespace thenwefuckin::world
{
    bool match_node(const std::string& n, bool& plant, bool& bots, bool& animal, bool& tool, bool& crate, bool& keycard, int& idx);
    math::vec3 keycard_pos(node inst);
    math::vec3 instance_pos(node inst);
    math::vec3 local_anchor();
    math::vec3 part_pos(std::uintptr_t part);
    void fast_refresh();
    void full_scan();
    void refresh_entries();
    void clear_entries();
}

#include <cstdint>
struct ID3D11ShaderResourceView;
namespace thenwefuckin::visual::players::avatars
{
    ID3D11ShaderResourceView* avatar_for(long long userId);
    void clear();
}

#include <cstdint>
#include <string>

namespace thenwefuckin::visual::players::friends
{
    enum class PlayerRole : std::uint8_t
    {
        Neutral = 0,
        Friend = 1,
        Priority = 2,
        Whitelist = 3
    };

    void set_role(std::uintptr_t playerAddr, std::uintptr_t modelAddr,
        std::uint64_t userId, PlayerRole role);
    PlayerRole get_role(std::uintptr_t playerAddr, std::uint64_t userId);

    // Backwards-compatible friend helpers.
    void set_friend(std::uintptr_t playerAddr, std::uintptr_t modelAddr, bool friended);
    bool is_friend(std::uintptr_t addr);

    void set_whitelist(std::uintptr_t playerAddr, std::uintptr_t modelAddr,
        std::uint64_t userId, bool whitelisted);
    bool is_whitelisted(std::uintptr_t addr);

    // Clears transient addresses when a new game is joined, while retaining
    // UID-based roles for players seen again in the same application session.
    void clear_session();
    void clear();
    std::string serialize_user_roles();
    void deserialize_user_roles(const std::string& data);
}

#include <cstdint>

namespace thenwefuckin::visual::players::role_style
{
    // Filtering either enabled role uses OR; both checked shows both groups.
    inline bool only_priority = false;
    inline bool only_whitelist = false;
    inline bool team_color_enabled = false;
    // Team.TeamColor (BrickColor) offset, verify when Roblox updates.
    inline constexpr std::uintptr_t team_color_offset = 0xA0;
    inline bool aim_fov_follow_cursor = false;
    // Fallback only when the BrickColor cannot be read/decoded.
    inline float team_color[4] = { 1.0f, 1.0f, 1.0f, 1.0f };
    inline bool show_team_text = false;

    inline bool show_friend_text = true;
    inline float friend_color[4] = { 0.25f, 1.0f, 0.42f, 1.0f };
    inline bool show_priority_text = true;
    inline bool priority_override = false;
    inline float priority_color[4] = { 1.0f, 0.72f, 0.18f, 1.0f };
    inline bool show_whitelist_text = true;
    inline bool whitelist_override = false;
    inline float whitelist_color[4] = { 0.30f, 0.95f, 0.72f, 1.0f };

    // Priority / Whitelist / Team / Friend, in that order.
    inline float font_size[4] = { 9.f, 9.f, 9.f, 9.f };
    inline int text_position[4] = { 2, 2, 2, 2 };

    // Common TeamColor (BrickColor) values. Unknown IDs use the selected fallback.
    struct BrickRgb { int id; unsigned char r, g, b; };
    inline bool brick_color_rgb(int id, float out[4])
    {
        if (!out) return false;
        static constexpr BrickRgb colors[] = {
            {1,242,243,243},{2,161,165,162},{3,249,233,153},{5,215,197,154},
            {6,194,218,184},{9,232,186,200},{11,128,187,219},{12,203,132,66},
            {18,204,142,105},{21,196,40,28},{22,196,112,160},{23,13,105,172},
            {24,245,205,48},{25,98,71,50},{26,27,42,53},{27,109,110,108},
            {28,40,127,71},{29,161,196,140},{36,243,207,155},{37,75,151,75},
            {38,160,95,53},{39,193,202,222},{40,236,236,236},{41,205,84,75},
            {42,193,223,240},{43,123,182,232},{44,247,241,141},{45,180,210,228},
            {194,163,162,165},{199,99,95,98},{208,229,228,223},
            {217,124,156,107},{221,210,145,149},{222,146,57,120},
            {226,253,234,141},{232,243,207,155},{268,52,142,64},
            {1001,248,248,248},{1002,205,205,205},{1003,17,17,17},
            {1004,255,0,0},{1005,255,176,0},{1006,180,128,255},
            {1007,163,75,75},{1008,193,190,66},{1009,255,255,0},
            {1010,0,0,255},{1011,0,32,96},{1012,33,84,185},
            {1013,4,175,236},{1014,170,85,0},{1015,170,0,170},
            {1016,255,102,204},{1017,255,175,0},{1018,18,238,212},
            {1019,0,255,0},{1020,58,125,21},{1021,127,142,100},
            {1022,140,91,159},{1023,175,221,255},{1024,255,201,201},
            {1025,255,0,191},{1026,177,167,255},{1027,159,243,233},
            {1028,204,255,204},{1029,255,204,153},{1030,98,37,209},
            {1031,255,51,0},{1032,255,0,0}
        };
        for (const auto& c : colors) {
            if (c.id != id) continue;
            out[0] = c.r / 255.f;
            out[1] = c.g / 255.f;
            out[2] = c.b / 255.f;
            out[3] = 1.f;
            return true;
        }
        return false;
    }
}

#include "../../../menu/imgui/imgui.h"
#include <cstdint>
namespace thenwefuckin::visual::preview
{
    void render(ImDrawList* dl, ImVec2 min, ImVec2 max);
    void render_for(int64_t uid, ImDrawList* dl, ImVec2 min, ImVec2 max);
    void refresh();
}

namespace thenwefuckin::world::ambient
{
    void tick(bool on);
}

#include "../../../menu/imgui/imgui.h"
namespace thenwefuckin::animals
{
    void tick(ImDrawList* dl, int w, int h);
    void clear();
}

#include "../../../menu/imgui/imgui.h"
namespace thenwefuckin::bots
{
    void tick(ImDrawList* dl, int w, int h);
    void clear();
}

namespace thenwefuckin::world::clock
{
    void tick(bool on);
}

#include "../../../menu/imgui/imgui.h"
namespace thenwefuckin::crates
{
    void tick(ImDrawList* dl, int w, int h);
    void clear();
}

#include "../../../utility/cache/cache.h"
#include "../../../utility/cache/math.h"
#include "../../../menu/overlay/settings.h"
namespace thenwefuckin::world::env
{
    using math::vec3;
    struct lighting_backup
    {
        uintptr_t address = 0;
        float clock_time = 14.0f;
        uint32_t source = 0;
        vec3 light_direction{};
        vec3 light_color{};
        vec3 sun_position{};
        vec3 moon_position{};
        vec3 gradient_top{};
        vec3 gradient_bottom{};
        vec3 ambient{};
        vec3 outdoor_ambient{};
        vec3 color_shift_top{};
        vec3 color_shift_bottom{};
        float fog_start = 0.0f;
        float fog_end = 100000.0f;
        vec3 fog_color{};
            float exposure = 0.0f;
            float brightness = 2.0f;
            uint8_t shadows = 1;
            float shadow_soft = 0.2f;
            bool captured = false;
        };
        struct terrain_backup
        {
            uintptr_t address = 0;
            float grass = 0.0f;
            bool captured = false;
        };
    inline uintptr_t s_lightingAddress = 0;
    inline lighting_backup s_backup{};
    inline uintptr_t s_terrainAddress = 0;
    inline terrain_backup s_terrainBackup{};
    inline bool s_clockActive = false;
    inline bool s_brightnessActive = false;
    inline bool s_ambientActive = false;
    inline bool s_fogActive = false;
    inline bool s_exposureActive = false;
    inline bool s_fullbrightActive = false;
    inline bool s_shadowActive = false;
    inline bool s_grassActive = false;
    inline bool s_nightActive = false;
    inline uintptr_t s_cachedRenderView = 0;
    bool keyed(bool en, int key, int mode, const char* id);
    vec3 sky_ambient(float t);
    vec3 sky_ambient2(float t);
    vec3 light_color_for_time(float t);
    void apply_clock_time(uintptr_t addr, float hours);
    lighting_backup capture_lighting(uintptr_t addr);
    terrain_backup capture_terrain(uintptr_t addr);
    void restore_clock_params(const lighting_backup& b);
    void restore_ambient(const lighting_backup& b);
    void force_lighting_dirty();
    bool resolve_lighting(bool any_active);
    bool resolve_terrain();
    void reset_all();
}

namespace thenwefuckin::world::exposure
{
    void tick(bool on);
}

namespace thenwefuckin::world::fog
{
    void tick(bool on);
}

namespace thenwefuckin::world::fullbright
{
    void tick(bool on);
}

#include "../../../menu/imgui/imgui.h"
#include "../../../utility/cache/math.h"
#include <cstdint>
#include <vector>
namespace thenwefuckin::worldgeo
{
    struct Box
    {
        math::vec3 c{};
        math::vec3 ax[3]{};
        float h[3]{};
        bool solid = true;
        float radius = 0.0f;
        std::uintptr_t prim = 0;
    };
    void tick(ImDrawList* dl, int w, int h);
    void clear();
    bool visible(const math::vec3& from, const math::vec3& to);
    const std::vector<Box>& boxes();
    bool terrain_found();
}

namespace thenwefuckin::world::grass
{
    void tick(bool on);
}

#include "../../../menu/imgui/imgui.h"
namespace thenwefuckin::keycards
{
    void tick(ImDrawList* dl, int w, int h);
    void clear();
}

namespace thenwefuckin::world::night
{
    void tick(bool on);
}

#include "../../../menu/imgui/imgui.h"
namespace thenwefuckin::ore
{
    void tick(ImDrawList* dl, int w, int h);
    void clear();
}

#include "../../../menu/imgui/imgui.h"
namespace thenwefuckin::plants
{
    void tick(ImDrawList* dl, int w, int h);
    void clear();
}

namespace thenwefuckin::world::shadows
{
    void tick(bool on);
}

namespace thenwefuckin::world::time
{
    void run();
    void reset();
}

#include "../../../menu/imgui/imgui.h"
namespace thenwefuckin::tools
{
    void tick(ImDrawList* dl, int w, int h);
    void clear();
}

