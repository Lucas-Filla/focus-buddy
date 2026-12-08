#include "raylib.h"
#include "platform/overlay.h"
#include "platform/focus_monitor.h"
#include "app/focus_rules.h"
#include "app/focus_session.h"
#include "pet/pet.h"
#include "ui/speech_bubble.h"

#include <cstdio>
#include <string>
#include <algorithm>

constexpr int   kWidth = 256;
constexpr int   kHeight = 256;
constexpr float kFocusPollSeconds = 1.0f;

enum MenuItem { kStart25, kStart50, kStartStopwatch, kStopSession, kQuit };

const Color kInk = { 42, 20, 3, 255 };

void drawTimer(int totalSeconds) {
    constexpr int kFontSize = 20;
    constexpr int kOutline = 2;
    constexpr int kMarginRight = 32;
    constexpr int kY = 64;

    const int hours = totalSeconds / 3600;
    const int minutes = (totalSeconds % 3600) / 60;
    const int seconds = totalSeconds % 60;
    const char* text = (hours > 0) ? TextFormat("%d:%02d:%02d", hours, minutes, seconds)
        : TextFormat("%02d:%02d", minutes, seconds);
    const int width = MeasureText(text, kFontSize);
    const int x = kWidth - width - kMarginRight;

    for (int dx = -kOutline; dx <= kOutline; dx += kOutline) {
        for (int dy = -kOutline; dy <= kOutline; dy += kOutline) {
            if (dx != 0 || dy != 0) {
                DrawText(text, x + dx, kY + dy, kFontSize, kInk);
            }
        }
    }
    DrawText(text, x, kY, kFontSize, WHITE);
}

int main() {
    SetConfigFlags(FLAG_WINDOW_HIDDEN);
    InitWindow(kWidth, kHeight, "Focus Buddy renderer");
    SetTargetFPS(30);
    SetTraceLogLevel(LOG_WARNING);

    RenderTexture2D canvas = LoadRenderTexture(kWidth, kHeight);

    Pet pet;
    if (!pet.load("orange_cat")) {
        UnloadRenderTexture(canvas);
        CloseWindow();
        return 1;
    }

    SpeechBubble bubble(
        { "Hey! Back to work!", "Are you fur real rn?", "No dih for you, Kian", "Go to bed.",
          "You fcking chud.", "LOCK TF IN!", "Holy chudlite..", "This is a-paw-ling." },
        { "Good boy." });

    const FocusRulesConfig rulesConfig{
        .allowKeywords = { "Visual Studio", "Pixelorama", "Google Docs",
                              "CS 4040", "CS 3200", "CS 3620", "AI 3100", "CHEM 1510" },
        .blockKeywords = { "YouTube", "Reddit", "Netflix", "Instagram", "TikTok" },
        .ignoreKeywords = {},
        .graceSeconds = 10.0,
        .idleLimitSeconds = 300.0,
    };
    FocusRules rules(rulesConfig);
    FocusState lastState = rules.state();
    float focusPollTimer = 0.0f;

    FocusSession session;

    if (!overlay::create(kWidth, kHeight)) {
        pet.unload();
        UnloadRenderTexture(canvas);
        CloseWindow();
        return 1;
    }
    overlay::setMenu({ "Start 25-minute session", "Start 50-minute session", "Start stopwatch session",
                       "Stop session", "Quit" });

    while (!overlay::shouldClose()) {
        constexpr float kMaxFrameSeconds = 0.25f;
        const float dt = std::min(GetFrameTime(), kMaxFrameSeconds);

        const int choice = overlay::takeMenuChoice();
        if (choice == kQuit) break;

        if (choice == kStart25 || choice == kStart50 || choice == kStartStopwatch) {
            if (choice == kStartStopwatch) {
                session.startStopwatch();
            }
            else {
                session.start(choice == kStart25 ? 25.0 : 50.0);
            }
            rules = FocusRules(rulesConfig);
            lastState = rules.state();
            focusPollTimer = 0.0f;
            pet.setAgitated(false);
            bubble.say("Let's lock in!", 3.0f);
        }
        else if (choice == kStopSession && session.isActive()) {
            const bool wasStopwatch = session.kind() == FocusSession::Kind::Stopwatch;
            session.stop();
            pet.setAgitated(false);
            if (wasStopwatch) {
                const int minutes = static_cast<int>(session.elapsedSeconds() / 60.0);
                bubble.say(TextFormat("%d min focused!", minutes), 5.0f);
            }
            else {
                bubble.hide();
            }
        }

        if (session.isActive()) {
            if (session.update(dt)) {
                pet.setAgitated(false);
                bubble.say("Session done!", 5.0f);
            }
            else {
                focusPollTimer += dt;
                if (focusPollTimer >= kFocusPollSeconds) {
                    focusPollTimer -= kFocusPollSeconds;
                    const std::string title = focus::activeWindowTitle();
                    const FocusState state = rules.update(title, focus::idleSeconds(), kFocusPollSeconds);

                    if (state != lastState) {
                        std::printf("STATE: %s -> %s  (\"%s\")\n", toString(lastState), toString(state), title.c_str());

                        pet.setAgitated(state == FocusState::Distracted);
                        session.setPaused(state == FocusState::Idle || state == FocusState::Distracted);

                        if (state == FocusState::Distracted) {
                            bubble.scold();
                        }
                        else if (state == FocusState::Idle) {
                            bubble.show("You still there?");
                        }
                        else if (lastState == FocusState::Distracted) {
                            bubble.praise();
                        }
                        else if (lastState == FocusState::Idle) {
                            bubble.say("Welcome back!", 3.0f);
                        }
                        lastState = state;
                    }
                }
            }
        }

        pet.update(dt);
        bubble.update(dt);

        BeginTextureMode(canvas);
        ClearBackground(BLANK);
        pet.draw(kWidth, kHeight);
        if (session.isActive()) {
            if (session.kind() == FocusSession::Kind::Countdown) {
                drawTimer(static_cast<int>(session.remainingSeconds() + 0.999));
            }
            else {
                drawTimer(static_cast<int>(session.elapsedSeconds()));
            }
        }
        bubble.draw(kWidth);
        EndTextureMode();

        Image frameImage = LoadImageFromTexture(canvas.texture);
        ImageFlipVertical(&frameImage);
        overlay::present(static_cast<const unsigned char*>(frameImage.data), frameImage.width, frameImage.height);
        UnloadImage(frameImage);

        BeginDrawing();
        EndDrawing();
    }

    overlay::destroy();
    pet.unload();
    UnloadRenderTexture(canvas);
    CloseWindow();
    return 0;
}