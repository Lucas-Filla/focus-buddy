#include "pet.h"

namespace {

    constexpr int kFrameSize = 32;
    constexpr int kScale = 6;

    Texture2D loadSheet(const std::string& petFolder, const char* animationName) {
        Texture2D sheet = LoadTexture(TextFormat("%sassets/pets/%s/%s.png",
            GetApplicationDirectory(), petFolder.c_str(), animationName));
        if (sheet.id != 0) SetTextureFilter(sheet, TEXTURE_FILTER_POINT);
        return sheet;
    }

}  // namespace

bool Pet::load(const std::string& petFolder) {
    idle_ = Animation{ loadSheet(petFolder, "idle"), 4,{ 0.5f, 0.5f, 0.3f, 0.5f } };
    agitated_ = Animation{ loadSheet(petFolder, "agitated"), 4,{ 0.3f, 0.3f, 0.3f, 0.3f } };

    if (idle_.sheet.id == 0 || agitated_.sheet.id == 0) {
        unload();
        return false;
    }
    play(idle_);
    return true;
}

void Pet::unload() {
    UnloadTexture(idle_.sheet);
    UnloadTexture(agitated_.sheet);
    idle_.sheet = {};
    agitated_.sheet = {};
}

void Pet::setAgitated(bool agitated) {
    Animation& wanted = agitated ? agitated_ : idle_;
    if (&wanted != current_) {
        play(wanted);
    }
}

void Pet::play(Animation& animation) {
    current_ = &animation;
    frame_ = 0;
    frameTimer_ = 0.0f;
}

bool Pet::shouldSkip(RareFrame& rare) {
    if (rare.elapsed < rare.waitTime) return true;
    rare.elapsed = 0.0f;
    rare.waitTime = static_cast<float>(GetRandomValue(rare.minWait, rare.maxWait));
    return false;
}

void Pet::update(float dt) {
    frameTimer_ += dt;
    tailFlick_.elapsed += dt;
    blink_.elapsed += dt;

    if (frameTimer_ < current_->frameSeconds[frame_]) return;

    frameTimer_ -= current_->frameSeconds[frame_];
    frame_ = (frame_ + 1) % current_->frameCount;

    if (current_ == &idle_) {
        if (frame_ == tailFlick_.index && shouldSkip(tailFlick_)) frame_ = (frame_ + 1) % current_->frameCount;
        if (frame_ == blink_.index && shouldSkip(blink_))         frame_ = (frame_ + 1) % current_->frameCount;
    }
}

void Pet::draw(int canvasWidth, int canvasHeight) const {
    const Rectangle source{ static_cast<float>(frame_ * kFrameSize), 0.0f,
                            static_cast<float>(kFrameSize), static_cast<float>(kFrameSize) };
    const float drawSize = static_cast<float>(kFrameSize * kScale);
    const Rectangle dest{ (canvasWidth - drawSize) / 2.0f, canvasHeight - drawSize, drawSize, drawSize };
    DrawTexturePro(current_->sheet, source, dest, Vector2{ 0.0f, 0.0f }, 0.0f, WHITE);
}