#pragma once
#include "raylib.h"
#include "Constants.h"
#include "Projectile.h"
#include <vector>

class Player {
private:
    Rectangle bounds;
    Vector2 velocity;
    bool isGrounded;
    int facingDir;
    float shootTimer;
    float invulnTimer;

    int hp;
    int maxHp;

    void Shoot(std::vector<Projectile>& projectiles, Sound sfxShoot);

public:
    Player();
    void Reset(float x, float y);
    void Update(float dt, const std::vector<Rectangle>& platforms, std::vector<Projectile>& projectiles,
        Sound sfxJump = { 0 }, Sound sfxShoot = { 0 });
    void TakeDamage(int damage);
    void Heal(int amount);
    void Draw(Texture2D tex = { 0 }) const;

    Rectangle GetBounds() const { return bounds; }
    Vector2 GetCenter() const { return { bounds.x + bounds.width * 0.5f, bounds.y + bounds.height * 0.5f }; }
    int GetHP() const { return hp; }
    int GetMaxHP() const { return maxHp; }
    bool IsAlive() const { return hp > 0; }
};