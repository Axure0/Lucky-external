#include "aim.h"
#include "../visual/core/visual.h"
#include "../../utility/cache/cache.h"
#include "../../utility/struct/world2screen.h"
#include "../../menu/overlay/settings.h"
#include <Windows.h>
#include <cmath>
#include <chrono>
#include <algorithm>
#include <mutex>
#include <vector>
namespace thenwefuckin::aim::autoshoot
{
    static inline node get_target_node(const node& character, int partIdx);
    struct CachedCrosshairTarget
    {
        uintptr_t playerAddr = 0;
        uintptr_t characterAddr = 0;
        uintptr_t humanoidAddr = 0;
        uintptr_t headPrim = 0;
        uintptr_t rootPrim = 0;
        uintptr_t targetPrim = 0;
        uintptr_t teamAddr = 0;
        int partIdx = -1;
        bool isBot = false;
        float botHp = 100.0f;
    };
    static std::vector<CachedCrosshairTarget> s_chTargets;
    static std::chrono::steady_clock::time_point s_chLastResolve{};
    static std::chrono::steady_clock::time_point s_shotLastPoll{};
    static std::chrono::steady_clock::time_point s_shotTargetFirstSeen{};
    static std::chrono::steady_clock::time_point s_shotLastShotTime{};
    static bool s_shotHasTarget = false;
    static void resolve_crosshair_targets()
    {
        s_chTargets.clear();
        int wantPart = settings::aim_part;
        std::vector<pcache::Entry> snap;
        {
            std::lock_guard<std::mutex> lk(pcache::mtx);
            snap = pcache::entries;
        }
        s_chTargets.reserve(snap.size());
        std::uintptr_t localAddr = g_ctx.local_player.addr;
        for (auto& e : snap)
        {
            if (!e.valid || e.player == localAddr)
                continue;
            if (!e.humanoid)
                continue;
            if (!e.lc.headPrim || !e.lc.rootPrim)
                continue;
            std::uintptr_t targetPrim = pcache::aim_prim(e.lc, wantPart);
            CachedCrosshairTarget t{};
            t.playerAddr = e.player;
            t.characterAddr = e.model;
            t.humanoidAddr = e.humanoid;
            t.headPrim = e.lc.headPrim;
            t.rootPrim = e.lc.rootPrim;
            t.targetPrim = targetPrim;
            t.teamAddr = e.team;
            t.partIdx = wantPart;
            s_chTargets.push_back(t);
        }
        if (settings::aim_bots)
        {
            std::vector<BotAimTarget> bots;
            collect_bot_targets(bots);
            for (auto& b : bots)
            {
                if (!b.headPrim || !b.rootPrim)
                    continue;
                std::uintptr_t prim = (wantPart == 0) ? b.headPrim : b.rootPrim;
                if (!prim)
                    prim = b.headPrim ? b.headPrim : b.rootPrim;
                CachedCrosshairTarget t{};
                t.playerAddr = b.inst;
                t.characterAddr = b.inst;
                t.humanoidAddr = b.humanoid;
                t.headPrim = b.headPrim;
                t.rootPrim = b.rootPrim;
                t.targetPrim = prim;
                t.teamAddr = 0;
                t.partIdx = wantPart;
                t.isBot = true;
                t.botHp = b.hp;
                s_chTargets.push_back(t);
            }
        }
    }
    static inline node get_target_node(const node& character, int partIdx)
    {
        switch (partIdx)
        {
        case 0:
            return character.find_child("Head");
        case 1:
        {
            node t = character.find_child("UpperTorso");
            if (!t) t = character.find_child("Torso");
            if (!t) t = character.find_child("HumanoidRootPart");
            return t;
        }
        case 2:
        {
            node hrp = character.find_child("HumanoidRootPart");
            if (!hrp) hrp = character.find_child("Torso");
            if (!hrp) hrp = character.find_child("UpperTorso");
            return hrp;
        }
        case 3:
        {
            node a = character.find_child("LeftUpperArm");
            if (!a) a = character.find_child("Left Arm");
            if (!a) a = character.find_child("LeftLowerArm");
            return a;
        }
        case 4:
        {
            node a = character.find_child("RightUpperArm");
            if (!a) a = character.find_child("Right Arm");
            if (!a) a = character.find_child("RightLowerArm");
            return a;
        }
        case 5:
        {
            node l = character.find_child("LeftUpperLeg");
            if (!l) l = character.find_child("Left Leg");
            if (!l) l = character.find_child("LeftLowerLeg");
            return l;
        }
        case 6:
        {
            node l = character.find_child("RightUpperLeg");
            if (!l) l = character.find_child("Right Leg");
            if (!l) l = character.find_child("RightLowerLeg");
            return l;
        }
        default:
            return character.find_child("Head");
        }
    }
    bool is_target_in_crosshair(int w, int h)
    {
        if (!g_ctx.ready || !g_ctx.camera || w <= 0 || h <= 0)
            return false;
        if (pftarget::active() && !PfCache::players.empty())
        {
            float cx = static_cast<float>(w) * 0.5f;
            float cy = static_cast<float>(h) * 0.5f;
            const math::view_matrix& view = g_ctx.view;
            math::vec3 camPos = g_proc->read<math::vec3>(g_ctx.camera.addr + Offsets::Camera::Position);
            for (auto& p : PfCache::players)
            {
                if (!p.isValid)
                    continue;
                if (p.modelAddr == PfCache::localCharacterAddr)
                    continue;
                if (p.health <= 0.0f)
                    continue;
                if (!health::check(p.health * 100.0f))
                    continue;
                if (settings::aim_team_check && PfCache::IsTeammate(p))
                    continue;
                uintptr_t prim = (settings::aim_part == 0) ? p.headPrim : p.torsoPrim;
                if (!prim)
                    prim = p.headPrim ? p.headPrim : p.torsoPrim;
                if (!prim)
                    continue;
                math::vec3 pos = g_proc->read<math::vec3>(prim + Offsets::Primitive::Position);
                if (pos.x == 0.0f && pos.y == 0.0f && pos.z == 0.0f)
                    continue;
                if (!distance::check(pos, camPos))
                    continue;
                if (settings::aim_visible_check && !worldgeo::visible(camPos, pos))
                    continue;
                math::vec2 s{};
                if (!projection::to_screen(pos, view, static_cast<float>(w), static_cast<float>(h), s))
                    continue;
                float dx = s.x - cx;
                float dy = s.y - cy;
                float dist = sqrtf(dx * dx + dy * dy);
                float hitRadius = fmaxf(24.0f, fminf((float)h * 0.05f, 40.0f));
                if (dist <= hitRadius)
                    return true;
            }
            if (settings::aim_bots)
            {
                std::vector<BotAimTarget> bots;
                collect_bot_targets(bots);
                for (auto& b : bots)
                {
                    std::uintptr_t bpar = g_proc->read<std::uintptr_t>(b.inst + Offsets::Instance::Parent);
                    if (!bpar)
                        continue;
                    float bhp = b.humanoid ? g_proc->read<float>(b.humanoid + Offsets::Humanoid::Health) : b.hp;
                    if (!health::check(bhp))
                        continue;
                    uintptr_t prim = (settings::aim_part == 0) ? b.headPrim : b.rootPrim;
                    if (!prim)
                        prim = b.headPrim ? b.headPrim : b.rootPrim;
                    if (!prim)
                        continue;
                    math::vec3 pos = g_proc->read<math::vec3>(prim + Offsets::Primitive::Position);
                    if (pos.x == 0.0f && pos.y == 0.0f && pos.z == 0.0f)
                        continue;
                    if (!distance::check(pos, camPos))
                        continue;
                    if (settings::aim_visible_check && !worldgeo::visible(camPos, pos))
                        continue;
                    math::vec2 s{};
                    if (!projection::to_screen(pos, view, static_cast<float>(w), static_cast<float>(h), s))
                        continue;
                    float dx = s.x - cx;
                    float dy = s.y - cy;
                    float dist = sqrtf(dx * dx + dy * dy);
                    float hitRadius = fmaxf(24.0f, fminf((float)h * 0.05f, 40.0f));
                    if (dist <= hitRadius)
                        return true;
                }
            }
            return false;
        }
        auto now = std::chrono::steady_clock::now();
        int wantPart = settings::aim_part;
        if (s_chTargets.empty()
            || now - s_chLastResolve >= std::chrono::milliseconds(200)
            || s_chTargets[0].partIdx != wantPart)
        {
            resolve_crosshair_targets();
            s_chLastResolve = now;
            if (s_chTargets.empty())
                return false;
        }
        float cx = static_cast<float>(w) * 0.5f;
        float cy = static_cast<float>(h) * 0.5f;
        const math::view_matrix& view = g_ctx.view;
        math::vec3 camPos = g_proc->read<math::vec3>(g_ctx.camera.addr + Offsets::Camera::Position);
        for (auto& t : s_chTargets)
        {
            if (thenwefuckin::aim::is_teammate(t.playerAddr, t.characterAddr, t.teamAddr))
                continue;
            if (t.isBot)
            {
                std::uintptr_t bpar = g_proc->read<std::uintptr_t>(t.characterAddr + Offsets::Instance::Parent);
                if (!bpar)
                    continue;
                float bhp = t.humanoidAddr ? g_proc->read<float>(t.humanoidAddr + Offsets::Humanoid::Health) : t.botHp;
                if (!health::check(bhp))
                    continue;
            }
            else
            {
                uintptr_t charAddr = g_proc->read<uintptr_t>(t.playerAddr + Offsets::Player::ModelInstance);
                if (charAddr != t.characterAddr)
                    continue;
                float hp = g_proc->read<float>(t.humanoidAddr + Offsets::Humanoid::Health);
                if (!health::check(hp))
                    continue;
            }
            math::vec3 headPos = g_proc->read<math::vec3>(t.headPrim + Offsets::Primitive::Position);
            math::vec3 rootPos = g_proc->read<math::vec3>(t.rootPrim + Offsets::Primitive::Position);
            if (headPos.x == 0.0f && headPos.y == 0.0f && headPos.z == 0.0f) continue;
            if (rootPos.x == 0.0f && rootPos.y == 0.0f && rootPos.z == 0.0f) continue;
            if ((headPos - rootPos).length() > 10.0f) continue;
            if (!distance::check(headPos, camPos))
                continue;
            if (settings::aim_visible_check && !worldgeo::visible(camPos, headPos))
                continue;
            math::vec3 top3{ headPos.x, headPos.y + 0.6f, headPos.z };
            math::vec3 bot3{ rootPos.x, rootPos.y - 2.8f, rootPos.z };
            math::vec2 topScreen{}, botScreen{};
            if (!projection::to_screen(top3, view, static_cast<float>(w), static_cast<float>(h), topScreen))
                continue;
            if (!projection::to_screen(bot3, view, static_cast<float>(w), static_cast<float>(h), botScreen))
                continue;
            float hh = botScreen.y - topScreen.y;
            if (hh <= 2.0f || hh > static_cast<float>(h) * 1.5f) continue;
            float ww = hh * 0.55f;
            float x0 = topScreen.x - ww * 0.5f;
            float x1 = topScreen.x + ww * 0.5f;
            float y0 = topScreen.y;
            float y1 = botScreen.y;
            if (cx >= x0 && cx <= x1 && cy >= y0 && cy <= y1)
                return true;
            if (t.targetPrim)
            {
                math::vec3 tPos = g_proc->read<math::vec3>(t.targetPrim + Offsets::Primitive::Position);
                math::vec2 tScreen{};
                if (projection::to_screen(tPos, view, static_cast<float>(w), static_cast<float>(h), tScreen))
                {
                    float dx = tScreen.x - cx;
                    float dy = tScreen.y - cy;
                    float dist = sqrtf(dx * dx + dy * dy);
                    float hitRadius = fmaxf(hh * 0.18f, 12.0f);
                    if (dist <= hitRadius)
                        return true;
                }
            }
        }
        return false;
    }
    void run(int w, int h)
    {
        if (!settings::aim_autoshoot)
            return;
        using clock = std::chrono::steady_clock;
        auto pollNow = clock::now();
        if (pollNow - s_shotLastPoll < std::chrono::milliseconds(8))
            return;
        s_shotLastPoll = pollNow;
        bool inCrosshair = is_target_in_crosshair(w, h);
        auto now = clock::now();
        if (inCrosshair)
        {
            if (!s_shotHasTarget)
            {
                s_shotHasTarget = true;
                s_shotTargetFirstSeen = now;
            }
            auto elapsedSinceSeen = std::chrono::duration_cast<std::chrono::milliseconds>(now - s_shotTargetFirstSeen).count();
            auto elapsedSinceLastShot = std::chrono::duration_cast<std::chrono::milliseconds>(now - s_shotLastShotTime).count();
            float delayMs = settings::aim_autoshoot_delay;
            if (delayMs < 0.0f) delayMs = 0.0f;
            long long minCooldown = static_cast<long long>((delayMs > 60.0f) ? delayMs : 60.0f);
            if (elapsedSinceSeen >= static_cast<long long>(delayMs) && elapsedSinceLastShot >= minCooldown)
            {
                mouse_event(MOUSEEVENTF_LEFTDOWN, 0, 0, 0, 0);
                mouse_event(MOUSEEVENTF_LEFTUP, 0, 0, 0, 0);
                s_shotLastShotTime = now;
            }
        }
        else
        {
            s_shotHasTarget = false;
        }
    }
    void on_game_joined()
    {
        s_chTargets.clear();
        s_chLastResolve = std::chrono::steady_clock::time_point{};
        s_shotLastPoll = std::chrono::steady_clock::time_point{};
        s_shotTargetFirstSeen = std::chrono::steady_clock::time_point{};
        s_shotLastShotTime = std::chrono::steady_clock::time_point{};
        s_shotHasTarget = false;
    }
}

#include "../../menu/overlay/settings.h"
namespace thenwefuckin::aim::distance
{
    bool check(float dist)
    {
        if (settings::aim_distance_check && dist > settings::aim_distance_value)
            return false;
        return true;
    }
    bool check(const math::vec3& targetPos, const math::vec3& camPos)
    {
        if (!settings::aim_distance_check)
            return true;
        float d = (targetPos - camPos).length();
        return d <= settings::aim_distance_value;
    }
}

#include "../../menu/overlay/settings.h"
namespace thenwefuckin::aim::health
{
    bool check(float hp)
    {
        if (hp <= 0.0f)
            return false;
        if (settings::aim_health_check && hp > settings::aim_health_value)
            return false;
        return true;
    }
}

#include "../visual/core/visual.h"
#include "../../utility/cache/cache.h"
#include "../../utility/struct/world2screen.h"
#include "../../utility/struct/offsets.h"
#include "../../menu/overlay/settings.h"
#include <chrono>
#include <cmath>
#include <vector>
namespace thenwefuckin::aim::pftarget
{
    bool active()
    {
        using Clock = std::chrono::steady_clock;
        static bool cached = false;
        static Clock::time_point lastCheck{};
        auto now = Clock::now();
        if (now - lastCheck > std::chrono::milliseconds(2000))
        {
            lastCheck = now;
            cached = PfCache::IsActivePlace();
        }
        return cached;
    }
    bool select_best(int w, int h, PfBest& out)
    {
        if (!g_ctx.ready || !g_ctx.camera || w <= 0 || h <= 0)
            return false;
        if (PfCache::players.empty())
            return false;
        float cx = static_cast<float>(w) * 0.5f;
        float cy = static_cast<float>(h) * 0.5f;
        const math::view_matrix& view = g_ctx.view;
        math::vec3 camPos = g_proc->read<math::vec3>(g_ctx.camera.addr + Offsets::Camera::Position);
        if (camPos.x == 0.0f && camPos.y == 0.0f && camPos.z == 0.0f)
            return false;
        bool wantHead = (settings::aim_part == 0);
        math::vec3 best{};
        math::vec2 bestS{};
        bool found = false;
        bool bestIsPriority = false;
        const bool wide = settings::aim_360;
        const int prio = settings::aim_priority;
        const int prioMode = settings::aim_priority_mode;
        float bestDist = (wide || prio != 0) ? 1e9f : settings::aim_fov;
        uintptr_t bestModel = 0;
        math::vec3 lpPos = g_ctx.local_pos;
        if (lpPos.x == 0.0f && lpPos.y == 0.0f && lpPos.z == 0.0f)
            lpPos = camPos;
        for (auto& p : PfCache::players)
        {
            if (!p.isValid)
                continue;
            if (p.modelAddr == PfCache::localCharacterAddr)
                continue;
            if (p.health <= 0.0f)
                continue;
            if (!health::check(p.health * 100.0f))
                continue;
            if (settings::aim_team_check && PfCache::IsTeammate(p))
                continue;
            bool tPriority = settings::is_priority_uid(thenwefuckin::aim::player_uid(p.modelAddr ? g_proc->read<uintptr_t>(p.modelAddr + Offsets::Instance::Parent) : 0));
            if (prioMode == 2 && !tPriority)
                continue;
            uintptr_t prim = wantHead ? p.headPrim : p.torsoPrim;
            if (!prim)
                prim = p.headPrim ? p.headPrim : p.torsoPrim;
            if (!prim)
                continue;
            math::vec3 pos = g_proc->read<math::vec3>(prim + Offsets::Primitive::Position);
            if (pos.x == 0.0f && pos.y == 0.0f && pos.z == 0.0f)
                continue;
            tracking::push(p.modelAddr, pos.x, pos.y, pos.z);
            if (!distance::check(pos, camPos))
                continue;
            if (settings::aim_visible_check && !worldgeo::visible(camPos, pos))
                continue;
            math::vec2 s{};
            if (!projection::to_screen(pos, view, static_cast<float>(w), static_cast<float>(h), s))
                continue;
            float dx = s.x - cx;
            float dy = s.y - cy;
            float d = 0.0f;
            if (wide || prio == 2)
                d = (pos - camPos).length();
            else if (prio == 1)
                d = (pos - lpPos).length();
            else
                d = sqrtf(dx * dx + dy * dy);
            bool better = (prioMode == 1 && tPriority != bestIsPriority) ? tPriority : (d < bestDist);
            if (better)
            {
                bestDist = d;
                bestIsPriority = tPriority;
                best = pos;
                bestS = s;
                bestModel = p.modelAddr;
                found = true;
            }
        }
        if (settings::aim_bots)
        {
            std::vector<BotAimTarget> bots;
            collect_bot_targets(bots);
            for (auto& b : bots)
            {
                if (prioMode == 2)
                    continue;
                std::uintptr_t par = g_proc->read<std::uintptr_t>(b.inst + Offsets::Instance::Parent);
                if (!par)
                    continue;
                float bhp = b.humanoid ? g_proc->read<float>(b.humanoid + Offsets::Humanoid::Health) : b.hp;
                if (!health::check(bhp))
                    continue;
                uintptr_t prim = wantHead ? b.headPrim : b.rootPrim;
                if (!prim)
                    prim = b.headPrim ? b.headPrim : b.rootPrim;
                if (!prim)
                    continue;
                math::vec3 pos = g_proc->read<math::vec3>(prim + Offsets::Primitive::Position);
                if (pos.x == 0.0f && pos.y == 0.0f && pos.z == 0.0f)
                    continue;
                tracking::push(b.inst, pos.x, pos.y, pos.z);
                if (!distance::check(pos, camPos))
                    continue;
                if (settings::aim_visible_check && !worldgeo::visible(camPos, pos))
                    continue;
                math::vec2 s{};
                if (!projection::to_screen(pos, view, static_cast<float>(w), static_cast<float>(h), s))
                    continue;
                float dx = s.x - cx;
                float dy = s.y - cy;
                float d = 0.0f;
                if (wide || prio == 2)
                    d = (pos - camPos).length();
                else if (prio == 1)
                    d = (pos - lpPos).length();
                else
                    d = sqrtf(dx * dx + dy * dy);
                bool better = (prioMode == 1 && bestIsPriority) ? false : (d < bestDist);
                if (better)
                {
                    bestDist = d;
                    bestIsPriority = false;
                    best = pos;
                    bestS = s;
                    bestModel = b.inst;
                    found = true;
                }
            }
        }
        if (!found)
            return false;
        tracking::Velocity tv{};
        bool haveTv = tracking::sample(bestModel, tv);
        if (settings::aim_prediction && haveTv)
        {
        if (settings::aim_pred_mode == 1)
        {
            predict::fallen_update_weapon_auto();
            float bv = predict::fallen_get_bullet_velocity(predict::fallen_get_local_weapon());
            if (bv > 0.0f)
            {
                math::vec3 tp = best;
                math::vec3 tvel{ tv.vx * tv.damp, tv.vy, tv.vz * tv.damp };
                predict::fallen_predict(tp, camPos, tvel, bv, g_ctx.local_velocity);
                best = tp;
            }
        }
        else
        {
            float scanDt = 0.004f;
                float smoothLag = 0.0f;
                if (settings::aim_smoothing_enabled)
                {
                    float sx = settings::aim_smoothing_x;
                    if (sx < 1.0f) sx = 1.0f;
                    smoothLag = (sx - 1.0f) * scanDt;
                }
                float leadT = scanDt + smoothLag;
                float damp = tv.damp;
                float airDampY = tv.airborne ? 0.35f : 1.0f;
                math::vec3 lv = g_ctx.local_velocity;
                best.x += (tv.vx - lv.x) * leadT * damp;
                best.y += (tv.vy - lv.y) * leadT * damp * airDampY;
                best.z += (tv.vz - lv.z) * leadT * damp * airDampY;
                best.y += settings::aim_pred_height;
                float fvx = tv.vx * tv.damp;
                float fvz = tv.vz * tv.damp;
                float fl = sqrtf(fvx * fvx + fvz * fvz);
                if (fl > 0.01f && settings::aim_pred_forward != 0.0f)
                {
                    best.x += fvx / fl * settings::aim_pred_forward;
                    best.z += fvz / fl * settings::aim_pred_forward;
                }
            }
        }
        math::vec2 sLead{};
        if (projection::to_screen(best, view, static_cast<float>(w), static_cast<float>(h), sLead))
            bestS = sLead;
        out.world = best;
        out.screen = bestS;
        out.dist2d = sqrtf((bestS.x - cx) * (bestS.x - cx) + (bestS.y - cy) * (bestS.y - cy));
        out.model = bestModel;
        return true;
    }
}

#include "../../utility/cache/cache.h"
#include "../../utility/struct/offsets.h"
#include "../../menu/overlay/settings.h"
#include <cmath>
#include <algorithm>
#include <Windows.h>
namespace thenwefuckin::aim::predict
{
    const std::unordered_map<std::string, FallenWeaponBallistics> FALLEN_WEAPONS = {
        {"Military M4A1",        {2100.f, 0.55f, 16.2f, 9.9f, 7.9f}},
        {"Bruno's M4A1",         {2100.f, 0.55f, 16.2f, 9.9f, 7.9f}},
        {"Salvaged AK47",        {2100.f, 0.55f, 16.2f, 9.9f, 7.9f}},
        {"Salvaged AK74U",       {1800.f, 0.60f, 16.2f, 9.9f, 7.9f}},
        {"Salvaged AK74u",       {1800.f, 0.60f, 16.2f, 9.9f, 7.9f}},
        {"Military PKM",         {2400.f, 0.55f, 16.2f, 9.9f, 7.9f}},
        {"Military MP7",         {1900.f, 0.60f, 16.2f, 9.9f, 7.9f}},
        {"Salvaged SMG",         {1800.f, 0.60f, 16.2f, 9.9f, 7.9f}},
        {"Salvaged Skorpion",    {1600.f, 0.60f, 16.2f, 9.9f, 7.9f}},
        {"Military Barrett",     {2500.f, 0.55f, 16.2f, 9.9f, 7.9f}},
        {"Military M39",         {2400.f, 0.52f, 16.2f, 9.9f, 7.9f}},
        {"Salvaged Sniper",      {2400.f, 0.55f, 16.2f, 9.9f, 7.9f}},
        {"Salvaged M14",         {2100.f, 0.55f, 16.2f, 9.9f, 7.9f}},
        {"Salvaged Pipe Rifle",  {1700.f, 0.60f, 16.2f, 9.9f, 7.9f}},
        {"Military USP",         {1500.f, 0.60f, 17.1f, 10.4f, 8.4f}},
        {"Salvaged Python",      {1800.f, 0.60f, 17.1f, 10.4f, 8.4f}},
        {"Salvaged P250",        {1400.f, 0.60f, 17.1f, 10.4f, 8.4f}},
        {"Military AA12",        { 600.f, 0.60f, 16.2f, 9.9f, 7.9f}},
        {"Salvaged Pump Action", { 650.f, 0.60f, 16.2f, 9.9f, 7.9f}},
        {"Salvaged Break Action",{ 550.f, 0.60f, 17.1f, 10.4f, 8.4f}},
        {"Salvaged Shotgun",     { 400.f, 0.60f, 17.1f, 10.4f, 8.4f}},
        {"Nail Gun",             { 165.f, 0.18f, 18.0f, 11.0f, 8.8f}},
        {"Crossbow",             { 420.f, 0.17f, 17.1f, 10.4f, 8.4f}},
        {"Wooden Bow",           { 280.f, 0.17f, 18.0f, 11.0f, 8.8f}},
        {"Salvaged RPG",               {100.f, 0.12f, 16.2f, 9.9f, 7.9f}},
        {"Pumpkin Launcher",           { 80.f, 0.16f, 16.2f, 9.9f, 7.9f}},
        {"Military Grenade Launcher",  { 85.f, 0.15f, 16.2f, 9.9f, 7.9f}},
        {"Salvaged Grenade Launcher",  { 85.f, 0.15f, 16.2f, 9.9f, 7.9f}},
    };
    const std::vector<std::string> FALLEN_WEAPON_LIST = {
        "Auto Detect",
        "Military M4A1",
        "Bruno's M4A1",
        "Salvaged AK47",
        "Salvaged AK74U",
        "Salvaged AK74u",
        "Military PKM",
        "Military MP7",
        "Salvaged SMG",
        "Salvaged Skorpion",
        "Military Barrett",
        "Military M39",
        "Salvaged Sniper",
        "Salvaged M14",
        "Salvaged Pipe Rifle",
        "Military USP",
        "Salvaged Python",
        "Salvaged P250",
        "Military AA12",
        "Salvaged Pump Action",
        "Salvaged Break Action",
        "Salvaged Shotgun",
        "Nail Gun",
        "Crossbow",
        "Wooden Bow",
        "Salvaged RPG",
        "Pumpkin Launcher",
        "Military Grenade Launcher",
        "Salvaged Grenade Launcher",
        "Custom / Manual"
    };
    const char* const FALLEN_WEAPON_ITEMS[] = {
        "Auto Detect",
        "Military M4A1",
        "Bruno's M4A1",
        "Salvaged AK47",
        "Salvaged AK74U",
        "Salvaged AK74u",
        "Military PKM",
        "Military MP7",
        "Salvaged SMG",
        "Salvaged Skorpion",
        "Military Barrett",
        "Military M39",
        "Salvaged Sniper",
        "Salvaged M14",
        "Salvaged Pipe Rifle",
        "Military USP",
        "Salvaged Python",
        "Salvaged P250",
        "Military AA12",
        "Salvaged Pump Action",
        "Salvaged Break Action",
        "Salvaged Shotgun",
        "Nail Gun",
        "Crossbow",
        "Wooden Bow",
        "Salvaged RPG",
        "Pumpkin Launcher",
        "Military Grenade Launcher",
        "Salvaged Grenade Launcher",
        "Custom / Manual"
    };
    std::string detected_weapon_name = "None";
    std::string fallen_cached_wpn;
    float fallen_cached_base_bv = 0.0f;
    unsigned long fallen_last_wpn_check = 0;
    float fallen_get_base_bv(const std::string& weapon)
    {
        auto it = FALLEN_WEAPONS.find(weapon);
        return (it != FALLEN_WEAPONS.end()) ? it->second.bv : 0.f;
    }
    float fallen_get_base_grav(const std::string& weapon)
    {
        auto it = FALLEN_WEAPONS.find(weapon);
        return (it != FALLEN_WEAPONS.end()) ? it->second.grav : 0.f;
    }
    const FallenWeaponBallistics* fallen_get_weapon_data(const std::string& weapon)
    {
        auto it = FALLEN_WEAPONS.find(weapon);
        return (it != FALLEN_WEAPONS.end()) ? &it->second : nullptr;
    }
    float fallen_get_bullet_velocity(const std::string& weapon)
    {
        if (settings::aim_fallen_bv > 0.f)
            return settings::aim_fallen_bv;
        return fallen_get_base_bv(weapon);
    }
    std::string fallen_detect_weapon(uintptr_t character)
    {
        if (!character || !g_proc || !g_proc->connected())
            return "";
        node ch{ character };
        for (auto& child : ch.children())
        {
            if (!child)
                continue;
            if (child.class_name() != "Model")
                continue;
            node handle = child.find_child("Handle");
            if (!handle)
                handle = child.find_child("Main");
            if (!handle)
                continue;
            std::string name = child.name();
            if (name == "HolsterModel")
                continue;
            return name;
        }
        return "";
    }
    std::string fallen_get_local_weapon()
    {
        if (!g_ctx.local_player)
            return "";
        node ch = g_ctx.get_character(g_ctx.local_player);
        if (!ch)
            return "";
        return fallen_detect_weapon(ch.addr);
    }
    void fallen_update_weapon_auto()
    {
        unsigned long now = GetTickCount();
        if (now - fallen_last_wpn_check < 500)
            return;
        fallen_last_wpn_check = now;
        if (settings::aim_weapon == 0)
        {
            std::string new_wpn = fallen_get_local_weapon();
            if (new_wpn.empty())
                return;
            float new_base = fallen_get_base_bv(new_wpn);
            if (new_wpn != fallen_cached_wpn)
            {
                settings::aim_fallen_bv = new_base;
                settings::aim_fallen_grav = fallen_get_base_grav(new_wpn);
                detected_weapon_name = new_wpn;
            }
            fallen_cached_wpn = new_wpn;
            fallen_cached_base_bv = new_base;
        }
        else if (settings::aim_weapon > 0 && settings::aim_weapon < FALLEN_WEAPON_COUNT - 1)
        {
            static int lastSel = -1;
            if (settings::aim_weapon != lastSel)
            {
                lastSel = settings::aim_weapon;
                std::string selected_wpn = FALLEN_WEAPON_LIST[(size_t)settings::aim_weapon];
                settings::aim_fallen_bv = fallen_get_base_bv(selected_wpn);
                settings::aim_fallen_grav = fallen_get_base_grav(selected_wpn);
                detected_weapon_name = selected_wpn;
            }
        }
        else
        {
            detected_weapon_name = "Custom / Manual";
        }
    }
    void fallen_predict(math::vec3& target_pos, const math::vec3& cam_pos,
        const math::vec3& target_vel, float bullet_vel,
        const math::vec3& local_vel, float grav_mult)
    {
        if (bullet_vel <= 0.f)
            return;
        float gm = (grav_mult >= 0.f) ? grav_mult : settings::aim_fallen_grav;
        float dist = (target_pos - cam_pos).length();
        if (dist < 1.f)
            return;
        float ox = target_pos.x, oy = target_pos.y, oz = target_pos.z;
        for (int i = 0; i < 3; i++)
        {
            float dx = target_pos.x - cam_pos.x;
            float dy = target_pos.y - cam_pos.y;
            float dz = target_pos.z - cam_pos.z;
            float inv_dist = (dist > 0.1f) ? 1.f / dist : 0.f;
            float dir_x = dx * inv_dist, dir_y = dy * inv_dist, dir_z = dz * inv_dist;
            float vel_proj = local_vel.x * dir_x + local_vel.y * dir_y + local_vel.z * dir_z;
            float eff_bv = bullet_vel + vel_proj;
            if (eff_bv < 10.f)
                eff_bv = 10.f;
            float ft = dist / eff_bv;
            float px = ox + target_vel.x * ft;
            float pz = oz + target_vel.z * ft;
            float py = oy + target_vel.y * ft + 0.5f * FALLEN_GRAVITY * gm * ft * ft;
            dx = px - cam_pos.x;
            dy = py - cam_pos.y;
            dz = pz - cam_pos.z;
            dist = sqrtf(dx * dx + dy * dy + dz * dz);
            target_pos.x = px;
            target_pos.y = py;
            target_pos.z = pz;
        }
    }
}

#include "../../menu/overlay/settings.h"
#include <algorithm>
#include <cmath>
namespace thenwefuckin::aim::smooth
{
    void calculate(float curYaw, float curPitch, float wantYaw, float wantPitch, float& outYaw, float& outPitch)
    {
        float deltaYaw = wantYaw - curYaw;
        while (deltaYaw > 3.14159265f) deltaYaw -= 6.2831853f;
        while (deltaYaw < -3.14159265f) deltaYaw += 6.2831853f;
        float deltaPitch = wantPitch - curPitch;
        float kx = 1.0f;
        float ky = 1.0f;
        if (settings::aim_smoothing_enabled)
        {
            float sx = settings::aim_smoothing_x;
            float sy = settings::aim_smoothing_y;
            if (sx < 1.0f) sx = 1.0f;
            if (sy < 1.0f) sy = 1.0f;
            kx = 1.0f / sx;
            ky = 1.0f / sy;
            if (kx > 1.0f) kx = 1.0f;
            if (ky > 1.0f) ky = 1.0f;
        }
        outYaw = curYaw + deltaYaw * kx;
        outPitch = curPitch + deltaPitch * ky;
        if (outPitch > 1.55f) outPitch = 1.55f;
        if (outPitch < -1.55f) outPitch = -1.55f;
    }
}

#include <cmath>
namespace thenwefuckin::aim::tracking
{
    namespace
    {
        constexpr size_t kMaxSamples = 14;
        constexpr long long kWindowMs = 450;
        constexpr size_t kMaxTargets = 48;
        std::unordered_map<uintptr_t, std::deque<Sample>>& store()
        {
            static std::unordered_map<uintptr_t, std::deque<Sample>> s;
            return s;
        }
    }
    void push(uintptr_t key, float x, float y, float z)
    {
        if (!key)
            return;
        auto now = std::chrono::steady_clock::now();
        auto& s = store();
        auto& dq = s[key];
        dq.push_back(Sample{ x, y, z, now });
        while (dq.size() > kMaxSamples)
            dq.pop_front();
        if (s.size() > kMaxTargets)
        {
            for (auto it = s.begin(); it != s.end();)
            {
                if (it->first != key && !it->second.empty()
                    && std::chrono::duration_cast<std::chrono::milliseconds>(now - it->second.back().t).count() > 2000)
                    it = s.erase(it);
                else
                    ++it;
            }
        }
    }
    void clear(uintptr_t key)
    {
        store().erase(key);
    }
    void clear_all()
    {
        store().clear();
    }
    bool sample(uintptr_t key, Velocity& out)
    {
        auto it = store().find(key);
        if (it == store().end())
            return false;
        auto& dq = it->second;
        auto now = std::chrono::steady_clock::now();
        while (!dq.empty() && std::chrono::duration_cast<std::chrono::milliseconds>(now - dq.front().t).count() > kWindowMs)
            dq.pop_front();
        size_t n = dq.size();
        if (n < 3)
            return false;
        double st = 0.0, stt = 0.0;
        double sx = 0.0, sy = 0.0, sz = 0.0;
        double stx = 0.0, sty = 0.0, stz = 0.0;
        bool first = true;
        double base = 0.0;
        for (auto& s : dq)
        {
            double t = std::chrono::duration<double>(s.t - dq.front().t).count();
            if (first) { base = t; first = false; }
            double rt = t - base;
            st += rt; stt += rt * rt;
            sx += s.x; sy += s.y; sz += s.z;
            stx += rt * s.x; sty += rt * s.y; stz += rt * s.z;
        }
        double denom = (double)n * stt - st * st;
        if (fabs(denom) < 1e-6)
            return false;
        out.vx = (float)(((double)n * stx - st * sx) / denom);
        out.vy = (float)(((double)n * sty - st * sy) / denom);
        out.vz = (float)(((double)n * stz - st * sz) / denom);
        float hSpeed = sqrtf(out.vx * out.vx + out.vz * out.vz);
        if (hSpeed < 2.0f && fabsf(out.vy) < 2.0f)
        {
            out.vx = 0.0f;
            out.vy = 0.0f;
            out.vz = 0.0f;
        }
        float yMin = dq.front().y, yMax = dq.front().y;
        for (auto& s : dq)
        {
            if (s.y < yMin) yMin = s.y;
            if (s.y > yMax) yMax = s.y;
        }
        out.airborne = (fabsf(out.vy) > 6.0f) || ((yMax - yMin) > 3.5f);
        out.damp = 1.0f;
        if (n >= 5)
        {
            size_t half = n / 2;
            double ax = 0.0, az = 0.0, bx = 0.0, bz = 0.0;
            size_t ca = 0, cb = 0;
            for (size_t i = 1; i < n; ++i)
            {
                double dt = std::chrono::duration<double>(dq[i].t - dq[i - 1].t).count();
                if (dt < 1e-4)
                    continue;
                float vx = (dq[i].x - dq[i - 1].x) / (float)dt;
                float vz = (dq[i].z - dq[i - 1].z) / (float)dt;
                if (i <= half) { ax += vx; az += vz; ++ca; }
                else { bx += vx; bz += vz; ++cb; }
            }
            if (ca && cb)
            {
                double al = sqrt(ax * ax + az * az);
                double bl = sqrt(bx * bx + bz * bz);
                if (al > 1.0 && bl > 1.0)
                {
                    double cosA = (ax * bx + az * bz) / (al * bl);
                    if (cosA < 1.0)
                    {
                        double d = 0.45 + 0.55 * (cosA * 0.5 + 0.5);
                        if (d < 0.45) d = 0.45;
                        if (d > 1.0) d = 1.0;
                        out.damp = (float)d;
                    }
                }
            }
        }
        return true;
    }
}

#include "../visual/core/visual.h"
#include "../../utility/cache/cache.h"
#include "../../utility/struct/world2screen.h"
#include "../../utility/struct/offsets.h"
#include "../../menu/overlay/settings.h"
#include <Windows.h>
#include <atomic>
#include <chrono>
#include <cmath>
#include <cstdint>
#include <mutex>
#include <vector>
namespace thenwefuckin::aim::viewport
{
    namespace
    {
        struct Vec2i16
        {
            std::int16_t x = 0;
            std::int16_t y = 0;
        };
        static_assert(sizeof(Vec2i16) == 4, "viewport pair must be 4 bytes");
        std::atomic<bool> g_active{ false };
        std::atomic<bool> g_stop{ false };
        std::atomic<bool> g_spoofed{ false };
        std::atomic<float> g_tx{ 0.f }, g_ty{ 0.f }, g_tz{ 0.f };
        HANDLE g_thread = nullptr;
        uintptr_t g_cam = 0;
        float g_dims_x = 0.f, g_dims_y = 0.f;
        Vec2i16 g_last{};
        int g_fails = 0;
        bool get_scene(float view[16], float& dw, float& dh)
        {
            uint64_t base = g_proc ? g_proc->base() : 0;
            if (!base) return false;
            uintptr_t ve = g_proc->read<uintptr_t>(base + Offsets::VisualEngine::Pointer);
            if (!ve) return false;
            if (!g_proc->read_buf(ve + Offsets::VisualEngine::ViewMatrix, view, sizeof(float) * 16))
                return false;
            if (Offsets::VisualEngine::Dimensions)
            {
                dw = g_proc->read<float>(ve + Offsets::VisualEngine::Dimensions);
                dh = g_proc->read<float>(ve + Offsets::VisualEngine::Dimensions + sizeof(float));
            }
            else
            {
                dw = (float)GetSystemMetrics(SM_CXSCREEN);
                dh = (float)GetSystemMetrics(SM_CYSCREEN);
            }
            return (dw >= 1.f && dh >= 1.f);
        }
        bool world_to_screen(const math::vec3& pos, float view[16], float dw, float dh, float& sx, float& sy)
        {
            float x = pos.x * view[0] + pos.y * view[1] + pos.z * view[2] + view[3];
            float y = pos.x * view[4] + pos.y * view[5] + pos.z * view[6] + view[7];
            float w = pos.x * view[12] + pos.y * view[13] + pos.z * view[14] + view[15];
            if (w < 0.001f) return false;
            float inv = 1.0f / w;
            sx = (dw * 0.5f) * (1.0f + x * inv);
            sy = (dh * 0.5f) * (1.0f - y * inv);
            return (sx > 0.f && sy > 0.f && sx < dw && sy < dh);
        }
        Vec2i16 calc_viewport(float tx, float ty, float dw, float dh, float mx, float my)
        {
            constexpr double kMaxShift = 0.65;
            double tyd = (double)ty;
            if (tyd > (double)dh - 1.0) tyd = (double)dh - 1.0;
            if (tyd < 1.0) tyd = 1.0;
            double ratio = (double)my / tyd;
            double vy = (double)dh * ratio;
            double maxDy = (double)dh * kMaxShift;
            double rawDy = vy - (double)dh;
            if (rawDy > maxDy) vy = (double)dh + maxDy;
            else if (rawDy < -maxDy) vy = (double)dh - maxDy;
            if (vy > 32767.0) vy = 32767.0;
            if (vy < 1.0) vy = 1.0;
            ratio = vy / (double)dh;
            double vx = 2.0 * (double)mx - ratio * (2.0 * (double)tx - (double)dw);
            double maxDx = (double)dw * kMaxShift;
            double rawDx = vx - (double)dw;
            if (rawDx > maxDx) vx = (double)dw + maxDx;
            else if (rawDx < -maxDx) vx = (double)dw - maxDx;
            if (vx > 32767.0) vx = 32767.0;
            if (vx < 1.0) vx = 1.0;
            return { (std::int16_t)std::lround(vx), (std::int16_t)std::lround(vy) };
        }
        HWND s_hwnd = nullptr;
        float s_cw = 0.f, s_ch = 0.f;
        std::chrono::steady_clock::time_point s_lastWnd{};
        bool get_mouse_in_viewport(float dw, float dh, float& mx, float& my)
        {
            auto now = std::chrono::steady_clock::now();
            if (!s_hwnd || !IsWindow(s_hwnd) ||
                std::chrono::duration_cast<std::chrono::milliseconds>(now - s_lastWnd).count() >= 2000)
            {
                s_lastWnd = now;
                s_hwnd = FindWindowW(nullptr, L"Roblox");
                if (!s_hwnd || !IsWindow(s_hwnd)) return false;
                RECT cr{};
                if (!GetClientRect(s_hwnd, &cr)) { s_hwnd = nullptr; return false; }
                s_cw = (float)(cr.right - cr.left);
                s_ch = (float)(cr.bottom - cr.top);
                if (s_cw < 1.f || s_ch < 1.f) { s_hwnd = nullptr; return false; }
            }
            POINT pt{};
            if (!GetCursorPos(&pt) || !ScreenToClient(s_hwnd, &pt)) return false;
            if (pt.x < 0 || pt.y < 0 || pt.x >= (LONG)s_cw || pt.y >= (LONG)s_ch) return false;
            mx = (float)pt.x * (dw / s_cw);
            my = (float)pt.y * (dh / s_ch);
            if (mx > dw - 1.f) mx = dw - 1.f;
            if (mx < 1.f) mx = 1.f;
            if (my > dh - 1.f) my = dh - 1.f;
            if (my < 1.f) my = 1.f;
            return true;
        }
        void write_viewport(uintptr_t cam, const Vec2i16& v)
        {
            // if (!cam || !g_proc || !Offsets::Camera::ViewportInt16) return;
            // g_proc->write<Vec2i16>(cam + Offsets::Camera::ViewportInt16, v);
            // g_spoofed.store(true, std::memory_order_release);
            (void)cam; (void)v;
        }
        void restore_viewport()
        {
            // if (!g_cam || g_dims_x < 1.f || g_dims_y < 1.f || !g_proc || !Offsets::Camera::ViewportInt16) return;
            // Vec2i16 v{
            //     (std::int16_t)std::lround(g_dims_x),
            //     (std::int16_t)std::lround(g_dims_y)
            // };
            // g_proc->write<Vec2i16>(g_cam + Offsets::Camera::ViewportInt16, v);
        }
        bool compute(Vec2i16& out)
        {
            if (!g_ctx.camera.addr) return false;
            math::vec3 world{
                g_tx.load(std::memory_order_relaxed),
                g_ty.load(std::memory_order_relaxed),
                g_tz.load(std::memory_order_relaxed)
            };
            float view[16]{};
            float dw = 0.f, dh = 0.f;
            if (!get_scene(view, dw, dh)) return false;
            float sx = 0.f, sy = 0.f;
            if (!world_to_screen(world, view, dw, dh, sx, sy)) return false;
            float mx = 0.f, my = 0.f;
            if (!get_mouse_in_viewport(dw, dh, mx, my)) return false;
            out = calc_viewport(sx, sy, dw, dh, mx, my);
            g_cam = g_ctx.camera.addr;
            g_dims_x = dw;
            g_dims_y = dh;
            return true;
        }
        DWORD WINAPI writer_thread(LPVOID)
        {
            SetThreadPriority(GetCurrentThread(), THREAD_PRIORITY_NORMAL);
            bool on = false;
            while (!g_stop.load(std::memory_order_acquire))
            {
                if (!g_active.load(std::memory_order_acquire))
                {
                    if (on)
                    {
                        restore_viewport();
                        g_spoofed.store(false, std::memory_order_release);
                        g_fails = 0;
                        on = false;
                    }
                    Sleep(16);
                    continue;
                }
                Vec2i16 v{};
                if (compute(v))
                {
                    Vec2i16 cur{};
                                        // Vec2i16 cur = (g_proc && Offsets::Camera::ViewportInt16) ? g_proc->read<Vec2i16>(g_cam + Offsets::Camera::ViewportInt16) : Vec2i16{};
                    if (cur.x != v.x || cur.y != v.y)
                        write_viewport(g_cam, v);
                    else
                        g_spoofed.store(true, std::memory_order_release);
                    g_last = v;
                    g_fails = 0;
                    on = true;
                }
                else if (on && g_fails < 40)
                {
                    ++g_fails;
                    write_viewport(g_cam, g_last);
                }
                else if (on)
                {
                    restore_viewport();
                    g_spoofed.store(false, std::memory_order_release);
                    on = false;
                    g_fails = 0;
                }
                Sleep(4);
            }
            restore_viewport();
            g_spoofed.store(false, std::memory_order_release);
            return 0;
        }
        void ensure_thread()
        {
            if (g_thread) return;
            g_stop.store(false, std::memory_order_release);
            g_thread = CreateThread(nullptr, 0, &writer_thread, nullptr, 0, nullptr);
            if (g_thread)
                SetThreadPriority(g_thread, THREAD_PRIORITY_NORMAL);
        }
        void set_target(const math::vec3& world)
        {
            ensure_thread();
            g_tx.store(world.x, std::memory_order_relaxed);
            g_ty.store(world.y, std::memory_order_relaxed);
            g_tz.store(world.z, std::memory_order_relaxed);
            g_active.store(true, std::memory_order_release);
        }
        struct CachedTarget
        {
            uintptr_t playerAddr = 0;
            uintptr_t characterAddr = 0;
            uintptr_t humanoidAddr = 0;
            uintptr_t targetPrim = 0;
            uintptr_t teamAddr = 0;
            int partIdx = -1;
            bool isBot = false;
            float botHp = 100.0f;
        };
        std::vector<CachedTarget> s_targets;
        std::chrono::steady_clock::time_point s_lastResolve{};
        std::chrono::steady_clock::time_point s_lastScan{};
        void resolve_targets()
        {
            s_targets.clear();
            int wantPart = settings::aim_part;
            std::vector<pcache::Entry> snap;
            {
                std::lock_guard<std::mutex> lk(pcache::mtx);
                snap = pcache::entries;
            }
            s_targets.reserve(snap.size());
            std::uintptr_t localAddr = g_ctx.local_player.addr;
            for (auto& e : snap)
            {
                if (!e.valid || e.player == localAddr)
                    continue;
                if (!e.humanoid)
                    continue;
                std::uintptr_t prim = pcache::aim_prim(e.lc, wantPart);
                if (!prim)
                    continue;
                CachedTarget t{};
                t.playerAddr = e.player;
                t.characterAddr = e.model;
                t.humanoidAddr = e.humanoid;
                t.targetPrim = prim;
                t.teamAddr = e.team;
                t.partIdx = wantPart;
                s_targets.push_back(t);
            }
            if (settings::aim_bots)
            {
                std::vector<BotAimTarget> bots;
                collect_bot_targets(bots);
                for (auto& b : bots)
                {
                    std::uintptr_t prim = (wantPart == 0) ? b.headPrim : b.rootPrim;
                    if (!prim)
                        prim = b.headPrim ? b.headPrim : b.rootPrim;
                    if (!prim)
                        continue;
                    CachedTarget t{};
                    t.playerAddr = b.inst;
                    t.characterAddr = b.inst;
                    t.humanoidAddr = b.humanoid;
                    t.targetPrim = prim;
                    t.teamAddr = 0;
                    t.partIdx = wantPart;
                    t.isBot = true;
                    t.botHp = b.hp;
                    s_targets.push_back(t);
                }
            }
        }
    }
    void clear()
    {
        g_active.store(false, std::memory_order_release);
        if (g_spoofed.load(std::memory_order_acquire)) {
            restore_viewport();
            g_spoofed.store(false, std::memory_order_release);
        }
    }
    void on_game_joined()
    {
        g_active.store(false, std::memory_order_release);
        g_spoofed.store(false, std::memory_order_release);
        g_cam = 0;
        g_dims_x = 0.f;
        g_dims_y = 0.f;
        g_last = {};
        g_fails = 0;
        s_targets.clear();
        s_lastResolve = std::chrono::steady_clock::time_point{};
        s_lastScan = std::chrono::steady_clock::time_point{};
    }
    void shutdown()
    {
        g_active.store(false, std::memory_order_release);
        s_targets.clear();
        if (!g_thread) return;
        g_stop.store(true, std::memory_order_release);
        WaitForSingleObject(g_thread, 1000);
        CloseHandle(g_thread);
        g_thread = nullptr;
        g_cam = 0;
        g_dims_x = g_dims_y = 0.f;
    }
    bool is_active()
    {
        return g_active.load(std::memory_order_acquire) &&
               g_spoofed.load(std::memory_order_acquire);
    }
    void run(int w, int h)
    {
        if (!g_ctx.ready || !g_ctx.camera || w <= 0 || h <= 0)
        {
            clear();
            thenwefuckin::aim::clear_debug_target();
            return;
        }
        auto now = std::chrono::steady_clock::now();
        if (now - s_lastScan < std::chrono::milliseconds(8))
            return;
        s_lastScan = now;
        if (pftarget::active())
        {
            pftarget::PfBest b{};
            if (!pftarget::select_best(w, h, b))
            {
                clear();
                thenwefuckin::aim::clear_debug_target();
                return;
            }
            thenwefuckin::aim::set_debug_target(b.world, b.model);
            set_target(b.world);
            return;
        }
        int wantPart = settings::aim_part;
        if (s_targets.empty()
            || now - s_lastResolve >= std::chrono::milliseconds(200)
            || s_targets[0].partIdx != wantPart)
        {
            resolve_targets();
            s_lastResolve = now;
            if (s_targets.empty())
            {
                clear();
                thenwefuckin::aim::clear_debug_target();
                return;
            }
        }
        float cx = static_cast<float>(w) * 0.5f;
        float cy = static_cast<float>(h) * 0.5f;
        const math::view_matrix& view = g_ctx.view;
        math::vec3 camPos = g_proc->read<math::vec3>(g_ctx.camera.addr + Offsets::Camera::Position);
        if (camPos.x == 0.0f && camPos.y == 0.0f && camPos.z == 0.0f)
            return;
        math::vec3 best{};
        bool found = false;
        const bool wide = settings::aim_360;
        const int prio = settings::aim_priority;
        float bestDist = (wide || prio != 0) ? 1e9f : settings::aim_fov;
        math::vec3 lpPos = g_ctx.local_pos;
        if (lpPos.x == 0.0f && lpPos.y == 0.0f && lpPos.z == 0.0f)
            lpPos = camPos;
        uintptr_t bestPlayer = 0;
        for (auto& t : s_targets)
        {
            if (thenwefuckin::aim::is_teammate(t.playerAddr, t.characterAddr, t.teamAddr))
                continue;
            if (t.isBot)
            {
                std::uintptr_t par = g_proc->read<std::uintptr_t>(t.characterAddr + Offsets::Instance::Parent);
                if (!par)
                    continue;
                float bhp = t.humanoidAddr ? g_proc->read<float>(t.humanoidAddr + Offsets::Humanoid::Health) : t.botHp;
                if (!health::check(bhp))
                    continue;
            }
            else
            {
                uintptr_t charAddr = g_proc->read<uintptr_t>(t.playerAddr + Offsets::Player::ModelInstance);
                if (charAddr != t.characterAddr)
                {
                    tracking::clear(t.playerAddr);
                    continue;
                }
                float hp = g_proc->read<float>(t.humanoidAddr + Offsets::Humanoid::Health);
                if (!health::check(hp))
                    continue;
            }
            math::vec3 pos = g_proc->read<math::vec3>(t.targetPrim + Offsets::Primitive::Position);
            if (pos.x == 0.0f && pos.y == 0.0f && pos.z == 0.0f)
                continue;
            tracking::push(t.playerAddr, pos.x, pos.y, pos.z);
            if (!distance::check(pos, camPos))
                continue;
            if (settings::aim_visible_check && !worldgeo::visible(camPos, pos))
                continue;
            math::vec2 s{};
            if (!projection::to_screen(pos, view, static_cast<float>(w), static_cast<float>(h), s))
                continue;
            float dx = s.x - cx;
            float dy = s.y - cy;
            float d = 0.0f;
            if (wide || prio == 2)
                d = (pos - camPos).length();
            else if (prio == 1)
                d = (pos - lpPos).length();
            else
                d = sqrtf(dx * dx + dy * dy);
            if (d < bestDist)
            {
                bestDist = d;
                best = pos;
                bestPlayer = t.playerAddr;
                found = true;
            }
        }
        if (!found)
        {
            clear();
            thenwefuckin::aim::clear_debug_target();
            return;
        }
        {
            tracking::Velocity tv{};
            bool haveTv = bestPlayer && tracking::sample(bestPlayer, tv);
            if (settings::aim_prediction && haveTv)
            {
                if (settings::aim_pred_mode == 1)
                {
                    predict::fallen_update_weapon_auto();
                    float bv = predict::fallen_get_bullet_velocity(predict::fallen_get_local_weapon());
                    if (bv > 0.0f)
                    {
                        math::vec3 tp = best;
                        math::vec3 tvel{ tv.vx * tv.damp, tv.vy, tv.vz * tv.damp };
                        predict::fallen_predict(tp, camPos, tvel, bv, g_ctx.local_velocity);
                        best = tp;
                    }
                }
                else
                {
                    float scanDt = 0.004f;
                    float smoothLag = 0.0f;
                    if (settings::aim_smoothing_enabled)
                    {
                        float sx = settings::aim_smoothing_x;
                        if (sx < 1.0f) sx = 1.0f;
                        smoothLag = (sx - 1.0f) * scanDt;
                    }
                    float leadT = scanDt + smoothLag;
                    float damp = tv.damp;
                    float airDampY = tv.airborne ? 0.35f : 1.0f;
                    math::vec3 lv = g_ctx.local_velocity;
                    best.x += (tv.vx - lv.x) * leadT * damp;
                    best.y += (tv.vy - lv.y) * leadT * damp * airDampY;
                    best.z += (tv.vz - lv.z) * leadT * damp;
                    best.y += settings::aim_pred_height;
                    float fvx = tv.vx * tv.damp;
                    float fvz = tv.vz * tv.damp;
                    float fl = sqrtf(fvx * fvx + fvz * fvz);
                    if (fl > 0.01f && settings::aim_pred_forward != 0.0f)
                    {
                        best.x += fvx / fl * settings::aim_pred_forward;
                        best.z += fvz / fl * settings::aim_pred_forward;
                    }
                }
            }
        }
        thenwefuckin::aim::set_debug_target(best, bestPlayer);
        set_target(best);
    }
}

#include "../visual/core/visual.h"
#include "../../utility/cache/cache.h"
#include "../../utility/struct/world2screen.h"
#include "../../utility/struct/offsets.h"
#include "../../menu/overlay/settings.h"
#include <Windows.h>
#include <atomic>
#include <chrono>
#include <cmath>
#include <cstdint>
#include <cstring>
#include <mutex>
#include <thread>
#include <vector>
namespace thenwefuckin::aim::wraith
{
    namespace
    {
        std::atomic<bool> s_run{ false };
        std::atomic<bool> s_active{ false };
        std::atomic<std::uintptr_t> s_waddr{ 0 };
        std::atomic<bool> s_isPart{ false };
        float s_blob[12]{};
        std::mutex s_blobMtx;
        std::thread s_thread;
        bool s_started = false;
        void apply_blob(std::uintptr_t addr, bool isPart, const float blob[12])
        {
            if (!addr || !g_proc)
                return;
            if (isPart)
                g_proc->write_buf(addr + Offsets::Primitive::Rotation, blob, sizeof(float) * 12);
            else
                g_proc->write_buf(addr + Offsets::Camera::Rotation, blob, sizeof(float) * 12);
        }
        void writer_loop()
        {
            while (s_run.load(std::memory_order_acquire))
            {
                if (s_active.load(std::memory_order_acquire))
                {
                    float blob[12];
                    std::uintptr_t addr = 0;
                    bool isPart = false;
                    {
                        std::lock_guard<std::mutex> lk(s_blobMtx);
                        memcpy(blob, s_blob, sizeof(blob));
                        addr = s_waddr.load(std::memory_order_relaxed);
                        isPart = s_isPart.load(std::memory_order_relaxed);
                    }
                    apply_blob(addr, isPart, blob);
                    if (GetAsyncKeyState(VK_LBUTTON) & 0x8000)
                        apply_blob(addr, isPart, blob);
                }
                bool held = (GetAsyncKeyState(VK_LBUTTON) & 0x8000) != 0;
                std::this_thread::sleep_for(std::chrono::milliseconds(
                    (s_active.load(std::memory_order_acquire) && held) ? 1 : 10));
            }
        }
        void ensure_writer()
        {
            if (s_started)
                return;
            s_started = true;
            s_run.store(true, std::memory_order_release);
            try
            {
                s_thread = std::thread(writer_loop);
            }
            catch (...)
            {
                s_started = false;
                s_run.store(false, std::memory_order_release);
            }
        }
        bool resolve_target(std::uintptr_t& outAddr, bool& outIsPart)
        {
            outAddr = 0;
            outIsPart = false;
            if (!g_ctx.workspace)
                return false;
            std::uintptr_t camParent = 0;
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
                    std::uintptr_t prim = ch.primitive();
                    if (prim)
                    {
                        outAddr = prim;
                        outIsPart = true;
                        return true;
                    }
                    break;
                }
            }
            outAddr = camParent;
            outIsPart = false;
            return true;
        }
        math::vec3 target_pos(std::uintptr_t addr, bool isPart, bool& ok)
        {
            ok = false;
            if (!addr || !g_proc)
                return {};
            math::vec3 p = isPart
                ? g_proc->read<math::vec3>(addr + Offsets::Primitive::Position)
                : g_proc->read<math::vec3>(addr + Offsets::Camera::Position);
            if (p.x == 0.0f && p.y == 0.0f && p.z == 0.0f)
                return {};
            ok = true;
            return p;
        }
        bool current_forward(std::uintptr_t addr, bool isPart, math::vec3& fwd)
        {
            if (!addr || !g_proc)
                return false;
            math::frame cf = isPart
                ? g_proc->read<math::frame>(addr + Offsets::Primitive::Rotation)
                : g_proc->read<math::frame>(addr + Offsets::Camera::Rotation);
            fwd = math::vec3{ -cf.rot[2], -cf.rot[5], -cf.rot[8] };
            if (fwd.length() < 0.000001f)
                return false;
            fwd = fwd / fwd.length();
            return true;
        }
        void set_active(bool on, const math::vec3& target)
        {
            if (!on)
            {
                s_active.store(false, std::memory_order_release);
                return;
            }
            if (target.x == 0.0f && target.y == 0.0f && target.z == 0.0f)
                return;
            std::uintptr_t addr = 0;
            bool isPart = false;
            if (!resolve_target(addr, isPart))
            {
                s_active.store(false, std::memory_order_release);
                return;
            }
            bool posOk = false;
            math::vec3 pos = target_pos(addr, isPart, posOk);
            if (!posOk)
                return;
            math::vec3 wantFwd = target - pos;
            if (wantFwd.length() < 0.000001f)
                return;
            wantFwd = wantFwd / wantFwd.length();
            float curYaw = 0.0f, curPitch = 0.0f;
            math::vec3 curFwd{};
            if (current_forward(addr, isPart, curFwd))
            {
                curPitch = asinf(std::clamp(curFwd.y, -1.0f, 1.0f));
                curYaw = atan2f(curFwd.x, -curFwd.z);
            }
            float wantPitch = asinf(std::clamp(wantFwd.y, -1.0f, 1.0f));
            float wantYaw = atan2f(wantFwd.x, -wantFwd.z);
            float newYaw = wantYaw, newPitch = wantPitch;
            smooth::calculate(curYaw, curPitch, wantYaw, wantPitch, newYaw, newPitch);
            float cp = cosf(newPitch);
            math::vec3 look{ sinf(newYaw) * cp, sinf(newPitch), -cosf(newYaw) * cp };
            look = look.normalized();
            if (look.length() < 0.000001f)
                return;
            math::vec3 worldUp{ 0.0f, 1.0f, 0.0f };
            math::vec3 right{
                look.y * worldUp.z - look.z * worldUp.y,
                look.z * worldUp.x - look.x * worldUp.z,
                look.x * worldUp.y - look.y * worldUp.x
            };
            if (right.length() < 0.000001f)
                return;
            right = right / right.length();
            math::vec3 up{
                right.y * look.z - right.z * look.y,
                right.z * look.x - right.x * look.z,
                right.x * look.y - right.y * look.x
            };
            if (up.length() < 0.000001f)
                return;
            up = up / up.length();
            math::vec3 back = look * -1.0f;
            float blob[12] = {
                right.x, up.x, back.x,
                right.y, up.y, back.y,
                right.z, up.z, back.z,
                pos.x, pos.y, pos.z
            };
            apply_blob(addr, isPart, blob);
            {
                std::lock_guard<std::mutex> lk(s_blobMtx);
                memcpy(s_blob, blob, sizeof(blob));
                s_waddr.store(addr, std::memory_order_relaxed);
                s_isPart.store(isPart, std::memory_order_relaxed);
            }
            ensure_writer();
            s_active.store(true, std::memory_order_release);
        }
        struct CachedTarget
        {
            uintptr_t playerAddr = 0;
            uintptr_t characterAddr = 0;
            uintptr_t humanoidAddr = 0;
            uintptr_t targetPrim = 0;
            uintptr_t teamAddr = 0;
            int partIdx = -1;
            bool isBot = false;
            float botHp = 100.0f;
        };
        std::vector<CachedTarget> s_targets;
        std::chrono::steady_clock::time_point s_lastResolve{};
        std::chrono::steady_clock::time_point s_lastScan{};
        void resolve_targets()
        {
            s_targets.clear();
            int wantPart = settings::aim_part;
            auto list = g_ctx.player_list();
            s_targets.reserve(list.size());
            for (auto& entry : list)
            {
                if (entry.addr == g_ctx.local_player.addr)
                    continue;
                node character = g_ctx.get_character(entry);
                if (!character)
                    continue;
                uintptr_t charAddr = character.addr;
                node humanoid = find_live_humanoid(character);
                if (!humanoid)
                    continue;
                node targetPart = resolve_part(character, wantPart);
                if (!targetPart)
                    targetPart = character.find_child("Head");
                if (!targetPart)
                    continue;
                uintptr_t prim = targetPart.primitive();
                if (!prim)
                    continue;
                CachedTarget t{};
                t.playerAddr = entry.addr;
                t.characterAddr = charAddr;
                t.humanoidAddr = humanoid.addr;
                t.targetPrim = prim;
                t.teamAddr = g_proc ? g_proc->read<uintptr_t>(entry.addr + Offsets::Player::Team) : 0;
                t.partIdx = wantPart;
                s_targets.push_back(t);
            }
            if (settings::aim_bots)
            {
                std::vector<BotAimTarget> bots;
                collect_bot_targets(bots);
                for (auto& b : bots)
                {
                    std::uintptr_t prim = (wantPart == 0) ? b.headPrim : b.rootPrim;
                    if (!prim)
                        prim = b.headPrim ? b.headPrim : b.rootPrim;
                    if (!prim)
                        continue;
                    CachedTarget t{};
                    t.playerAddr = b.inst;
                    t.characterAddr = b.inst;
                    t.humanoidAddr = b.humanoid;
                    t.targetPrim = prim;
                    t.teamAddr = 0;
                    t.partIdx = wantPart;
                    t.isBot = true;
                    t.botHp = b.hp;
                    s_targets.push_back(t);
                }
            }
        }
    }
    bool is_active()
    {
        return s_active.load(std::memory_order_acquire);
    }
    void idle()
    {
        s_active.store(false, std::memory_order_release);
        s_targets.clear();
    }
    void on_game_joined()
    {
        s_active.store(false, std::memory_order_release);
        s_waddr.store(0, std::memory_order_relaxed);
        s_isPart.store(false, std::memory_order_relaxed);
        {
            std::lock_guard<std::mutex> lk(s_blobMtx);
            memset(s_blob, 0, sizeof(s_blob));
        }
        s_targets.clear();
        s_lastResolve = std::chrono::steady_clock::time_point{};
        s_lastScan = std::chrono::steady_clock::time_point{};
    }
    void shutdown()
    {
        s_active.store(false, std::memory_order_release);
        s_run.store(false, std::memory_order_release);
        s_targets.clear();
        if (s_thread.joinable())
        {
            try { s_thread.join(); }
            catch (...) {}
        }
        s_started = false;
    }
    void run(int w, int h)
    {
        if (!g_ctx.ready || !g_ctx.camera || w <= 0 || h <= 0)
        {
            set_active(false, math::vec3{});
            thenwefuckin::aim::clear_debug_target();
            return;
        }
        auto now = std::chrono::steady_clock::now();
        if (now - s_lastScan < std::chrono::milliseconds(4))
            return;
        s_lastScan = now;
        if (pftarget::active())
        {
            pftarget::PfBest b{};
            if (!pftarget::select_best(w, h, b))
            {
                set_active(false, math::vec3{});
                thenwefuckin::aim::clear_debug_target();
                return;
            }
            thenwefuckin::aim::set_debug_target(b.world, b.model);
            set_active(true, b.world);
            return;
        }
        int wantPart = settings::aim_part;
        if (s_targets.empty()
            || now - s_lastResolve >= std::chrono::milliseconds(200)
            || s_targets[0].partIdx != wantPart)
        {
            resolve_targets();
            s_lastResolve = now;
            if (s_targets.empty())
            {
                set_active(false, math::vec3{});
                thenwefuckin::aim::clear_debug_target();
                return;
            }
        }
        float cx = static_cast<float>(w) * 0.5f;
        float cy = static_cast<float>(h) * 0.5f;
        const math::view_matrix& view = g_ctx.view;
        math::vec3 camPos = g_proc->read<math::vec3>(g_ctx.camera.addr + Offsets::Camera::Position);
        if (camPos.x == 0.0f && camPos.y == 0.0f && camPos.z == 0.0f)
            return;
        math::vec3 best{};
        bool found = false;
        const bool wide = settings::aim_360;
        const int prio = settings::aim_priority;
        float bestDist = (wide || prio != 0) ? 1e9f : settings::aim_fov;
        math::vec3 lpPos = g_ctx.local_pos;
        if (lpPos.x == 0.0f && lpPos.y == 0.0f && lpPos.z == 0.0f)
            lpPos = camPos;
        uintptr_t bestPlayer = 0;
        for (auto& t : s_targets)
        {
            if (thenwefuckin::aim::is_teammate(t.playerAddr, t.characterAddr, t.teamAddr))
                continue;
            if (t.isBot)
            {
                std::uintptr_t par = g_proc->read<std::uintptr_t>(t.characterAddr + Offsets::Instance::Parent);
                if (!par)
                    continue;
                float bhp = t.humanoidAddr ? g_proc->read<float>(t.humanoidAddr + Offsets::Humanoid::Health) : t.botHp;
                if (!health::check(bhp))
                    continue;
            }
            else
            {
                uintptr_t charAddr = g_proc->read<uintptr_t>(t.playerAddr + Offsets::Player::ModelInstance);
                if (charAddr != t.characterAddr)
                {
                    tracking::clear(t.playerAddr);
                    continue;
                }
                float hp = g_proc->read<float>(t.humanoidAddr + Offsets::Humanoid::Health);
                if (!health::check(hp))
                    continue;
            }
            math::vec3 pos = g_proc->read<math::vec3>(t.targetPrim + Offsets::Primitive::Position);
            if (pos.x == 0.0f && pos.y == 0.0f && pos.z == 0.0f)
                continue;
            tracking::push(t.playerAddr, pos.x, pos.y, pos.z);
            if (!distance::check(pos, camPos))
                continue;
            if (settings::aim_visible_check && !worldgeo::visible(camPos, pos))
                continue;
            math::vec2 s{};
            if (!projection::to_screen(pos, view, static_cast<float>(w), static_cast<float>(h), s))
                continue;
            float dx = s.x - cx;
            float dy = s.y - cy;
            float d = 0.0f;
            if (wide || prio == 2)
                d = (pos - camPos).length();
            else if (prio == 1)
                d = (pos - lpPos).length();
            else
                d = sqrtf(dx * dx + dy * dy);
            if (d < bestDist)
            {
                bestDist = d;
                best = pos;
                bestPlayer = t.playerAddr;
                found = true;
            }
        }
        if (!found)
        {
            set_active(false, math::vec3{});
            thenwefuckin::aim::clear_debug_target();
            return;
        }
        {
            tracking::Velocity tv{};
            bool haveTv = bestPlayer && tracking::sample(bestPlayer, tv);
            if (settings::aim_prediction && haveTv)
            {
                if (settings::aim_pred_mode == 1)
                {
                    predict::fallen_update_weapon_auto();
                    float bv = predict::fallen_get_bullet_velocity(predict::fallen_get_local_weapon());
                    if (bv > 0.0f)
                    {
                        math::vec3 tp = best;
                        math::vec3 tvel{ tv.vx * tv.damp, tv.vy, tv.vz * tv.damp };
                        predict::fallen_predict(tp, camPos, tvel, bv, g_ctx.local_velocity);
                        best = tp;
                    }
                }
                else
                {
                    float scanDt = 0.004f;
                    float smoothLag = 0.0f;
                    if (settings::aim_smoothing_enabled)
                    {
                        float sx = settings::aim_smoothing_x;
                        if (sx < 1.0f) sx = 1.0f;
                        smoothLag = (sx - 1.0f) * scanDt;
                    }
                    float leadT = scanDt + smoothLag;
                    float damp = tv.damp;
                    float airDampY = tv.airborne ? 0.35f : 1.0f;
                    math::vec3 lv = g_ctx.local_velocity;
                    best.x += (tv.vx - lv.x) * leadT * damp;
                    best.y += (tv.vy - lv.y) * leadT * damp * airDampY;
                    best.z += (tv.vz - lv.z) * leadT * damp * airDampY;
                    best.y += settings::aim_pred_height;
                    float fvx = tv.vx * tv.damp;
                    float fvz = tv.vz * tv.damp;
                    float fl = sqrtf(fvx * fvx + fvz * fvz);
                    if (fl > 0.01f && settings::aim_pred_forward != 0.0f)
                    {
                        best.x += fvx / fl * settings::aim_pred_forward;
                        best.z += fvz / fl * settings::aim_pred_forward;
                    }
                }
            }
        }
        thenwefuckin::aim::set_debug_target(best, bestPlayer);
        set_active(true, best);
    }
}

#include "../visual/core/visual.h"
#include "../../utility/struct/offsets.h"
#include "../../menu/overlay/settings.h"
#include "../../menu/core/gui/menu.h"
#include <Windows.h>
#include <chrono>
#include <cmath>
#include <vector>

namespace thenwefuckin::aim
{
	void run_camera(int w, int h);
	void run_mouse(int w, int h);
	void clear();
	void reset_runtime_state();
	namespace
	{
		math::vec3 s_debugTarget{};
		uintptr_t s_debugPlayer = 0;
		bool s_hasDebugTarget = false;
		std::chrono::steady_clock::time_point s_debugT{};
		uintptr_t s_prevPlayer = 0;
		std::chrono::steady_clock::time_point s_prevT{};
	}
	static bool debug_fresh()
	{
		if (!s_hasDebugTarget)
			return false;
		if (std::chrono::steady_clock::now() - s_debugT > std::chrono::milliseconds(300))
		{
			s_hasDebugTarget = false;
			s_debugPlayer = 0;
			return false;
		}
		return true;
	}
	void set_debug_target(const math::vec3& world, uintptr_t playerAddr)
	{
		auto now = std::chrono::steady_clock::now();
		if (s_hasDebugTarget && playerAddr != s_debugPlayer)
		{
			s_prevPlayer = s_debugPlayer;
			s_prevT = now;
		}
		s_debugTarget = world;
		s_debugPlayer = playerAddr;
		s_hasDebugTarget = true;
		s_debugT = now;
	}
	void clear_debug_target()
	{
		s_hasDebugTarget = false;
		s_debugPlayer = 0;
	}
	bool debug_target(math::vec3& out)
	{
		if (!debug_fresh())
			return false;
		out = s_debugTarget;
		return true;
	}
	bool debug_target_player(uintptr_t& out)
	{
		if (!debug_fresh())
			return false;
		out = s_debugPlayer;
		return true;
	}
	bool debug_recent_player(uintptr_t addr)
	{
		if (addr == 0)
			return false;
		auto now = std::chrono::steady_clock::now();
		if (s_hasDebugTarget && now - s_debugT <= std::chrono::milliseconds(300) && addr == s_debugPlayer)
			return true;
		if (s_prevPlayer != 0 && addr == s_prevPlayer && now - s_prevT <= std::chrono::milliseconds(750))
			return true;
		return false;
	}
	bool debug_in_use()
	{
		auto now = std::chrono::steady_clock::now();
		if (s_hasDebugTarget && now - s_debugT <= std::chrono::milliseconds(300))
			return true;
		if (s_prevPlayer != 0 && now - s_prevT <= std::chrono::milliseconds(750))
			return true;
		return false;
	}
	uintptr_t local_team_addr()
	{
		if (!settings::aim_team_check)
			return 0;
		if (!g_proc || !g_proc->connected())
			return 0;
		if (!g_ctx.local_player.addr)
			return 0;
		return g_proc->read<uintptr_t>(g_ctx.local_player.addr + Offsets::Player::Team);
	}
	void collect_bot_targets(std::vector<BotAimTarget>& out)
	{
		out.clear();
		if (!settings::aim_bots)
			return;
		if (!g_proc || !g_proc->connected() || !g_ctx.workspace)
			return;

		world::refresh_entries();
		if (world::g_entries.empty())
			return;

		uintptr_t localChar = 0;
		if (g_ctx.local_player)
		{
			node lc = g_ctx.get_character(g_ctx.local_player);
			if (lc)
				localChar = lc.addr;
		}
		out.reserve(world::g_entries.size());
		for (auto& e : world::g_entries)
		{
			if (!e.bots || !e.inst)
				continue;
			if (localChar && (e.inst == localChar))
				continue;
			uintptr_t par = g_proc->read<uintptr_t>(e.inst + Offsets::Instance::Parent);
			if (!par)
				continue;
			if (localChar && par == localChar)
				continue;
			uintptr_t headPrim = e.headPrim;
			uintptr_t rootPrim = e.rootPrim;
			if (!headPrim && !rootPrim)
				continue;
			BotAimTarget b{};
			b.inst = e.inst;
			b.humanoid = e.humanoid;
			b.headPrim = headPrim;
			b.rootPrim = rootPrim;
			if (e.humanoid)
			{
				float bhp = g_proc->read<float>(e.humanoid + Offsets::Humanoid::Health);
				b.hp = (std::isfinite(bhp) && bhp > 0.0f) ? bhp : 0.0f;
			}
			else if (e.hpValid && std::isfinite(e.hp) && e.hp > 0.0f)
			{
				b.hp = e.hp;
			}
			else
			{
				b.hp = 100.0f;
			}
			out.push_back(b);
		}
	}
	bool should_skip_teammate(uintptr_t localTeam, uintptr_t targetTeam)
	{
		if (!settings::aim_team_check)
			return false;
		if (!localTeam || !targetTeam)
			return false;
		return localTeam == targetTeam;
	}
	bool is_teammate(uintptr_t playerAddr, uintptr_t characterAddr, uintptr_t teamAddr)
	{
		if (!settings::aim_team_check)
			return false;
		uintptr_t localTeam = local_team_addr();
		if (localTeam && teamAddr && localTeam == teamAddr)
			return true;
		if (pftarget::active() && characterAddr)
		{
			for (auto& p : PfCache::players)
			{
				if (!p.isValid || p.modelAddr != characterAddr)
					continue;
				if (p.modelAddr == PfCache::localCharacterAddr)
					return true;
				return PfCache::IsTeammate(p);
			}
		}
		(void)playerAddr;
		return false;
	}
	long long player_uid(uintptr_t playerAddr)
	{
		if (!playerAddr || !g_proc || !g_proc->connected())
			return 0;
		return g_proc->read<long long>(playerAddr + Offsets::Player::UserId);
	}
	void on_game_joined()
	{
		s_hasDebugTarget = false;
		s_debugPlayer = 0;
		s_prevPlayer = 0;
		tracking::clear_all();
		reset_runtime_state();
		viewport::on_game_joined();
		wraith::on_game_joined();
		autoshoot::on_game_joined();
	}
	node resolve_part(const node& character, int partIdx)
	{
		switch (partIdx)
		{
		case 0:
			return character.find_child("Head");
		case 1:
		{
			node t = character.find_child("UpperTorso");
			if (!t) t = character.find_child("Torso");
			if (!t) t = character.find_child("HumanoidRootPart");
			return t;
		}
		case 2:
		{
			node hrp = character.find_child("HumanoidRootPart");
			if (!hrp) hrp = character.find_child("Torso");
			if (!hrp) hrp = character.find_child("UpperTorso");
			return hrp;
		}
		case 3:
		{
			node a = character.find_child("LeftUpperArm");
			if (!a) a = character.find_child("Left Arm");
			if (!a) a = character.find_child("LeftLowerArm");
			return a;
		}
		case 4:
		{
			node a = character.find_child("RightUpperArm");
			if (!a) a = character.find_child("Right Arm");
			if (!a) a = character.find_child("RightLowerArm");
			return a;
		}
		case 5:
		{
			node l = character.find_child("LeftUpperLeg");
			if (!l) l = character.find_child("Left Leg");
			if (!l) l = character.find_child("LeftLowerLeg");
			return l;
		}
		case 6:
		{
			node l = character.find_child("RightUpperLeg");
			if (!l) l = character.find_child("Right Leg");
			if (!l) l = character.find_child("RightLowerLeg");
			return l;
		}
		default:
			return character.find_child("Head");
		}
	}
	void run(int w, int h)
	{
		static int lastMethod = -1;
		const bool keyOn = settings::aim_enabled &&
			Menu::IsMenuKeyActive("##aim_key", settings::aim_key, settings::aim_key_mode);

		if (lastMethod != settings::aim_method)
		{
			clear();
			clear_debug_target();
			lastMethod = settings::aim_method;
		}

		if (!keyOn)
		{
			clear();
			clear_debug_target();
		}
		else if (settings::aim_method == 0)
		{
			run_camera(w, h);
		}
		else if (settings::aim_method == 1)
		{
			run_mouse(w, h);
		}
		else
		{
			clear();
			clear_debug_target();
		}

		viewport::clear();
		wraith::idle();
		if (settings::aim_autoshoot)
		{
			bool keyActive = (settings::aim_autoshoot_key == 0) || Menu::IsMenuKeyActive("##autoshoot_key", settings::aim_autoshoot_key, settings::aim_autoshoot_key_mode);
			if (keyActive)
			{
				autoshoot::run(w, h);
			}
		}
	}
}

#include "../../utility/cache/cache.h"
#include "../../utility/struct/world2screen.h"
#include "../../utility/global/globals.h"
#include <mutex>
#include <algorithm>
#include <cfloat>

namespace thenwefuckin::aim
{
	namespace
	{
		struct CachedTarget
		{
			uintptr_t playerAddr = 0;
			uintptr_t characterAddr = 0;
			uintptr_t humanoidAddr = 0;
			uintptr_t teamAddr = 0;
			visual::LimbCache lc{};
			bool isBot = false;
			float botHp = 100.0f;
		};
		std::vector<CachedTarget> s_targets;
		std::chrono::steady_clock::time_point s_lastScan{};

		uintptr_t s_lockedPlayer = 0;
		std::chrono::steady_clock::time_point s_lastSwitchTime{};

		bool s_hasSmoothState = false;
		uintptr_t s_smoothPlayer = 0;
		bool s_mouseSmoothInitialized = false;
		std::chrono::steady_clock::time_point s_lastFrameTime{};

		float s_remX = 0.0f;
		float s_remY = 0.0f;
		std::chrono::steady_clock::time_point s_lastSend{};

		// Mouse mode uses the selected target part; camera mode may choose from the
		// configured hitbox mask by screen-space proximity.
		bool best_hitbox_for(const CachedTarget& t, const math::view_matrix& view, int w, int h,
			const math::vec2& refPoint, bool mouseMode, math::vec3& outPos)
		{
			const int selectedPart = std::clamp(settings::aim_part, 0, 6);
			const int mask = mouseMode
				? (1 << selectedPart)
				: (settings::aim_parts_mask != 0 ? settings::aim_parts_mask : 1);
			float bestD2 = FLT_MAX;
			bool found = false;
			for (int pi = 0; pi < 7; ++pi)
			{
				if (!(mask & (1 << pi)))
					continue;
				uintptr_t prim = t.isBot
					? (pi == 0 ? t.lc.headPrim : t.lc.rootPrim)
					: pcache::aim_prim(t.lc, pi);
				if (!prim)
					continue;
				math::vec3 pos = g_proc->read<math::vec3>(prim + Offsets::Primitive::Position);
				if (pos.x == 0.0f && pos.y == 0.0f && pos.z == 0.0f)
					continue;
				math::vec2 sp{};
				if (!projection::to_screen(pos, view, (float)w, (float)h, sp))
					continue;
				float dx = sp.x - refPoint.x;
				float dy = sp.y - refPoint.y;
				float d2 = dx * dx + dy * dy;
				if (d2 < bestD2)
				{
					bestD2 = d2;
					outPos = pos;
					found = true;
				}
			}
			return found;
		}

		void resolve_targets()
		{
			s_targets.clear();
			std::vector<pcache::Entry> snap;
			{
				std::lock_guard<std::mutex> lk(pcache::mtx);
				snap = pcache::entries;
			}
			s_targets.reserve(snap.size());
			std::uintptr_t localAddr = g_ctx.local_player.addr;
			for (auto& e : snap)
			{
				if (!e.valid || e.player == localAddr)
					continue;
				if (!e.humanoid)
					continue;
				CachedTarget t{};
				t.playerAddr = e.player;
				t.characterAddr = e.model;
				t.humanoidAddr = e.humanoid;
				t.teamAddr = e.team;
				t.lc = e.lc;
				s_targets.push_back(t);
			}
			if (settings::aim_bots)
			{
				std::vector<BotAimTarget> bots;
				collect_bot_targets(bots);
				for (auto& b : bots)
				{
					CachedTarget t{};
					t.playerAddr = b.inst;
					t.characterAddr = b.inst;
					t.humanoidAddr = b.humanoid;
					t.teamAddr = 0;
					t.isBot = true;
					t.botHp = b.hp;
					t.lc.headPrim = b.headPrim;
					t.lc.rootPrim = b.rootPrim;
					s_targets.push_back(t);
				}
			}
		}
	}

	void reset_runtime_state()
	{
		s_targets.clear();
		s_lastScan = std::chrono::steady_clock::time_point{};
		s_lockedPlayer = 0;
		s_lastSwitchTime = std::chrono::steady_clock::now();
		s_hasSmoothState = false;
		s_smoothPlayer = 0;
		s_mouseSmoothInitialized = false;
		s_lastFrameTime = std::chrono::steady_clock::time_point{};
		s_lastSend = std::chrono::steady_clock::time_point{};
		s_remX = 0.0f;
		s_remY = 0.0f;
	}

	namespace
	{
		bool is_whitelisted_target(const CachedTarget& t)
		{
			if (t.isBot) return false;
			const auto role = visual::players::friends::get_role(t.playerAddr,
				static_cast<std::uint64_t>(player_uid(t.playerAddr)));
			return role == visual::players::friends::PlayerRole::Whitelist;
		}
		bool is_priority_target(const CachedTarget& t)
		{
			if (t.isBot) return false;
			const long long uid = player_uid(t.playerAddr);
			return settings::is_priority_uid(uid) ||
				visual::players::friends::get_role(t.playerAddr, static_cast<std::uint64_t>(uid)) ==
				visual::players::friends::PlayerRole::Priority;
		}
		bool is_whitelisted_model(std::uintptr_t modelAddr)
		{
			if (!modelAddr) return false;
			std::lock_guard<std::mutex> lock(pcache::mtx);
			for (const auto& entry : pcache::entries)
			{
				if (!entry.valid || entry.model != modelAddr) continue;
				return visual::players::friends::get_role(entry.player,
					static_cast<std::uint64_t>(player_uid(entry.player))) ==
					visual::players::friends::PlayerRole::Whitelist;
			}
			return false;
		}
		bool target_alive(const CachedTarget& t, float& hpOut)
		{
			if (t.isBot)
			{
				uintptr_t par = t.characterAddr ? g_proc->read<uintptr_t>(t.characterAddr + Offsets::Instance::Parent) : 0;
				if (!par)
					return false;
				hpOut = t.humanoidAddr ? g_proc->read<float>(t.humanoidAddr + Offsets::Humanoid::Health) : t.botHp;
				return health::check(hpOut);
			}
			uintptr_t charAddr = g_proc->read<uintptr_t>(t.playerAddr + Offsets::Player::ModelInstance);
			if (charAddr != t.characterAddr)
			{
				tracking::clear(t.playerAddr);
				return false;
			}
			hpOut = g_proc->read<float>(t.humanoidAddr + Offsets::Humanoid::Health);
			return health::check(hpOut);
		}

		// Shared acquisition + per-frame hitbox pick used by both Camera and Mouse
		// backends. refPoint is screen-center for Camera, cursor position for Mouse
		// (both currently use screen-center since the overlay/camera is locked).
		bool acquire(int w, int h, const math::view_matrix& view, const math::vec3& camPos,
			const math::vec2& refPoint, bool mouseMode, math::vec3& outWorld, uintptr_t& outPlayer)
		{
			auto now = std::chrono::steady_clock::now();
			const bool wide = settings::aim_360;
			const int prio = settings::aim_priority;
			const int prioMode = settings::aim_priority_mode;
			math::vec3 lpPos = g_ctx.local_pos;
			if (lpPos.x == 0.0f && lpPos.y == 0.0f && lpPos.z == 0.0f)
				lpPos = camPos;

			// Validate currently locked target first (reference-style: drop lock if
			// dead, teammate-whitelisted, or (non-sticky) walked outside FOV).
			if (s_lockedPlayer != 0)
			{
				bool stillValid = false;
				for (auto& t : s_targets)
				{
					if (t.playerAddr != s_lockedPlayer)
						continue;
					if (is_teammate(t.playerAddr, t.characterAddr, t.teamAddr) ||
						is_whitelisted_target(t) ||
						(prioMode == 2 && !is_priority_target(t)))
						break;
					float hp = 0.0f;
					if (!target_alive(t, hp))
						break;
					if (!settings::aim_sticky)
					{
						math::vec3 pos{};
						if (!best_hitbox_for(t, view, w, h, refPoint, mouseMode, pos))
							break;
						math::vec2 sp{};
						if (!projection::to_screen(pos, view, (float)w, (float)h, sp))
							break;
						float dx = sp.x - refPoint.x;
						float dy = sp.y - refPoint.y;
						float d = wide ? (pos - camPos).length() : sqrtf(dx * dx + dy * dy);
						if (!wide && d > settings::aim_fov)
							break;
					}
					stillValid = true;
					break;
				}
				if (!stillValid)
				{
					s_lockedPlayer = 0;
					s_lastSwitchTime = now;
				}
			}

			bool shouldAcquire = (s_lockedPlayer == 0) || (!settings::aim_sticky);
			if (shouldAcquire)
			{
				if (shouldAcquire)
				{
					float bestMetric = FLT_MAX;
					float bestCursorDist = FLT_MAX;
					uintptr_t bestAddr = 0;

					for (auto& t : s_targets)
					{
						if (is_teammate(t.playerAddr, t.characterAddr, t.teamAddr) || is_whitelisted_target(t))
							continue;
						bool isPriority = is_priority_target(t);
						if (prioMode == 2 && !isPriority)
							continue;
						float hp = 0.0f;
						if (!target_alive(t, hp))
							continue;
						math::vec3 pos{};
						if (!best_hitbox_for(t, view, w, h, refPoint, mouseMode, pos))
							continue;
						tracking::push(t.playerAddr, pos.x, pos.y, pos.z);
						if (!distance::check(pos, camPos))
							continue;
						if (settings::aim_visible_check && !worldgeo::visible(camPos, pos))
							continue;
						math::vec2 sp{};
						if (!projection::to_screen(pos, view, (float)w, (float)h, sp))
							continue;
						float dx = sp.x - refPoint.x;
						float dy = sp.y - refPoint.y;
						float cursorDist = sqrtf(dx * dx + dy * dy);
						if (!wide && cursorDist > settings::aim_fov)
							continue;

						float metric;
						switch (prio)
						{
						case 1: { math::vec3 d2 = pos - lpPos; metric = sqrtf(d2.x * d2.x + d2.y * d2.y + d2.z * d2.z); break; }
						case 2: { math::vec3 d2 = pos - camPos; metric = sqrtf(d2.x * d2.x + d2.y * d2.y + d2.z * d2.z); break; }
						default: metric = cursorDist; break;
						}

						auto consider = [&](float& bm, float& bc, uintptr_t& ba)
							{
								bool better = (metric < bm - 0.5f) || (metric <= bm + 0.5f && cursorDist < bc);
								if (better)
								{
									bm = metric;
									bc = cursorDist;
									ba = t.playerAddr;
								}
							};
						// Soft priority prefers the marked player only when candidates are close.
						// Off ignores roles; Hard accepts priority targets exclusively.
						if (prioMode == 1 && isPriority)
							metric *= 0.75f;
						consider(bestMetric, bestCursorDist, bestAddr);
					}

					if (bestAddr != 0)
						s_lockedPlayer = bestAddr;
				}
			}

			outPlayer = s_lockedPlayer;
			if (s_lockedPlayer == 0)
				return false;

			for (auto& t : s_targets)
			{
				if (t.playerAddr != s_lockedPlayer)
					continue;
				math::vec3 pos{};
				if (!best_hitbox_for(t, view, w, h, refPoint, mouseMode, pos))
					return false;

				if (settings::aim_prediction)
				{
					tracking::Velocity tv{};
					if (tracking::sample(t.playerAddr, tv))
					{
						if (settings::aim_pred_mode == 1)
						{
							predict::fallen_update_weapon_auto();
							float bv = predict::fallen_get_bullet_velocity(predict::fallen_get_local_weapon());
							if (bv > 0.0f)
							{
								math::vec3 tvel{ tv.vx * tv.damp, tv.vy, tv.vz * tv.damp };
								const math::vec3 localVelocity = mouseMode ? math::vec3{} : g_ctx.local_velocity;
								predict::fallen_predict(pos, camPos, tvel, bv, localVelocity);
							}
						}
						else
						{
							float scanDt = 0.008f;
							float damp = tv.damp;
							float airDampY = tv.airborne ? 0.35f : 1.0f;
							const math::vec3 lv = mouseMode ? math::vec3{} : g_ctx.local_velocity;
							pos.x += (tv.vx - lv.x) * scanDt * damp;
							pos.y += (tv.vy - lv.y) * scanDt * damp * airDampY;
							pos.z += (tv.vz - lv.z) * scanDt * damp;
							pos.y += settings::aim_pred_height;
							float fvx = tv.vx * tv.damp;
							float fvz = tv.vz * tv.damp;
							float fl = sqrtf(fvx * fvx + fvz * fvz);
							if (fl > 0.01f && settings::aim_pred_forward != 0.0f)
							{
								pos.x += fvx / fl * settings::aim_pred_forward;
								pos.z += fvz / fl * settings::aim_pred_forward;
							}
						}
					}
				}
				outWorld = pos;
				return true;
			}
			return false;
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

		bool query_mouse_reference_point(int w, int h, math::vec2& out)
		{
			if (w <= 0 || h <= 0 || !roblox_foreground())
				return false;

			HWND hwnd = GetForegroundWindow();
			if (!hwnd)
				return false;

			RECT client{};
			if (!GetClientRect(hwnd, &client))
				return false;

			const float clientWidth = static_cast<float>(client.right - client.left);
			const float clientHeight = static_cast<float>(client.bottom - client.top);
			if (clientWidth <= 1.0f || clientHeight <= 1.0f)
				return false;

			POINT cursor{};
			POINT clientOrigin{ 0, 0 };
			if (!GetCursorPos(&cursor) || !ClientToScreen(hwnd, &clientOrigin))
				return false;

			const float clientX = static_cast<float>(cursor.x - clientOrigin.x);
			const float clientY = static_cast<float>(cursor.y - clientOrigin.y);
			if (!std::isfinite(clientX) || !std::isfinite(clientY) ||
				clientX < 0.0f || clientY < 0.0f ||
				clientX > clientWidth || clientY > clientHeight)
				return false;

			out.x = clientX * static_cast<float>(w) / clientWidth;
			out.y = clientY * static_cast<float>(h) / clientHeight;
			return std::isfinite(out.x) && std::isfinite(out.y);
		}

		void write_camera_at(const math::vec3& world, const math::vec3& camPos)
		{
			if (g_menuOpen || !roblox_foreground())
				return;
			math::vec3 d{ world.x - camPos.x, world.y - camPos.y, world.z - camPos.z };
			float len = d.length();
			if (len < 0.1f)
				return;
			math::vec3 fwd = d / len;
			float yaw = atan2f(fwd.x, -fwd.z);
			float pitch = asinf((std::max)(-1.0f, (std::min)(1.0f, fwd.y)));
			float cp = cosf(pitch);
			math::vec3 look{ sinf(yaw) * cp, sinf(pitch), -cosf(yaw) * cp };
			look = look.normalized();
			math::vec3 worldUp{ 0.0f, 1.0f, 0.0f };
			math::vec3 right{
				look.y * worldUp.z - look.z * worldUp.y,
				look.z * worldUp.x - look.x * worldUp.z,
				look.x * worldUp.y - look.y * worldUp.x
			};
			float rightLen = right.length();
			if (rightLen < 0.000001f)
				return;
			right = right / rightLen;
			math::vec3 up{
				right.y * look.z - right.z * look.y,
				right.z * look.x - right.x * look.z,
				right.x * look.y - right.y * look.x
			};
			float upLen = up.length();
			if (upLen < 0.000001f)
				return;
			up = up / upLen;
			math::vec3 back = look * -1.0f;
			float blob[12] = {
				right.x, up.x, back.x,
				right.y, up.y, back.y,
				right.z, up.z, back.z,
				camPos.x, camPos.y, camPos.z
			};
			g_proc->write_buf(g_ctx.camera.addr + Offsets::Camera::Rotation, blob, sizeof(blob));
		}

		bool read_camera_forward(math::vec3& outForward)
		{
			if (!g_proc || !g_ctx.camera)
				return false;

			const uintptr_t rotation = g_ctx.camera.addr + Offsets::Camera::Rotation;
			const math::vec3 back{
				g_proc->read<float>(rotation + sizeof(float) * 2),
				g_proc->read<float>(rotation + sizeof(float) * 5),
				g_proc->read<float>(rotation + sizeof(float) * 8)
			};

			outForward = math::vec3{ -back.x, -back.y, -back.z };
			const float length = outForward.length();
			if (!std::isfinite(length) || length < 0.0001f)
				return false;

			outForward = outForward / length;
			return std::isfinite(outForward.x) &&
				std::isfinite(outForward.y) &&
				std::isfinite(outForward.z);
		}

		bool smooth_camera_to_target(
			const math::vec3& target,
			const math::vec3& camPos,
			float blend)
		{
			math::vec3 currentForward{};
			if (!read_camera_forward(currentForward))
				return false;

			math::vec3 desired{
				target.x - camPos.x,
				target.y - camPos.y,
				target.z - camPos.z
			};
			const float distance = desired.length();
			if (!std::isfinite(distance) || distance < 0.1f)
				return false;

			desired = desired / distance;
			blend = (std::clamp)(blend, 0.0f, 1.0f);

			math::vec3 smoothedForward{
				currentForward.x + (desired.x - currentForward.x) * blend,
				currentForward.y + (desired.y - currentForward.y) * blend,
				currentForward.z + (desired.z - currentForward.z) * blend
			};

			const float smoothedLength = smoothedForward.length();
			if (!std::isfinite(smoothedLength) || smoothedLength < 0.0001f)
				return false;

			smoothedForward = smoothedForward / smoothedLength;
			const math::vec3 smoothedWorld{
				camPos.x + smoothedForward.x * distance,
				camPos.y + smoothedForward.y * distance,
				camPos.z + smoothedForward.z * distance
			};

			write_camera_at(smoothedWorld, camPos);
			return true;
		}

		// Shared frame-rate-independent blend. A newly acquired/switched target
		// gets a smaller first step so smoothing is visible from the very first frame.
		float smoothing_blend(std::chrono::steady_clock::time_point now, bool newLock)
		{
			float dt = 1.0f / 60.0f;
			if (s_lastFrameTime != std::chrono::steady_clock::time_point{})
			{
				dt = std::chrono::duration<float>(now - s_lastFrameTime).count();
				dt = (std::clamp)(dt, 0.0001f, 0.05f);
			}
			s_lastFrameTime = now;

			const float smooth = (std::clamp)(
				(settings::aim_smoothing_x + settings::aim_smoothing_y) * 0.5f / 10.0f,
				0.0f, 0.99f);
			const float tau = 0.001f + smooth * smooth * 0.4f;
			float blend = (std::clamp)(1.0f - expf(-dt / tau), 0.0f, 1.0f);

			if (newLock)
				blend = (std::min)(blend, 0.18f);
			return blend;
		}

		void reset_smoothing_lock(std::chrono::steady_clock::time_point now)
		{
			s_hasSmoothState = false;
			s_smoothPlayer = 0;
			s_mouseSmoothInitialized = false;
			s_lastFrameTime = now;
			s_remX = 0.0f;
			s_remY = 0.0f;
		}

		void send_mouse_move(float dx, float dy)
		{
			auto now = std::chrono::steady_clock::now();
			if (s_lastSend != std::chrono::steady_clock::time_point{} &&
				std::chrono::duration_cast<std::chrono::milliseconds>(now - s_lastSend).count() < 8)
			{
				s_remX += dx;
				s_remY += dy;
				if (fabsf(s_remX) > 32.0f) s_remX = 0.0f;
				if (fabsf(s_remY) > 32.0f) s_remY = 0.0f;
				return;
			}
			s_lastSend = now;
			dx += s_remX;
			dy += s_remY;
			int ix = static_cast<int>(std::round(dx));
			int iy = static_cast<int>(std::round(dy));
			s_remX = dx - static_cast<float>(ix);
			s_remY = dy - static_cast<float>(iy);
			if (fabsf(s_remX) > 8.0f) s_remX = 0.0f;
			if (fabsf(s_remY) > 8.0f) s_remY = 0.0f;
			if (ix == 0 && iy == 0)
				return;
			INPUT in{};
			in.type = INPUT_MOUSE;
			in.mi.dwFlags = MOUSEEVENTF_MOVE;
			in.mi.dx = ix;
			in.mi.dy = iy;
			SendInput(1, &in, sizeof(in));
		}
	}

	bool get_mouse_reference_point(int w, int h, math::vec2& out)
	{
		return query_mouse_reference_point(w, h, out);
	}

	void clear()
	{
		reset_runtime_state();
	}

	void run_camera(int w, int h)
	{
		if (!g_ctx.ready || !g_ctx.camera || !g_proc || !g_proc->connected() || w <= 0 || h <= 0)
		{
			clear();
			clear_debug_target();
			return;
		}

		auto now = std::chrono::steady_clock::now();
		if (now - s_lastScan < std::chrono::milliseconds(8))
			return;
		s_lastScan = now;

		if (pftarget::active())
		{
			pftarget::PfBest b{};
			if (!pftarget::select_best(w, h, b))
			{
				reset_smoothing_lock(now);
				clear_debug_target();
				return;
			}

			if (is_whitelisted_model(b.model))
			{
				reset_smoothing_lock(now);
				clear_debug_target();
				return;
			}
			set_debug_target(b.world, b.model);
			const math::vec3 camPos = g_proc->read<math::vec3>(
				g_ctx.camera.addr + Offsets::Camera::Position);

			if (settings::aim_smoothing_enabled)
			{
				const bool newLock = !s_hasSmoothState || s_smoothPlayer != b.model;
				const float blend = smoothing_blend(now, newLock);
				if (!smooth_camera_to_target(b.world, camPos, blend))
				{
					s_hasSmoothState = false;
					s_smoothPlayer = 0;
					return;
				}

				s_hasSmoothState = true;
				s_smoothPlayer = b.model;
			}
			else
			{
				s_hasSmoothState = false;
				s_smoothPlayer = 0;
				s_lastFrameTime = now;
				write_camera_at(b.world, camPos);
			}
			return;
		}

		resolve_targets();
		if (s_targets.empty())
		{
			clear();
			clear_debug_target();
			return;
		}

		const math::view_matrix& view = g_ctx.view;
		const math::vec3 camPos = g_proc->read<math::vec3>(
			g_ctx.camera.addr + Offsets::Camera::Position);
		if (camPos.x == 0.0f && camPos.y == 0.0f && camPos.z == 0.0f)
		{
			reset_smoothing_lock(now);
			return;
		}

		const math::vec2 refPoint{ static_cast<float>(w) * 0.5f, static_cast<float>(h) * 0.5f };
		math::vec3 best{};
		uintptr_t bestPlayer = 0;
		if (!acquire(w, h, view, camPos, refPoint, false, best, bestPlayer))
		{
			reset_smoothing_lock(now);
			clear_debug_target();
			return;
		}
		set_debug_target(best, bestPlayer);

		if (settings::aim_smoothing_enabled)
		{
			const bool newLock = !s_hasSmoothState || s_smoothPlayer != bestPlayer;
			const float blend = smoothing_blend(now, newLock);
			if (!smooth_camera_to_target(best, camPos, blend))
			{
				s_hasSmoothState = false;
				s_smoothPlayer = 0;
				return;
			}

			s_hasSmoothState = true;
			s_smoothPlayer = bestPlayer;
		}
		else
		{
			s_hasSmoothState = false;
			s_smoothPlayer = 0;
			s_lastFrameTime = now;
			write_camera_at(best, camPos);
		}
	}

	void run_mouse(int w, int h)
	{
		if (!g_ctx.ready || !g_ctx.camera || !g_proc || !g_proc->connected() || w <= 0 || h <= 0)
		{
			clear();
			clear_debug_target();
			return;
		}

		if (g_menuOpen)
		{
			clear();
			clear_debug_target();
			return;
		}

		auto now = std::chrono::steady_clock::now();
		if (now - s_lastScan < std::chrono::milliseconds(8))
			return;
		s_lastScan = now;

		math::vec2 refPoint{};
		if (!get_mouse_reference_point(w, h, refPoint))
		{
			reset_smoothing_lock(now);
			clear_debug_target();
			return;
		}

		if (pftarget::active())
		{
			pftarget::PfBest b{};
			if (!pftarget::select_best(w, h, b))
			{
				reset_smoothing_lock(now);
				clear_debug_target();
				return;
			}

			if (is_whitelisted_model(b.model))
			{
				reset_smoothing_lock(now);
				clear_debug_target();
				return;
			}
			set_debug_target(b.world, b.model);
			const float dx = b.screen.x - refPoint.x;
			const float dy = b.screen.y - refPoint.y;
			if (!std::isfinite(dx) || !std::isfinite(dy) ||
				fabsf(dx) > static_cast<float>(w) ||
				fabsf(dy) > static_cast<float>(h))
				return;

			if (settings::aim_smoothing_enabled)
			{
				const bool newLock = !s_mouseSmoothInitialized || s_smoothPlayer != b.model;
				const float blend = smoothing_blend(now, newLock);
				s_mouseSmoothInitialized = true;
				s_smoothPlayer = b.model;
				send_mouse_move(dx * blend, dy * blend);
			}
			else
			{
				s_mouseSmoothInitialized = false;
				s_smoothPlayer = 0;
				s_lastFrameTime = now;
				send_mouse_move(dx, dy);
			}
			return;
		}

		resolve_targets();
		if (s_targets.empty())
		{
			clear();
			clear_debug_target();
			return;
		}

		const math::view_matrix& view = g_ctx.view;
		const math::vec3 camPos = g_proc->read<math::vec3>(
			g_ctx.camera.addr + Offsets::Camera::Position);
		if (camPos.x == 0.0f && camPos.y == 0.0f && camPos.z == 0.0f)
		{
			reset_smoothing_lock(now);
			clear_debug_target();
			return;
		}

		math::vec3 best{};
		uintptr_t bestPlayer = 0;
		if (!acquire(w, h, view, camPos, refPoint, true, best, bestPlayer))
		{
			reset_smoothing_lock(now);
			clear_debug_target();
			return;
		}
		set_debug_target(best, bestPlayer);

		math::vec2 screenTarget{};
		if (!projection::to_screen(best, view, static_cast<float>(w),
			static_cast<float>(h), screenTarget))
		{
			reset_smoothing_lock(now);
			return;
		}

		const float dx = screenTarget.x - refPoint.x;
		const float dy = screenTarget.y - refPoint.y;
		if (!std::isfinite(dx) || !std::isfinite(dy))
		{
			reset_smoothing_lock(now);
			return;
		}

		if (settings::aim_smoothing_enabled)
		{
			const bool newLock = !s_mouseSmoothInitialized || s_smoothPlayer != bestPlayer;
			const float blend = smoothing_blend(now, newLock);
			s_mouseSmoothInitialized = true;
			s_smoothPlayer = bestPlayer;
			send_mouse_move(dx * blend, dy * blend);
		}
		else
		{
			s_mouseSmoothInitialized = false;
			s_smoothPlayer = 0;
			s_lastFrameTime = now;
			send_mouse_move(dx, dy);
		}
	}

}

