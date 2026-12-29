#pragma once

namespace PetariNative::Gameplay {
    // A zero count is a game over. Old saves without a count default to four.
    constexpr unsigned loadedLives(bool enabled, unsigned saved) {
        return enabled && saved > 0 && saved <= 99 ? saved : 4;
    }

    struct SkipHold {
        unsigned frames = 0;
        static constexpr unsigned threshold = 90;
        bool active() const { return frames == threshold; }
        void update(bool eligible, bool held) {
            if (!eligible || !held) frames = 0;
            else if (!active()) ++frames;
        }
    };

    void configure(bool skip, bool lives);
    bool persistentLives();
    bool skipEnabled();
    bool skipping();
    void updateSkip(bool eligible, bool held);
}
