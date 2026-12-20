#pragma once
namespace thenwefuckin::misc
{
    void run();
}

namespace thenwefuckin::misc::antiafk
{
    void run();
}

#include "../../../menu/imgui/imgui.h"
namespace thenwefuckin::explorer
{
void render(ImDrawList* dl, ImVec2 pos, ImVec2 mx);
void on_close();
}


namespace thenwefuckin::misc::fly
{
    void run();
}

namespace thenwefuckin::misc::fov
{
    void tick_fast(bool want);
    bool worker_want_active();
    bool is_active();
}

#include <atomic>
namespace thenwefuckin::misc::freecam
{
    void run();
    void thread_main(std::atomic<bool>& stop);
}

namespace thenwefuckin::misc::gravity
{
    void run();
}

namespace thenwefuckin::misc::hipheight
{
    void run();
}

#include <string>
#include <vector>
namespace thenwefuckin::misc::hitsound
{
    void run();
    void play();
    void open_folder();
    std::vector<std::string> get_sound_list();
    void refresh_sounds();
}

namespace thenwefuckin::misc::infjump
{
    void run();
}

namespace thenwefuckin::misc::jumppower
{
    void run();
}

namespace thenwefuckin::misc::noclip
{
    void run();
}

namespace thenwefuckin::misc::nofall
{
    void run();
}

#include <cstdint>
namespace thenwefuckin::misc::spectate
{

    void toggle(uintptr_t playerAddr);
    void stop();
    bool active();
    bool is_spectating(uintptr_t playerAddr);
    uintptr_t target();

    bool teleport_to(uintptr_t playerAddr);
    void run();
}

namespace thenwefuckin::misc::walkspeed
{
    void run();
}

namespace thenwefuckin::misc::zoom
{
    void tick_fast(bool want);
    bool worker_want_active();
    bool is_active();
}

