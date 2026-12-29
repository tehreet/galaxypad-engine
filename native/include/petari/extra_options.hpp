#pragma once
#include <atomic>

namespace PetariNative::Extra {
inline std::atomic<bool> fast{false}, logos{false}, lives{false}, bits{false};
inline bool fastStars() { return fast.load(std::memory_order_relaxed); }
inline bool skipLogos() { return logos.load(std::memory_order_relaxed); }
inline bool infiniteLives() { return lives.load(std::memory_order_relaxed); }
inline bool unlimitedBits() { return bits.load(std::memory_order_relaxed); }
}
