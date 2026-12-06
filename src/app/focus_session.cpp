#include "focus_session.h"

void FocusSession::start(double minutes) {
    active_ = minutes > 0.0;
    paused_ = false;
    remaining_ = active_ ? minutes * 60.0 : 0.0;
}

void FocusSession::stop() {
    active_ = false;
    paused_ = false;
    remaining_ = 0.0;
}

void FocusSession::setPaused(bool paused) {
    paused_ = active_ && paused;
}

bool FocusSession::update(double secondsElapsed) {
    if (!active_ || paused_) return false;

    remaining_ -= secondsElapsed;
    if (remaining_ > 0.0) return false;

    stop();
    return true;
}