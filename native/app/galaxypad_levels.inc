// Included by the iOS engine entry. The active file owns stars. The optional
// time and clear history comes from the player's shared progress.json.
#include "galaxypad_levels.hpp"
#include <petari/progress.hpp>
#include <cstring>

extern "C" __attribute__((visibility("default"))) NSArray<NSDictionary *> *galaxypad_engine_levels(void) {
    const auto active = PetariNative::App::Levels::bridge.read();
    int count = 0;
    const auto* galaxies = PetariNative::App::LaunchStage::galaxies(&count);
    NSMutableArray *levels = [NSMutableArray arrayWithCapacity:count];
    for (int i = 0; i < count; ++i) {
        const auto& galaxy = galaxies[i];
        NSMutableArray *missions = [NSMutableArray arrayWithCapacity:galaxy.missions];
        for (int n = 1; n <= galaxy.missions; ++n) {
            PetariNative::Progress::Mission record;
            PetariNative::Progress::find(galaxy.stage, n, &record);
            NSString *kind = std::strchr(galaxy.comets, '0' + n) ? @"Comet" :
                             std::strchr(galaxy.hidden, '0' + n) ? @"Hidden" : @"";
            bool owned = active.stars.size() == static_cast<size_t>(count) && (active.stars[i] & (1u << (n - 1)));
            [missions addObject:@{@"number": @(n), @"kind": kind, @"owned": @(owned),
                                  @"clears": @(record.clears), @"bestSeconds": @(record.bestTimeS)}];
        }
        [levels addObject:@{@"name": @(galaxy.name), @"dome": @(PetariNative::App::LaunchStage::domeName(galaxy.dome)),
                            @"missions": missions, @"canGo": @(active.canGo)}];
    }
    return levels;
}

extern "C" __attribute__((visibility("default"))) int galaxypad_engine_level_go(int galaxyIndex, int missionNumber) {
    return PetariNative::App::Levels::bridge.request(galaxyIndex, missionNumber);
}

// Zero queries availability. One queues the selected mission using the same
// galaxy move as Level Select. It does not write save data or reset progress.
extern "C" __attribute__((visibility("default"))) int galaxypad_engine_restart_mission(int execute) {
    if (execute != 0 && execute != 1) return 0;
    return PetariNative::App::Levels::bridge.restart(execute != 0);
}
