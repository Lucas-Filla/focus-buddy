#include "focus_session.h"

void FocusSession::start(double minutes) {
    active_ = minutes > 0.0;
    remaining_ = active_ ? minutes * 60.0 : 0.0;
}

void FocusSession::stop() {
    active_ = false;
    remaining_ = 0.0;
}

bool FocusSession::update(double secondsElapsed) {
    if (!active_) return false;

    remaining_ -= secondsElapsed;
    if (remaining_ > 0.0) return false;

    stop();
    return true;
}