#include "Enemy.h"
#include <cmath>

Enemy::Enemy(EnemyType enemyType, float x, float y)
    : type(enemyType),
    velocity{ 0.0f, 0.0f },
    isGrounded(false),
    facingDir(-1),
    active(true),
    hitFlashTimer(0.0f),
    bossAttackCycle(0),
    isSlamJumping(false),
    isEnraged(false),
    justEnraged(false)
{
    speedMultiplier = GetRandomValue(85, 115) / 100.0f;

    if (type == EnemyType::GREEN_SLIME) {
        bounds = { x, y, 44.0f, 34.0f };
        maxHp = 3;
        actionTimer = GetRandomValue(50, 140) / 100.0f;
        preferredDist = 0.0f;
    }
    else if (type == EnemyType::ARCANE_SPITTER) {
        bounds = { x, y, 50.0f, 44.0f };
        maxHp = 3;
        actionTimer = GetRandomValue(100, 200) / 100.0f;
        preferredDist = (float)GetRandomValue(250, 420);
    }
    else {
        bounds = { x, y, 112.0f, 88.0f };
        maxHp = 24;
        actionTimer = 1.82f;
        preferredDist = 0.0f;
    }
    hp = maxHp;
}

void Enemy::Update(float dt, Vector2 playerCenter, const std::vector<Rectangle>& platforms,
    std::vector<Projectile>& projectiles, Sound sfxJump, Sound sfxShoot) {
    if (!active) return;

    if (hitFlashTimer > 0.0f) hitFlashTimer -= dt;

    Vector2 center = { bounds.x + bounds.width * 0.5f, bounds.y + bounds.height * 0.5f };
    float dx = playerCenter.x - center.x;
    float dy = playerCenter.y - center.y;
    float dist = std::sqrt(dx * dx + dy * dy);

    facingDir = (dx >= 0.0f) ? 1 : -1;
    actionTimer -= dt;

    if (type == EnemyType::GREEN_SLIME) {
        velocity.x = (std::abs(dx) > 10.0f) ? (facingDir * 105.0f * speedMultiplier) : 0.0f;

        if (actionTimer <= 0.0f && isGrounded) {
            velocity.y = -760.0f;
            actionTimer = GetRandomValue(100, 160) / 100.0f;
            isGrounded = false;
            if (sfxJump.frameCount > 0) PlaySound(sfxJump);
        }
    }
    else if (type == EnemyType::ARCANE_SPITTER) {
        float moveSpeed = 95.0f * speedMultiplier;
        if (dist > preferredDist + 50.0f) velocity.x = facingDir * moveSpeed;
        else if (dist < preferredDist - 50.0f) velocity.x = -facingDir * moveSpeed;
        else velocity.x = 0.0f;

        if (actionTimer <= 0.0f && dist < 750.0f) {
            ShootAtPlayer(playerCenter, projectiles, sfxShoot);
            actionTimer = 2.0f;
        }
    }
    else if (type == EnemyType::KING_SLIME) {
        float walkSpeed = isEnraged ? 140.0f : 90.0f;
        float nextCooldown = isEnraged ? 1.76f : 2.6f;

        if (isGrounded) {
            velocity.x = (std::abs(dx) > 16.0f) ? (facingDir * walkSpeed) : 0.0f;
        }

        if (actionTimer <= 0.0f && isGrounded) {
            if (bossAttackCycle % 2 == 0) {
                ShootBossSpread(playerCenter, projectiles, sfxShoot);
                actionTimer = nextCooldown;
            }
            else {
                velocity.y = isEnraged ? -880.0f : -840.0f;
                velocity.x = facingDir * (isEnraged ? 290.0f : 225.0f);
                isGrounded = false;
                isSlamJumping = true;
                actionTimer = nextCooldown + 0.1f;
                if (sfxJump.frameCount > 0) PlaySound(sfxJump);
            }
            bossAttackCycle++;
        }
    }

    velocity.y += Physics::GRAVITY * dt;
    bounds.x += velocity.x * dt;

    if (bounds.x < 0.0f) bounds.x = 0.0f;
    if (bounds.x + bounds.width > SCREEN_WIDTH) bounds.x = SCREEN_WIDTH - bounds.width;

    for (const auto& plat : platforms) {
        if (CheckCollisionRecs(bounds, plat)) {
            if (velocity.x > 0.0f) bounds.x = plat.x - bounds.width;
            else if (velocity.x < 0.0f) bounds.x = plat.x + plat.width;
        }
    }

    bounds.y += velocity.y * dt;
    isGrounded = false;

    for (const auto& plat : platforms) {
        if (CheckCollisionRecs(bounds, plat)) {
            if (velocity.y > 0.0f) {
                bounds.y = plat.y - bounds.height;
                velocity.y = 0.0f;
                isGrounded = true;

                if (type == EnemyType::KING_SLIME && isSlamJumping) {
                    isSlamJumping = false;
                    TriggerGroundSlamWave(projectiles);
                }
            }
            else if (velocity.y < 0.0f) {
                bounds.y = plat.y + plat.height;
                velocity.y = 0.0f;
            }
        }
    }
}

void Enemy::ShootAtPlayer(Vector2 playerCenter, std::vector<Projectile>& projectiles, Sound sfxShoot) {
    Vector2 startPos = { bounds.x + bounds.width * 0.5f, bounds.y + bounds.height * 0.4f };
    float dx = playerCenter.x - startPos.x;
    float dy = playerCenter.y - startPos.y;
    float len = std::sqrt(dx * dx + dy * dy);
    if (len <= 0.001f) return;

    Vector2 vel = {
        (dx / len) * Physics::ENEMY_PROJECTILE_SPEED,
        (dy / len) * Physics::ENEMY_PROJECTILE_SPEED
    };

    Projectile proj;
    proj.Spawn(startPos, vel, false, Palette::ARCANE_PURPLE, true, 7.0f);
    projectiles.push_back(proj);

    if (sfxShoot.frameCount > 0) PlaySound(sfxShoot);
}

void Enemy::ShootBossSpread(Vector2 playerCenter, std::vector<Projectile>& projectiles, Sound sfxShoot) {
    Vector2 startPos = { bounds.x + bounds.width * 0.5f, bounds.y + bounds.height * 0.42f };
    float baseAngle = std::atan2(playerCenter.y - startPos.y, playerCenter.x - startPos.x);

    int count = isEnraged ? 5 : 3;
    float stepDeg = isEnraged ? 12.0f : 16.0f;
    float speed = isEnraged ? 520.0f : 440.0f;
    Color orbColor = isEnraged ? Palette::CRIMSON_RED : Palette::ROYAL_GOLD;
    float startOffset = -((count - 1) * 0.5f) * stepDeg;

    for (int i = 0; i < count; i++) {
        float angleRad = baseAngle + (startOffset + i * stepDeg) * DEG2RAD;
        Vector2 vel = { std::cos(angleRad) * speed, std::sin(angleRad) * speed };

        Projectile proj;
        proj.Spawn(startPos, vel, false, orbColor, true, 9.0f);
        projectiles.push_back(proj);
    }

    if (sfxShoot.frameCount > 0) PlaySound(sfxShoot);
}

void Enemy::TriggerGroundSlamWave(std::vector<Projectile>& projectiles) {
    float waveY = bounds.y + bounds.height - 14.0f;
    float waveSpeed = isEnraged ? 540.0f : 430.0f;

    Projectile leftWave, rightWave;
    leftWave.Spawn({ bounds.x - 8.0f, waveY }, { -waveSpeed, 0.0f }, false, Palette::CRIMSON_RED, false, 10.0f);
    rightWave.Spawn({ bounds.x + bounds.width + 8.0f, waveY }, { waveSpeed, 0.0f }, false, Palette::CRIMSON_RED, false, 10.0f);

    projectiles.push_back(leftWave);
    projectiles.push_back(rightWave);
}

void Enemy::TakeDamage(int damage) {
    if (!active) return;

    hp -= damage;
    hitFlashTimer = 0.12f;

    if (type == EnemyType::KING_SLIME && !isEnraged && hp > 0 && hp <= maxHp / 2) {
        isEnraged = true;
        justEnraged = true;
    }

    if (hp <= 0) {
        hp = 0;
        active = false;
    }
}

void Enemy::Draw(Texture2D greenTex, Texture2D spitterTex, Texture2D bossTex, Texture2D bossEnragedTex) const {
    if (!active) return;

    Texture2D tex = greenTex;
    if (type == EnemyType::ARCANE_SPITTER) {
        tex = spitterTex;
    }
    else if (type == EnemyType::KING_SLIME) {
        tex = (isEnraged && bossEnragedTex.id > 0) ? bossEnragedTex : bossTex;
    }

    if (type == EnemyType::KING_SLIME && isEnraged && bossEnragedTex.id == 0) {
        float pulse = 4.0f + std::sin((float)GetTime() * 10.0f) * 3.0f;
        Rectangle aura = {
            bounds.x - pulse,
            bounds.y - 28.0f - pulse,
            bounds.width + pulse * 2.0f,
            bounds.height + 28.0f + pulse * 2.0f
        };
        DrawRectangleRounded(aura, 0.45f, 8, Fade(Palette::CRIMSON_RED, 0.30f));
    }

    if (tex.id > 0) {
        Rectangle dest = bounds;
        if (type == EnemyType::KING_SLIME) {
            dest.y -= 28.0f;
            dest.height += 28.0f;

            if (isEnraged && bossEnragedTex.id > 0) {
                dest.x -= 7.0f;
                dest.width += 14.0f;
            }
        }
        else if (type == EnemyType::ARCANE_SPITTER) {
            dest.y -= 10.0f;
            dest.height += 10.0f;
        }

        Rectangle src = { 0.0f, 0.0f, (float)tex.width * facingDir, (float)tex.height };
        Color tint = WHITE;
        if (hitFlashTimer > 0.0f) {
            tint = Palette::CRIMSON_RED;
        }
        else if (type == EnemyType::KING_SLIME && isEnraged && bossEnragedTex.id == 0) {
            tint = { 255, 145, 145, 255 };
        }

        DrawTexturePro(tex, src, dest, { 0.0f, 0.0f }, 0.0f, tint);

        if (type != EnemyType::KING_SLIME) {
            float hpRatio = (float)hp / (float)maxHp;
            DrawRectangleRec({ bounds.x, dest.y - 8.0f, bounds.width, 5.0f }, Palette::STONE_CARD);
            DrawRectangleRec({ bounds.x, dest.y - 8.0f, bounds.width * hpRatio, 5.0f }, Palette::CRIMSON_RED);
        }
        return;
    }

    Color baseColor = (type == EnemyType::GREEN_SLIME) ? Palette::SLIME_GREEN :
        (type == EnemyType::ARCANE_SPITTER) ? Palette::ARCANE_PURPLE :
        (isEnraged ? Palette::CRIMSON_RED : Palette::ROYAL_GOLD);
    DrawRectangleRounded(bounds, 0.45f, 6, Fade(baseColor, 0.4f));
    DrawRectangleRoundedLinesEx(bounds, 0.45f, 6, 2.5f, baseColor);
}