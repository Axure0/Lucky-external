#pragma once
#include <cstdint>
namespace Offsets {
    namespace Lighting {
        inline constexpr uintptr_t ShadowSoftness = 0x0;
    }
    namespace ClientBuild {
        inline constexpr uintptr_t ImageSize = 0x0;
    }
    namespace Reflection {
        inline constexpr uintptr_t NameRegistry = 0x0;
    }
    namespace ScriptContext {
        inline constexpr uintptr_t VmWrapper = 0x0;
        inline constexpr uintptr_t VmWrapper2 = 0x0;
        inline constexpr uintptr_t VmWrapperBig = 0x0;
        inline constexpr uintptr_t LuaState = 0x0;
        inline constexpr uintptr_t LuaStateAlt = 0x0;
    }
    namespace LuaState {
        inline constexpr uintptr_t Base = 0x0;
        inline constexpr uintptr_t Top = 0x0;
        inline constexpr uintptr_t Global = 0x0;
    }
    namespace LuauGlobal {
        inline constexpr uintptr_t totalbytes = 0x0;
        inline constexpr uintptr_t grayagain = 0x0;
        inline constexpr uintptr_t GCthreshold = 0x0;
        inline constexpr uintptr_t gcpause = 0x0;
        inline constexpr uintptr_t gray = 0x0;
        inline constexpr uintptr_t gcopages = 0x0;
        inline constexpr uintptr_t gcopages_large = 0x0;
        inline constexpr uintptr_t page_next_free = 0x0;
        inline constexpr uintptr_t page_next_all = 0x0;
        inline constexpr uintptr_t dummynode = 0x0;
        inline constexpr uintptr_t gcstepmul = 0x0;
        inline constexpr uintptr_t gcstate = 0x0;
        inline constexpr uintptr_t gcgoal = 0x0;
        inline constexpr uintptr_t weak = 0x0;
    }
}
namespace Offsets { namespace Humanoid { inline constexpr uintptr_t WalkSpeed = Walkspeed; inline constexpr uintptr_t WalkSpeedCheck = WalkspeedCheck; } namespace Primitive { inline constexpr uintptr_t PrimitiveFlags = Flags; } }
