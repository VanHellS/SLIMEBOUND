#pragma once
#include "raylib.h"
#include "Constants.h"
#include <string>

struct NeonButton {
    Rectangle bounds;
    std::string text;
    Color borderColor;
    bool isHovered;
    bool enabled;

    NeonButton(float x, float y, float w, float h, const std::string& btnText, Color color, bool isEnabled = true)
        : bounds{ x, y, w, h }, text(btnText), borderColor(color), isHovered(false), enabled(isEnabled) {
    }

    void SetLabel(const std::string& newText, Color newColor) {
        text = newText;
        borderColor = newColor;
    }

    bool Update(Vector2 mousePos) {
        if (!enabled) {
            isHovered = false;
            return false;
        }
        isHovered = CheckCollisionPointRec(mousePos, bounds);
        return isHovered && IsMouseButtonPressed(MOUSE_BUTTON_LEFT);
    }

    void Draw(Texture2D frameTex = { 0 }) const {
        if (frameTex.id > 0) {
            Rectangle src = { 0.0f, 0.0f, (float)frameTex.width, (float)frameTex.height };
            Color tint = !enabled
                ? Color{ 100, 100, 115, 175 }
            : (isHovered ? WHITE : Color{ 210, 210, 225, 235 });
            DrawTexturePro(frameTex, src, bounds, { 0.0f, 0.0f }, 0.0f, tint);
        }
        else {
            Color bg = !enabled
                ? Color{ 26, 22, 38, 230 }
            : (isHovered ? Color{ 55, 42, 88, 255 } : Palette::STONE_CARD);
            Color border = !enabled ? DARKGRAY : borderColor;
            DrawRectangleRec(bounds, bg);
            DrawRectangleLinesEx(bounds, (enabled && isHovered) ? 3.0f : 2.0f, border);
        }

        int fontSize = 21;
        int textWidth = MeasureText(text.c_str(), fontSize);
        int textX = (int)(bounds.x + (bounds.width - textWidth) * 0.5f);
        int textY = (int)(bounds.y + (bounds.height - fontSize) * 0.5f);

        Color textCol = !enabled
            ? GRAY
            : (isHovered ? Palette::ROYAL_GOLD : Palette::TEXT_WHITE);
        DrawText(text.c_str(), textX, textY, fontSize, textCol);
    }
};