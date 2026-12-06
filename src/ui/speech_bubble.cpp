#include "speech_bubble.h"

#include "raylib.h"

#include <utility>

namespace {

    constexpr float kScoldRotateSeconds = 5.0f;
    constexpr float kPraiseSeconds = 3.0f;
    constexpr float kOffsetX = -12.0f;
    constexpr int   kFontSize = 20;
    constexpr int   kPadding = 8;

    const Color kInk = { 42, 20, 3, 255 };

    int randomIndex(const std::vector<std::string>& lines) {
        return GetRandomValue(0, static_cast<int>(lines.size()) - 1);
    }

}  // namespace

SpeechBubble::SpeechBubble(std::vector<std::string> scoldLines, std::vector<std::string> praiseLines)
    : scoldLines_(std::move(scoldLines)), praiseLines_(std::move(praiseLines)) {
}

void SpeechBubble::scold() {
    if (scoldLines_.empty()) return;
    mode_ = Mode::Scolding;
    line_ = randomIndex(scoldLines_);
    timer_ = 0.0f;
}

void SpeechBubble::praise() {
    if (praiseLines_.empty()) {
        hide();
        return;
    }
    mode_ = Mode::Praising;
    line_ = randomIndex(praiseLines_);
    timer_ = kPraiseSeconds;
}

void SpeechBubble::say(const std::string& text, float seconds) {
    mode_ = Mode::Message;
    message_ = text;
    timer_ = seconds;
    pinned_ = false;
}

void SpeechBubble::show(const std::string& text) {
    mode_ = Mode::Message;
    message_ = text;
    pinned_ = true;
}

void SpeechBubble::hide() {
    mode_ = Mode::Hidden;
}

void SpeechBubble::update(float dt) {
    if (mode_ == Mode::Scolding) {
        timer_ += dt;
        if (timer_ >= kScoldRotateSeconds) {
            timer_ -= kScoldRotateSeconds;
            line_ = (line_ + 1) % static_cast<int>(scoldLines_.size());
        }
    }
    else if (mode_ != Mode::Hidden && !pinned_) {
        timer_ -= dt;
        if (timer_ <= 0.0f) hide();
    }
}

void SpeechBubble::draw(int canvasWidth) const {
    if (mode_ == Mode::Hidden) return;
    const std::string& text = (mode_ == Mode::Scolding) ? scoldLines_[line_]
        : (mode_ == Mode::Praising) ? praiseLines_[line_]
        : message_;

    const float width = static_cast<float>(MeasureText(text.c_str(), kFontSize) + kPadding * 2);
    const float height = static_cast<float>(kFontSize + kPadding * 2);
    const Rectangle box{ (canvasWidth - width) / 2.0f + kOffsetX, 8.0f, width, height };

    const float tailX = canvasWidth / 2.0f + kOffsetX;
    const float boxBottom = box.y + box.height;

    DrawRectangleRounded(box, 0.4f, 8, WHITE);
    DrawRectangleRoundedLinesEx(box, 0.4f, 8, 2.0f, kInk);
    DrawTriangle({ tailX - 8.0f, boxBottom - 1.0f }, { tailX, boxBottom + 12.0f }, { tailX + 8.0f, boxBottom - 1.0f }, kInk);
    DrawTriangle({ tailX - 5.0f, boxBottom - 2.0f }, { tailX, boxBottom + 8.0f }, { tailX + 5.0f, boxBottom - 2.0f }, WHITE);
    DrawText(text.c_str(), static_cast<int>(box.x) + kPadding, static_cast<int>(box.y) + kPadding, kFontSize, kInk);
}