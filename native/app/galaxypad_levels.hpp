#pragma once

#include "../home_menu/include/petari/launch_stage.hpp"
#include <petari/player_launch.hpp>

#include <cstdio>
#include <mutex>
#include <vector>

namespace PetariNative::App::Levels {
// Only the game thread reads the current save and writes PlayerLaunch.
// UIKit sees a snapshot and can queue one mission from the immutable catalog.
struct Snapshot {
    std::vector<unsigned char> stars;
    bool canGo = false;
};

class Bridge {
    std::mutex mutex;
    Snapshot current;
    const char* pending = nullptr;
    int scenario = 0;

public:
    Snapshot read() {
        std::lock_guard<std::mutex> lock(mutex);
        return current;
    }

    bool request(int index, int mission) {
        int count = 0;
        const auto* catalog = LaunchStage::galaxies(&count);
        if (index < 0 || index >= count || mission < 1 || mission > catalog[index].missions) return false;
        std::lock_guard<std::mutex> lock(mutex);
        if (!current.canGo || pending) return false;
        current.canGo = false;
        pending = catalog[index].stage;
        scenario = mission;
        return true;
    }

    // A changing scene or save cancels a stale request. GameScene::update
    // rechecks the pause gate before entering the normal galaxy move sequence.
    void publish(bool ready, bool changed, const std::vector<unsigned char>& stars) {
        std::lock_guard<std::mutex> lock(mutex);
        if (changed) current.stars = stars;
        current.canGo = ready && !PlayerLaunch::warpPending.load();
        if (!pending) return;
        if (current.canGo && !changed) {
            std::snprintf(PlayerLaunch::warpStage, sizeof(PlayerLaunch::warpStage), "%s", pending);
            PlayerLaunch::warpScenario = scenario;
            PlayerLaunch::warpPending.store(true);
            current.canGo = false;
        }
        pending = nullptr;
    }
};
inline Bridge bridge;
} // namespace PetariNative::App::Levels
