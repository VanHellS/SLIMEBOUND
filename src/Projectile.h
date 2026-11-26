#pragma once
#include "raylib.h"
#include "Constants.h"
#include <vector>

struct Projectile {
    Vector2 position = { 0.0f, 0.0f };
    Vector2 velocity = { 0.0f, 0.0f };
    float radius = 7.0f;
    bool active = false;
    bool isFromPlayer = true;
    bool passThroughPlatforms = false;
    Color color = Palette::ELECTRIC_CYAN;

    void Spawn(Vector2 startPos, Vector2 vel, bool fromPlayer, Color projColor, bool ignorePlatforms = false, float projRadius = 7.0f) {
        position = startPos;
        velocity = vel;
        isFromPlayer = fromPlayer;
        color = projColor;
        passThroughPlatforms = ignorePlatforms;
        radius = projRadius;
        active = true;
    }

    void Update(float dt, const std::vector<Rectangle>& platforms) {
        if (!active) return;

        position.x += velocity.x * dt;
        position.y += velocity.y * dt;

        if (position.x < -50 || position.x > SCREEN_WIDTH + 50 ||
            position.y < -50 || position.y > SCREEN_HEIGHT + 50) {
            active = false;
            return;
        }

        if (!passThroughPlatforms) {
            for (const auto& plat : platforms) {
                if (CheckCollisionCircleRec(position, radius, plat)) {
                    active = false;
                    break;
                }
            }
        }
    }

    void Draw(Texture2D tex = { 0 }) const {
        if (!active) return;

        if (tex.id > 0) {
            float size = radius * 3.0f;
            Rectangle src = { 0.0f, 0.0f, static_cast<float>(tex.width), static_cast<float>(tex.height) };
            Rectangle dest = { position.x - size * 0.5f, position.y - size * 0.5f, size, size };
            DrawTexturePro(tex, src, dest, { 0.0f, 0.0f }, 0.0f, color);
            return;
        }

        DrawCircleV(position, radius + 4.0f, Fade(color, 0.35f));
        DrawCircleV(position, radius, color);
        DrawCircleV(position, radius * 0.45f, WHITE);
    }
};