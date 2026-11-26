#pragma once
#include "Constants.h"
#include "UI.h"
#include "Player.h"
#include "Enemy.h"
#include "Projectile.h"
#include <vector>

class Game {
private:
    GameState currentState;
    bool shouldQuit;
    bool isFullscreen;

    RenderTexture2D renderTarget;
    Vector2 virtualMouse;

    Texture2D texBg;
    Texture2D texPlatform;
    Texture2D texKnight;
    Texture2D texGreenSlime;
    Texture2D texSpitter;
    Texture2D texKingSlime;
    Texture2D texKingSlimeEnraged;
    Texture2D texProjOrb;
    Texture2D texBtnFrame;
    Texture2D texLogo;

    Music bgmMenu;
    Music bgmGameplay;
    Music bgmBoss;
    Sound sfxClick;
    Sound sfxJump;
    Sound sfxShoot;
    Sound sfxHit;
    Sound sfxHurt;
    Sound sfxKill;
    Sound sfxEnemyJump;
    Sound sfxEnemyShoot;

    bool isMusicMuted;
    bool isSfxMuted;

    NeonButton btnPlay;
    NeonButton btnCredits;
    NeonButton btnExit;
    NeonButton btnBackToMenu;

    NeonButton btnMenuMuteMusic;
    NeonButton btnMenuMuteSfx;
    NeonButton btnMenuFullscreen;

    NeonButton btnLevel1;
    NeonButton btnLevel2;
    NeonButton btnLevel3;

    NeonButton btnStartStage;

    NeonButton btnResume;
    NeonButton btnPauseLevelSelect;
    NeonButton btnPauseMainMenu;
    NeonButton btnPauseMuteMusic;
    NeonButton btnPauseMuteSfx;
    NeonButton btnPauseFullscreen;

    NeonButton btnNextLevel;
    NeonButton btnPlayAgain;
    NeonButton btnEndToMenu;
    NeonButton btnViewCredits;
    NeonButton btnVictoryPlayAgain;

    Player player;
    std::vector<Rectangle> platforms;
    std::vector<Enemy> enemies;
    std::vector<Projectile> projectiles;

    int currentLevel;
    int unlockedLevel;
    int totalLevels;
    int currentWave;
    int totalWaves;
    bool isWaveIntermission;
    bool isEndingCredits;
    bool showControlsPopup;
    float intermissionTimer;
    float waveBannerTimer;
    int lastHealAmount;

    Camera2D camera;
    float shakeTimer;
    float shakeIntensity;

    Music LoadMusicSafe(const char* basePath) const;
    Sound LoadSoundSafe(const char* basePath, float volume = 0.35f) const;
    void PlaySfx(Sound sfx) const;
    void UpdateMusic();
    void ToggleMusicMute();
    void ToggleSfxMute();
    void ToggleFullscreenMode();
    void SyncAudioButtons();
    void SyncDisplayButtons();
    void SyncLevelButtons();

    void InitArena();
    void StartLevel(int levelNumber);
    void StartWave(int waveNumber);
    void HandleCombatCollisions();
    void TriggerShake(float duration, float intensity);

    void UpdateMenu();
    void DrawMenu() const;

    void UpdateLevelSelect();
    void DrawLevelSelect() const;

    void UpdateGameplay(float dt);
    void DrawGameplay() const;
    void DrawHUD() const;
    void DrawControlsPopup() const;

    void UpdatePaused();
    void DrawPaused() const;

    void UpdateEndScreen();
    void DrawVictory() const;
    void DrawGameOver() const;

    void UpdateCredits();
    void DrawCredits() const;

    void DrawBackgroundGrid() const;
    void DrawPlatforms() const;

public:
    Game();
    ~Game();
    void Run();
};