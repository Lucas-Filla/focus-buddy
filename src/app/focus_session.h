#pragma once

class FocusSession {
public:
    enum class Kind { Countdown, Stopwatch };

    void start(double minutes);
    void startStopwatch();
    void stop();

    void setPaused(bool paused);
    bool update(double secondsElapsed);

    bool isActive() const { return active_; }
    bool isPaused() const { return paused_; }
    Kind kind() const { return kind_; }

    double remainingSeconds() const { return remaining_; }
    double elapsedSeconds() const { return elapsed_; }

private:
    bool   active_ = false;
    bool   paused_ = false;
    Kind   kind_ = Kind::Countdown;
    double remaining_ = 0.0;
    double elapsed_ = 0.0;
};