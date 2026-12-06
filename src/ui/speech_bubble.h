#pragma once

#include <string>
#include <vector>

class SpeechBubble {
public:
    SpeechBubble(std::vector<std::string> scoldLines, std::vector<std::string> praiseLines);

    void scold();
    void praise();
    void say(const std::string& text, float seconds);
    void show(const std::string& text);
    void hide();

    void update(float dt);
    void draw(int canvasWidth) const;

private:
    enum class Mode { Hidden, Scolding, Praising, Message };

    std::vector<std::string> scoldLines_;
    std::vector<std::string> praiseLines_;

    std::string message_;
    bool        pinned_ = false;

    Mode  mode_ = Mode::Hidden;
    int   line_ = 0;
    float timer_ = 0.0f;
};