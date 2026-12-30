#include <RE/Skyrim.h>
#include <SKSE/SKSE.h>

SKSEPluginInfo(
    .Version = REL::Version{ 1, 0, 0, 0 },
    .Name = "FallFix"
)

namespace
{
    struct PlayerUpdate
    {
        static void thunk(RE::PlayerCharacter* a_player, float a_delta)
        {
            func(a_player, a_delta);

            static float lastZ = 0.0f;
            static int groundFrames = 0;

            auto* controller = a_player->GetCharController();
            if (!controller) {
                return;
            }

            const float z = a_player->GetPositionZ();
            const bool onGround = controller->context.currentState == RE::hkpCharacterStateType::kOnGround;
            groundFrames = onGround ? groundFrames + 1 : 0;

            // Пока игрок поднимается или уже стоит на земле,
            // падение отсчитывается от текущей высоты.
            if (z > lastZ + 0.5f || groundFrames > 10) {
                controller->fallStartHeight = z;
                controller->fallTime = 0.0f;
            }
            lastZ = z;
        }

        static inline REL::Relocation<decltype(thunk)> func;
    };
}

SKSEPluginLoad(const SKSE::LoadInterface* a_skse)
{
    SKSE::Init(a_skse);
    REL::Relocation<std::uintptr_t> vtbl{ RE::VTABLE_PlayerCharacter[0] };
    PlayerUpdate::func = vtbl.write_vfunc(0xAD, PlayerUpdate::thunk);
    return true;
}
