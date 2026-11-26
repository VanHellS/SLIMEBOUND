#pragma once
#include "raylib.h"
#include "Constants.h"
#include "Projectile.h"
#include <vector>

enum class EnemyType {
    GREEN_SLIME,
    ARCANE_SPITTER,
    KING_SLIME
};

class Enemy {
private:
    EnemyType type;
    Rectangle bounds;
    Vector2 velocity;
    bool isGrounded;
    int facingDir;

    int hp;
    int maxHp;
    bool active;

    float actionTimer;
    float hitFlashTimer;
    float speedMultiplier;
    float preferredDist;

    int bossAttackCycle;
    bool isSlamJumping;
    bool isEnraged;
    bool justEnraged;

    void ShootAtPlayer(Vector2 playerCenter, std::vector<Projectile>& projectiles, Sound sfxShoot);
    void ShootBossSpread(Vector2 playerCenter, std::vector<Projectile>& projectiles, Sound sfxShoot);
    void TriggerGroundSlamWave(std::vector<Projectile>& projectiles);

public:
    Enemy(EnemyType enemyType, float x, float y);

    void Update(float dt, Vector2 playerCenter, const std::vector<Rectangle>& platforms,
        std::vector<Projectile>& projectiles, Sound sfxJump = { 0 }, Sound sfxShoot = { 0 });
    void TakeDamage(int damage);
    void Draw(Texture2D greenTex = { 0 }, Texture2D spitterTex = { 0 }, Texture2D bossTex = { 0 }, Texture2D bossEnragedTex = { 0 }) const;

    Rectangle GetBounds() const { return bounds; }
    bool IsActive() const { return active; }
    EnemyType GetType() const { return type; }
    int GetHP() const { return hp; }
    int GetMaxHP() const { return maxHp; }
    bool IsEnraged() const { return isEnraged; }

    bool ConsumeJustEnraged() {
        if (justEnraged) {
            justEnraged = false;
            return true;
        }
        return false;
    }
};