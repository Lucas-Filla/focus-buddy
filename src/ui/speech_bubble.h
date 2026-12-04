#pragma once

#include <string>
#include <vector>

class SpeechBubble {
public:
    SpeechBubble(std::vector<std::string> scoldLines, std::vector<std::string> praiseLines);

    void scold();
    void praise();
    void hide();

    void update(float dt);
    void draw(int canvasWidth) const;

private:
    enum class Mode { Hidden, Scolding, Praising };

    std::vector<std::string> scoldLines_;
    std::vector<std::string> praiseLines_;

    Mode  mode_ = Mode::Hidden;
    int   line_ = 0;
    float timer_ = 0.0f;
};