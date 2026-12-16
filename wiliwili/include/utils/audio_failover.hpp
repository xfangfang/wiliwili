#pragma once

#include <optional>

namespace wiliwili {

// Detects an external audio track that stopped producing samples while the video keeps playing.
class AudioStallDetector {
public:
    bool update(double playbackTime, std::optional<double> audioPts, bool paused, bool seeking, bool pausedForCache,
                double duration) {
        if (paused || seeking || pausedForCache || (duration > 0 && playbackTime >= duration - 5)) return false;

        bool stalled = !audioPts || playbackTime - *audioPts > 1.5;
        if (!stalled) {
            reset();
            return false;
        }
        if (triggered) return false;
        if (!firstStallTime) {
            firstStallTime = playbackTime;
            return false;
        }
        if (playbackTime - *firstStallTime >= 1.0) {
            triggered = true;
            return true;
        }
        return false;
    }

    void reset() {
        firstStallTime.reset();
        triggered = false;
    }

private:
    std::optional<double> firstStallTime;
    bool triggered = false;
};

}  // namespace wiliwili
