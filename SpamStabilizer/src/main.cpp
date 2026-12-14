#include <Geode/Geode.hpp>
#include <Geode/modify/GJBaseGameLayer.hpp>
#include <deque>
#include <chrono>
#include <algorithm>
#include <cmath>

using namespace geode::prelude;

namespace spamstabilizer {
    using Clock = std::chrono::steady_clock;
    struct Sample { double ms; };
    inline std::deque<Sample> intervals;
    inline Clock::time_point lastPress{};
    inline bool hasLast = false;
    inline double learnedMs = 100.0;
    inline double deviationMs = 0.0;
    inline unsigned long long clicks = 0;

    inline bool enabled() { return Mod::get()->getSettingValue<bool>("enabled"); }

    inline void recordPress() {
        auto now = Clock::now();
        if (hasLast) {
            double ms = std::chrono::duration<double, std::milli>(now - lastPress).count();
            if (ms >= 20.0 && ms <= 1000.0) {
                intervals.push_back({ms});
                if (intervals.size() > 32) intervals.pop_front();
                // Robust running target: exponential smoothing of plausible spam intervals.
                learnedMs = learnedMs * 0.80 + ms * 0.20;
                double mean = 0.0;
                for (auto const& s : intervals) mean += s.ms;
                mean /= static_cast<double>(intervals.size());
                double variance = 0.0;
                for (auto const& s : intervals) variance += (s.ms - mean) * (s.ms - mean);
                deviationMs = std::sqrt(variance / static_cast<double>(intervals.size()));
                ++clicks;
            }
        }
        lastPress = now;
        hasLast = true;
    }
}

// v0.1 is deliberately a safe measurement prototype: it records actual clicks and
// exposes the timing controller's learned values in the Geode log. It does not yet
// synthesize, delay, or replace game inputs. That requires in-game validation of the
// target GD 2.2091 input hook and release semantics before enabling takeover.
class $modify(SpamStabilizerLayer, GJBaseGameLayer) {
    void handleButton(bool down, int button, bool isPlayer1) {
        if (spamstabilizer::enabled() && down && button == 1) {
            spamstabilizer::recordPress();
        }
        GJBaseGameLayer::handleButton(down, button, isPlayer1);
    }
};

$on_mod(Loaded) {
    log::info("Spam Stabilizer loaded (GD 2.2091 prototype). Input takeover is not active in this build.");
}
