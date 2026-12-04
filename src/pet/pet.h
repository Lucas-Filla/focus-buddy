#pragma once

#include "raylib.h"

#include <string>
#include <vector>

class Pet {
public:
    Pet() = default;
    Pet(const Pet&) = delete;
    Pet& operator=(const Pet&) = delete;

    bool load(const std::string& petFolder);
    void unload();

    void setAgitated(bool agitated);
    bool isAgitated() const { return current_ == &agitated_; }

    void update(float dt);
    void draw(int canvasWidth, int canvasHeight) const;

private:
    struct Animation {
        Texture2D sheet{};
        int frameCount = 0;
        std::vector<float> frameSeconds;
    };

    struct RareFrame {
        int   index;
        int   minWait;
        int   maxWait;
        float elapsed;
        float waitTime;
    };

    static bool shouldSkip(RareFrame& rare);
    void play(Animation& animation);

    Animation  idle_;
    Animation  agitated_;
    Animation* current_ = &idle_;
    int        frame_ = 0;
    float      frameTimer_ = 0.0f;

    RareFrame tailFlick_{ 1, 3, 5, 0.0f, 2.0f };
    RareFrame blink_{ 2, 3, 6, 0.0f, 4.0f };
};