#pragma once
#include "../../utility/cache/math.h"
#include "../../utility/cache/cache.h"
#include <cstdint>
#include <vector>

namespace thenwefuckin::aim
{
	void run(int w, int h);
	node resolve_part(const node& character, int partIdx);
	bool get_mouse_reference_point(int w, int h, math::vec2& out);
	void set_debug_target(const math::vec3& world, uintptr_t playerAddr);
	void clear_debug_target();
	bool debug_target(math::vec3& out);
	bool debug_target_player(uintptr_t& out);
	bool debug_recent_player(uintptr_t addr);
	bool debug_in_use();

	uintptr_t local_team_addr();
	bool should_skip_teammate(uintptr_t localTeam, uintptr_t targetTeam);
	bool is_teammate(uintptr_t playerAddr, uintptr_t characterAddr, uintptr_t teamAddr);
	// Reads a player's UserId (0 for bots/invalid). playerAddr must be a Player instance address.
	long long player_uid(uintptr_t playerAddr);
	void on_game_joined();

	struct BotAimTarget
	{
		uintptr_t inst = 0;
		uintptr_t humanoid = 0;
		uintptr_t headPrim = 0;
		uintptr_t rootPrim = 0;
		float hp = 100.0f;
	};
	void collect_bot_targets(std::vector<BotAimTarget>& out);
}

namespace thenwefuckin::aim::autoshoot
{
    void run(int w, int h);
    bool is_target_in_crosshair(int w, int h);
    void on_game_joined();
}

#include "../../utility/cache/math.h"
namespace thenwefuckin::aim::distance
{
    bool check(float dist);
    bool check(const math::vec3& targetPos, const math::vec3& camPos);
}

namespace thenwefuckin::aim::health
{
    bool check(float hp);
}

#include "../../utility/cache/math.h"
#include <cstdint>
namespace thenwefuckin::aim::pftarget
{
    struct PfBest
    {
        math::vec3 world{};
        math::vec2 screen{};
        float dist2d = 0.0f;
        uintptr_t model = 0;
    };
    bool active();
    bool select_best(int w, int h, PfBest& out);
}

#include <string>
#include <vector>
#include <unordered_map>
#include <cstdint>
#include "../../utility/cache/math.h"
namespace thenwefuckin::aim::predict
{
    struct FallenWeaponBallistics
    {
        float bv;
        float grav;
        float spd_sprint;
        float spd_walk;
        float spd_ads;
    };
    extern const std::unordered_map<std::string, FallenWeaponBallistics> FALLEN_WEAPONS;
    extern const std::vector<std::string> FALLEN_WEAPON_LIST;
    extern const char* const FALLEN_WEAPON_ITEMS[];
    constexpr int FALLEN_WEAPON_COUNT = 30;
    constexpr float FALLEN_GRAVITY = 196.2f;
    extern std::string detected_weapon_name;
    float fallen_get_base_bv(const std::string& weapon);
    float fallen_get_base_grav(const std::string& weapon);
    const FallenWeaponBallistics* fallen_get_weapon_data(const std::string& weapon);
    float fallen_get_bullet_velocity(const std::string& weapon);
    std::string fallen_detect_weapon(uintptr_t character);
    std::string fallen_get_local_weapon();
    void fallen_update_weapon_auto();
    void fallen_predict(math::vec3& target_pos, const math::vec3& cam_pos,
        const math::vec3& target_vel, float bullet_vel,
        const math::vec3& local_vel = {}, float grav_mult = -1.0f);
}

namespace thenwefuckin::aim::smooth
{
    void calculate(float curYaw, float curPitch, float wantYaw, float wantPitch, float& outYaw, float& outPitch);
}

#include <cstdint>
#include <deque>
#include <chrono>
#include <unordered_map>
namespace thenwefuckin::aim::tracking
{
    struct Sample
    {
        float x = 0.0f;
        float y = 0.0f;
        float z = 0.0f;
        std::chrono::steady_clock::time_point t{};
    };
    struct Velocity
    {
        float vx = 0.0f;
        float vy = 0.0f;
        float vz = 0.0f;
        float damp = 1.0f;
        bool airborne = false;
    };
    void push(uintptr_t key, float x, float y, float z);
    bool sample(uintptr_t key, Velocity& out);
    void clear(uintptr_t key);
    void clear_all();
}

namespace thenwefuckin::aim::viewport
{
    void run(int w, int h);
    void clear();
    void shutdown();
    bool is_active();
    void on_game_joined();
}

namespace thenwefuckin::aim::wraith
{
    void run(int w, int h);
    void idle();
    void shutdown();
    void on_game_joined();
    bool is_active();
}

