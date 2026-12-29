// Included by engine_entry.mm. The app stores both preferences alongside its other QoL settings.
#include <petari/mods.hpp>
#include <petari/odyssey_move.hpp>
#include <petari/pointer_walk.hpp>

extern "C" __attribute__((visibility("default"))) void galaxypad_engine_movement(int odyssey, int jumpDive) {
    PetariNative::Odyssey::Live::jumpDive.store(odyssey && jumpDive);
    PetariNative::Mods::setEnabled(PetariNative::Mods::Mod::OdysseyMovement, odyssey != 0);
}

extern "C" __attribute__((visibility("default"))) void galaxypad_engine_point_move(int held) {
    PetariNative::PointerWalk::setHeld(held != 0);
}
