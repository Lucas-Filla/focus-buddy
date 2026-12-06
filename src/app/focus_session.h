#pragma once

class FocusSession {
public:
    void start(double minutes);
    void stop();

    bool update(double secondsElapsed);

    bool isActive() const { return active_; }
    double remainingSeconds() const { return remaining_; }

private:
    bool   active_ = false;
    double remaining_ = 0.0;
};