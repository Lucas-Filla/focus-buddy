#pragma once

class FocusSession {
public:
    void start(double minutes);
    void stop();

    void setPaused(bool paused);
    bool update(double secondsElapsed);

    bool isActive() const { return active_; }
    bool isPaused() const { return paused_; }
    double remainingSeconds() const { return remaining_; }

private:
    bool   active_ = false;
    bool   paused_ = false;
    double remaining_ = 0.0;
};