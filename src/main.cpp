#include "raylib.h"
#include "platform/overlay.h"
#include "platform/focus_monitor.h"
#include "app/focus_rules.h"
#include "pet/pet.h"
#include "ui/speech_bubble.h"

#include <cstdio>
#include <string>

constexpr int   kWidth = 256;
constexpr int   kHeight = 256;
constexpr float kFocusPollSeconds = 1.0f;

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

    FocusRules rules(FocusRulesConfig{
        .allowKeywords = { "Visual Studio", "Pixelorama", "Google Docs",
                              "CS 4040", "CS 3200", "CS 3620", "AI 3100", "CHEM 1510" },
        .blockKeywords = { "YouTube", "Reddit", "Netflix", "Instagram", "TikTok" },
        .ignoreKeywords = {},
        .graceSeconds = 10.0,
        .idleLimitSeconds = 300.0,
        });
    FocusState lastState = rules.state();
    float focusPollTimer = 0.0f;

    if (!overlay::create(kWidth, kHeight)) {
        pet.unload();
        UnloadRenderTexture(canvas);
        CloseWindow();
        return 1;
    }

    while (!overlay::shouldClose()) {
        const float dt = GetFrameTime();

        focusPollTimer += dt;
        if (focusPollTimer >= kFocusPollSeconds) {
            focusPollTimer -= kFocusPollSeconds;
            const std::string title = focus::activeWindowTitle();
            const FocusState state = rules.update(title, focus::idleSeconds(), kFocusPollSeconds);

            if (state != lastState) {
                std::printf("STATE: %s -> %s  (\"%s\")\n", toString(lastState), toString(state), title.c_str());

                pet.setAgitated(state == FocusState::Distracted);
                if (state == FocusState::Distracted) {
                    bubble.scold();
                }
                else if (lastState == FocusState::Distracted && state != FocusState::Idle) {
                    bubble.praise();
                }
                else if (lastState == FocusState::Distracted) {
                    bubble.hide();
                }
                lastState = state;
            }
        }

        pet.update(dt);
        bubble.update(dt);

        BeginTextureMode(canvas);
        ClearBackground(BLANK);
        pet.draw(kWidth, kHeight);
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