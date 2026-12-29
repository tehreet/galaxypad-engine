#pragma once

// Controller adaptation of MacioGalaxy 60662da6 PointMove.cpp and point_move.cpp (CC0).
#include <atomic>
#include <cmath>

namespace PetariNative::PointerWalk {
struct Stick { float x, y; };
inline std::atomic<bool> held{false};
inline std::atomic<Stick> direction{Stick{}};

inline Stick toward(float dx, float dy, float height) {
    const float distance = std::sqrt(dx * dx + dy * dy);
    if (!(height > 0.0f && distance > 0.03f * height) || !std::isfinite(distance)) return {};
    return {dx / distance, -dy / distance}; // Screen Y points down, stick Y points up.
}

inline void setHeld(bool down) {
    if (held.exchange(down) != down) direction.store(Stick{});
}

inline void apply(float* x, float* y) {
    if (*x != 0.0f || *y != 0.0f || !held.load()) return;
    const Stick stick = direction.load();
    *x = stick.x;
    *y = stick.y;
}
}  // namespace PetariNative::PointerWalk
