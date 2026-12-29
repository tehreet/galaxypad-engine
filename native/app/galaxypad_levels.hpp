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
    int activeGalaxy = -1;
    int activeMission = 0;

    // Caller holds the bridge lock. Queries must leave the queue untouched.
    bool queue(int index, int mission, bool execute) {
        if (!current.canGo || pending) return false;
        int count = 0;
        const auto* catalog = LaunchStage::galaxies(&count);
        if (index < 0 || index >= count || mission < 1 || mission > catalog[index].missions) return false;
        if (execute) {
            current.canGo = false;
            pending = catalog[index].stage;
            scenario = mission;
        }
        return true;
    }

public:
    Snapshot read() {
        std::lock_guard<std::mutex> lock(mutex);
        return current;
    }

    bool request(int index, int mission) {
        std::lock_guard<std::mutex> lock(mutex);
        return queue(index, mission, true);
    }

    bool restart(bool execute) {
        std::lock_guard<std::mutex> lock(mutex);
        return queue(activeGalaxy, activeMission, execute);
    }

    // A changing scene or save cancels a stale request. GameScene::update
    // rechecks the pause gate before entering the normal galaxy move sequence.
    void publish(bool ready, bool changed, const std::vector<unsigned char>& stars,
                 int galaxy = -1, int selectedMission = 0) {
        std::lock_guard<std::mutex> lock(mutex);
        const bool sameMission = galaxy == activeGalaxy && selectedMission == activeMission;
        activeGalaxy = galaxy;
        activeMission = selectedMission;
        if (changed) current.stars = stars;
        current.canGo = ready && !PlayerLaunch::warpPending.load();
        if (!pending) return;
        if (current.canGo && !changed && sameMission) {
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
