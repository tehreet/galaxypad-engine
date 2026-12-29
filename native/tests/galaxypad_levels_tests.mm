// Standalone macOS test against the real mission catalog and progress record.
// clang++ -std=c++17 -fobjc-arc -Inative/include -Inative/home_menu/include -framework Foundation native/tests/galaxypad_levels_tests.mm native/home_menu/launch_stage.cpp native/progress/progress.cpp -o /tmp/galaxypad-levels && /tmp/galaxypad-levels
#import <Foundation/Foundation.h>
#include <cassert>
#include <petari/host_allocation.hpp>
#include "../app/galaxypad_levels.inc"

namespace PetariNative {
HostAllocationScope::HostAllocationScope() = default;
HostAllocationScope::~HostAllocationScope() = default;
}

int main() {
    using namespace PetariNative;
    @autoreleasepool {
        auto& bridge = App::Levels::bridge;
        auto* catalog = galaxypad_engine_levels();
        assert(catalog.count > 2 && ![catalog[2][@"canGo"] boolValue]);
        assert(!galaxypad_engine_level_go(2, 1));
        assert(!galaxypad_engine_restart_mission(1));
        Progress::FrameState frame;
        frame.inGame = true;
        frame.stage = "EggStarGalaxy";
        frame.scenario = 1;
        for (int i = 0; i < 60; ++i) Progress::frame(frame);
        Progress::starGet(1, false);

        std::vector<unsigned char> stars(catalog.count);
        stars[2] = 1;
        bridge.publish(true, true, stars);
        catalog = galaxypad_engine_levels();
        assert([catalog[2][@"name"] isEqual:@"Good Egg Galaxy"] && [catalog[2][@"canGo"] boolValue]);
        NSArray<NSDictionary *> *missions = catalog[2][@"missions"];
        assert([missions[0][@"owned"] boolValue] && ![missions[1][@"owned"] boolValue]);
        assert([missions[0][@"clears"] intValue] == 1 && [missions[0][@"bestSeconds"] doubleValue] > 0);
        assert([missions[3][@"kind"] isEqual:@"Comet"] && [missions[5][@"kind"] isEqual:@"Hidden"]);
        assert(!galaxypad_engine_level_go(-1, 1) && !galaxypad_engine_level_go((int)catalog.count, 1));
        assert(!galaxypad_engine_level_go(2, 0) && !galaxypad_engine_level_go(2, 7));
        assert(galaxypad_engine_level_go(2, 4) && !galaxypad_engine_level_go(2, 5));
        // A scene or file switch must neither carry a warp nor copy earned stars.
        stars[2] = 0;
        bridge.publish(true, true, stars);
        assert(!PlayerLaunch::warpPending.load());
        missions = galaxypad_engine_levels()[2][@"missions"];
        assert(![missions[0][@"owned"] boolValue] && [missions[0][@"clears"] intValue] == 1);
        assert(galaxypad_engine_level_go(2, 6));
        bridge.publish(true, false, stars);
        assert(PlayerLaunch::warpPending.load() && !std::strcmp(PlayerLaunch::warpStage, "EggStarGalaxy"));
        assert(PlayerLaunch::warpScenario == 6 && !galaxypad_engine_level_go(2, 1));
        PlayerLaunch::warpPending.store(false);
        bridge.publish(true, true, stars);  // hub
        assert(!galaxypad_engine_restart_mission(0) && !galaxypad_engine_restart_mission(1));
        bridge.publish(true, true, stars, 2, 7);  // invalid mission
        assert(!galaxypad_engine_restart_mission(1));
        bridge.publish(false, true, stars, 2, 4);  // dialogue, saving or loading
        assert(!galaxypad_engine_restart_mission(1));
        bridge.publish(true, false, stars, 2, 4);
        assert(!galaxypad_engine_restart_mission(2));
        assert(galaxypad_engine_restart_mission(0) && galaxypad_engine_restart_mission(1));
        assert(!galaxypad_engine_restart_mission(1) && !galaxypad_engine_level_go(2, 1));
        bridge.publish(false, false, stars, 2, 4);  // unsafe before dispatch
        assert(!PlayerLaunch::warpPending.load());
        bridge.publish(true, false, stars, 2, 4);
        assert(galaxypad_engine_restart_mission(1));
        bridge.publish(true, false, stars, 2, 6);  // mission changed
        assert(!PlayerLaunch::warpPending.load());
        assert(galaxypad_engine_restart_mission(1));
        bridge.publish(true, false, stars, 2, 6);
        assert(PlayerLaunch::warpPending.load() && !std::strcmp(PlayerLaunch::warpStage, "EggStarGalaxy"));
        assert(PlayerLaunch::warpScenario == 6 && bridge.read().stars == stars);
        assert(Progress::clearedCount() == 1);
    }
}
