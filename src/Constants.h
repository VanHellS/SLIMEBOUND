#pragma once
#include "raylib.h"

constexpr int SCREEN_WIDTH = 1280;
constexpr int SCREEN_HEIGHT = 720;
constexpr int TARGET_FPS = 60;

namespace Physics {
    constexpr float GRAVITY = 1650.0f;
    constexpr float PLAYER_SPEED = 380.0f;
    constexpr float JUMP_FORCE = -780.0f;
    constexpr float PROJECTILE_SPEED = 820.0f;
    constexpr float ENEMY_PROJECTILE_SPEED = 450.0f;
    constexpr float SHOOT_COOLDOWN = 0.25f;
}

enum class GameState {
    MENU,
    LEVEL_SELECT,
    GAMEPLAY,
    PAUSED,
    VICTORY,
    GAME_OVER,
    CREDITS
};

namespace Palette {
    constexpr Color BG_DARK = { 22, 17, 36, 255 };       
    constexpr Color STONE_CARD = { 35, 27, 56, 255 };      
    constexpr Color PLATFORM_FILL = { 44, 35, 70, 255 };   
    constexpr Color ARCANE_PURPLE = { 184, 51, 255, 255 };  
    constexpr Color ELECTRIC_CYAN = { 0, 210, 255, 255 };   
    constexpr Color ROYAL_GOLD = { 242, 201, 76, 255 };     
    constexpr Color SLIME_GREEN = { 57, 255, 20, 255 };     
    constexpr Color CRIMSON_RED = { 255, 59, 92, 255 };     
    constexpr Color TEXT_WHITE = { 240, 240, 245, 255 };
}