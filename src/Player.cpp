#include "Player.h"

Player::Player()
    : bounds{ 120.0f, 500.0f, 40.0f, 56.0f },
    velocity{ 0.0f, 0.0f },
    isGrounded(false),
    facingDir(1),
    shootTimer(0.0f),
    invulnTimer(0.0f),
    hp(5),
    maxHp(5) {
}

void Player::Reset(float x, float y) {
    bounds.x = x;
    bounds.y = y;
    velocity = { 0.0f, 0.0f };
    isGrounded = false;
    facingDir = 1;
    shootTimer = 0.0f;
    invulnTimer = 0.0f;
    hp = maxHp;
}

void Player::TakeDamage(int damage) {
    if (invulnTimer > 0.0f || hp <= 0) return;

    hp -= damage;
    if (hp < 0) hp = 0;
    invulnTimer = 1.0f;
}

void Player::Heal(int amount) {
    if (hp <= 0) return;
    hp += amount;
    if (hp > maxHp) hp = maxHp;
}

void Player::Update(float dt, const std::vector<Rectangle>& platforms, std::vector<Projectile>& projectiles,
    Sound sfxJump, Sound sfxShoot) {
    if (invulnTimer > 0.0f) {
        invulnTimer -= dt;
    }

    float moveDir = 0.0f;
    if (IsKeyDown(KEY_A)) {
        moveDir = -1.0f;
        facingDir = -1;
    }
    if (IsKeyDown(KEY_D)) {
        moveDir = 1.0f;
        facingDir = 1;
    }
    velocity.x = moveDir * Physics::PLAYER_SPEED;

    if (IsKeyPressed(KEY_W) && isGrounded) {
        velocity.y = Physics::JUMP_FORCE;
        isGrounded = false;
        if (sfxJump.frameCount > 0) PlaySound(sfxJump);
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
            }
            else if (velocity.y < 0.0f) {
                bounds.y = plat.y + plat.height;
                velocity.y = 0.0f;
            }
        }
    }

    if (shootTimer > 0.0f) shootTimer -= dt;

    if (IsKeyDown(KEY_J) && shootTimer <= 0.0f) {
        Shoot(projectiles, sfxShoot);
        shootTimer = Physics::SHOOT_COOLDOWN;
    }
}

void Player::Shoot(std::vector<Projectile>& projectiles, Sound sfxShoot) {
    float spawnX = (facingDir == 1) ? (bounds.x + bounds.width + 6.0f) : (bounds.x - 6.0f);
    float spawnY = bounds.y + bounds.height * 0.45f;
    Vector2 vel = { facingDir * Physics::PROJECTILE_SPEED, 0.0f };

    Projectile proj;
    proj.Spawn({ spawnX, spawnY }, vel, true, Palette::ELECTRIC_CYAN);
    projectiles.push_back(proj);

    if (sfxShoot.frameCount > 0) PlaySound(sfxShoot);
}

void Player::Draw(Texture2D tex) const {
    if (invulnTimer > 0.0f && ((int)(invulnTimer * 12) % 2 == 0)) {
        return;
    }

    if (tex.id > 0) {
        Rectangle src = { 0.0f, 0.0f, (float)tex.width * facingDir, (float)tex.height };
        DrawTexturePro(tex, src, bounds, { 0.0f, 0.0f }, 0.0f, WHITE);
        return;
    }

    DrawRectangleRec(bounds, Palette::STONE_CARD);
    DrawRectangleLinesEx(bounds, 2.5f, Palette::ELECTRIC_CYAN);
}