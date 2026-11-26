#include "Game.h"

Game::Game()
    : currentState(GameState::MENU),
    shouldQuit(false),
    isFullscreen(false),
    renderTarget{ 0 },
    virtualMouse{ 0.0f, 0.0f },
    texBg{ 0 },
    texPlatform{ 0 },
    texKnight{ 0 },
    texGreenSlime{ 0 },
    texSpitter{ 0 },
    texKingSlime{ 0 },
    texKingSlimeEnraged{ 0 },
    texProjOrb{ 0 },
    texBtnFrame{ 0 },
    texLogo{ 0 },
    bgmMenu{ 0 },
    bgmGameplay{ 0 },
    bgmBoss{ 0 },
    sfxClick{ 0 },
    sfxJump{ 0 },
    sfxShoot{ 0 },
    sfxHit{ 0 },
    sfxHurt{ 0 },
    sfxKill{ 0 },
    sfxEnemyJump{ 0 },
    sfxEnemyShoot{ 0 },
    isMusicMuted(false),
    isSfxMuted(false),
    btnPlay(SCREEN_WIDTH / 2.0f - 150, 300, 300, 56, "PLAY GAME", Palette::ELECTRIC_CYAN),
    btnCredits(SCREEN_WIDTH / 2.0f - 150, 372, 300, 56, "CREDITS", Palette::ARCANE_PURPLE),
    btnExit(SCREEN_WIDTH / 2.0f - 150, 444, 300, 56, "EXIT", Palette::ROYAL_GOLD),
    btnBackToMenu(SCREEN_WIDTH / 2.0f - 140, 580, 280, 55, "BACK TO MENU", Palette::ELECTRIC_CYAN),
    btnMenuMuteMusic(301.5f, 524.0f, 215.0f, 48.0f, "MUSIC: ON", Palette::SLIME_GREEN),
    btnMenuMuteSfx(532.5f, 524.0f, 215.0f, 48.0f, "SFX: ON", Palette::SLIME_GREEN),
    btnMenuFullscreen(763.5f, 524.0f, 215.0f, 48.0f, "FULLSCREEN: ON", Palette::ELECTRIC_CYAN),
    btnLevel1(170.0f, 385.0f, 260.0f, 56.0f, "SELECT LEVEL 1", Palette::SLIME_GREEN, true),
    btnLevel2(510.0f, 385.0f, 260.0f, 56.0f, "LOCKED", GRAY, false),
    btnLevel3(850.0f, 385.0f, 260.0f, 56.0f, "LOCKED", GRAY, false),
    btnStartStage(SCREEN_WIDTH / 2.0f - 150.0f, 515.0f, 300.0f, 54.0f, "START STAGE 1", Palette::SLIME_GREEN),
    btnResume(SCREEN_WIDTH / 2.0f - 150, 220, 300, 54, "RESUME", Palette::SLIME_GREEN),
    btnPauseLevelSelect(SCREEN_WIDTH / 2.0f - 150, 288, 300, 54, "LEVEL SELECT", Palette::ELECTRIC_CYAN),
    btnPauseMainMenu(SCREEN_WIDTH / 2.0f - 150, 356, 300, 54, "MAIN MENU", Palette::ROYAL_GOLD),
    btnPauseMuteMusic(301.5f, 434.0f, 215.0f, 48.0f, "MUSIC: ON", Palette::SLIME_GREEN),
    btnPauseMuteSfx(532.5f, 434.0f, 215.0f, 48.0f, "SFX: ON", Palette::SLIME_GREEN),
    btnPauseFullscreen(763.5f, 434.0f, 215.0f, 48.0f, "FULLSCREEN: ON", Palette::ELECTRIC_CYAN),
    btnNextLevel(SCREEN_WIDTH / 2.0f - 285, 425, 265, 56, "NEXT LEVEL", Palette::SLIME_GREEN),
    btnPlayAgain(SCREEN_WIDTH / 2.0f - 285, 425, 265, 56, "PLAY AGAIN", Palette::ROYAL_GOLD),
    btnEndToMenu(SCREEN_WIDTH / 2.0f + 20, 425, 265, 56, "LEVEL SELECT", Palette::ELECTRIC_CYAN),
    btnViewCredits(SCREEN_WIDTH / 2.0f - 285, 425, 265, 56, "VIEW CREDITS", Palette::ROYAL_GOLD),
    btnVictoryPlayAgain(SCREEN_WIDTH / 2.0f + 20, 425, 265, 56, "PLAY AGAIN", Palette::ELECTRIC_CYAN),
    currentLevel(1),
    unlockedLevel(1),
    totalLevels(3),
    currentWave(1),
    totalWaves(3),
    isWaveIntermission(false),
    isEndingCredits(false),
    showControlsPopup(false),
    intermissionTimer(0.0f),
    waveBannerTimer(0.0f),
    lastHealAmount(0),
    shakeTimer(0.0f),
    shakeIntensity(0.0f)
{
    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "SLIMEBOUND");
    
    if (FileExists("assets/icon.png")) {
        Image appIcon = LoadImage("assets/icon.png");
        if (appIcon.data != nullptr) {
            SetWindowIcon(appIcon);
            UnloadImage(appIcon);
        }
    }

    int monitor = GetCurrentMonitor();
    SetWindowSize(GetMonitorWidth(monitor), GetMonitorHeight(monitor));
    ToggleFullscreen();
    isFullscreen = true;

    InitAudioDevice();
    SetTargetFPS(TARGET_FPS);
    SetExitKey(KEY_NULL);

    renderTarget = LoadRenderTexture(SCREEN_WIDTH, SCREEN_HEIGHT);
    SetTextureFilter(renderTarget.texture, TEXTURE_FILTER_BILINEAR);

    texBg = LoadTexture("assets/bg_dungeon.png");
    texPlatform = LoadTexture("assets/platform_stone.png");
    texKnight = LoadTexture("assets/knight.png");
    texGreenSlime = LoadTexture("assets/green_slime.png");
    texSpitter = LoadTexture("assets/arcane_spitter.png");
    texKingSlime = LoadTexture("assets/king_slime.png");
    texKingSlimeEnraged = LoadTexture("assets/king_slime_enraged.png");
    texProjOrb = LoadTexture("assets/proj_orb.png");
    texBtnFrame = LoadTexture("assets/btn_frame.png");
    texLogo = LoadTexture("assets/logo_slimebound.png");

    bgmMenu = LoadMusicSafe("assets/bgm_menu");
    bgmGameplay = LoadMusicSafe("assets/bgm_gameplay");
    bgmBoss = LoadMusicSafe("assets/bgm_boss");
    sfxClick = LoadSoundSafe("assets/sfx_click", 0.35f);
    sfxJump = LoadSoundSafe("assets/sfx_jump", 0.35f);
    sfxShoot = LoadSoundSafe("assets/sfx_shoot", 0.35f);
    sfxHit = LoadSoundSafe("assets/sfx_hit", 0.35f);
    sfxHurt = LoadSoundSafe("assets/sfx_hurt", 0.35f);
    sfxKill = LoadSoundSafe("assets/sfx_kill", 0.35f);
    sfxEnemyJump = LoadSoundSafe("assets/sfx_enemy_jump", 0.14f);
    sfxEnemyShoot = LoadSoundSafe("assets/sfx_enemy_shoot", 0.14f);

    SyncAudioButtons();
    SyncDisplayButtons();
    SyncLevelButtons();

    camera = { 0 };
    camera.target = { 0.0f, 0.0f };
    camera.offset = { 0.0f, 0.0f };
    camera.rotation = 0.0f;
    camera.zoom = 1.0f;

    InitArena();
}

Game::~Game() {
    if (renderTarget.id > 0) UnloadRenderTexture(renderTarget);

    if (texBg.id > 0) UnloadTexture(texBg);
    if (texPlatform.id > 0) UnloadTexture(texPlatform);
    if (texKnight.id > 0) UnloadTexture(texKnight);
    if (texGreenSlime.id > 0) UnloadTexture(texGreenSlime);
    if (texSpitter.id > 0) UnloadTexture(texSpitter);
    if (texKingSlime.id > 0) UnloadTexture(texKingSlime);
    if (texKingSlimeEnraged.id > 0) UnloadTexture(texKingSlimeEnraged);
    if (texProjOrb.id > 0) UnloadTexture(texProjOrb);
    if (texBtnFrame.id > 0) UnloadTexture(texBtnFrame);
    if (texLogo.id > 0) UnloadTexture(texLogo);

    if (bgmMenu.frameCount > 0) UnloadMusicStream(bgmMenu);
    if (bgmGameplay.frameCount > 0) UnloadMusicStream(bgmGameplay);
    if (bgmBoss.frameCount > 0) UnloadMusicStream(bgmBoss);
    if (sfxClick.frameCount > 0) UnloadSound(sfxClick);
    if (sfxJump.frameCount > 0) UnloadSound(sfxJump);
    if (sfxShoot.frameCount > 0) UnloadSound(sfxShoot);
    if (sfxHit.frameCount > 0) UnloadSound(sfxHit);
    if (sfxHurt.frameCount > 0) UnloadSound(sfxHurt);
    if (sfxKill.frameCount > 0) UnloadSound(sfxKill);
    if (sfxEnemyJump.frameCount > 0) UnloadSound(sfxEnemyJump);
    if (sfxEnemyShoot.frameCount > 0) UnloadSound(sfxEnemyShoot);

    CloseAudioDevice();
    CloseWindow();
}

Music Game::LoadMusicSafe(const char* basePath) const {
    const char* exts[] = { ".ogg", ".mp3", ".wav", ".flac", ".ogg.ogg", ".mp3.mp3", ".wav.wav" };
    for (int i = 0; i < 7; i++) {
        const char* fullPath = TextFormat("%s%s", basePath, exts[i]);
        if (FileExists(fullPath)) {
            Music m = LoadMusicStream(fullPath);
            if (m.frameCount > 0) {
                m.looping = true;
                return m;
            }
        }
    }
    return { 0 };
}

Sound Game::LoadSoundSafe(const char* basePath, float volume) const {
    const char* exts[] = { ".wav", ".ogg", ".mp3", ".wav.wav", ".ogg.ogg", ".mp3.mp3" };
    for (int i = 0; i < 6; i++) {
        const char* fullPath = TextFormat("%s%s", basePath, exts[i]);
        if (FileExists(fullPath)) {
            Sound s = LoadSound(fullPath);
            if (s.frameCount > 0) {
                SetSoundVolume(s, volume);
                return s;
            }
        }
    }
    return { 0 };
}

void Game::PlaySfx(Sound sfx) const {
    if (!isSfxMuted && sfx.frameCount > 0) {
        PlaySound(sfx);
    }
}

void Game::UpdateMusic() {
    bool inBattle = (currentState == GameState::GAMEPLAY || currentState == GameState::PAUSED);
    bool isBossFight = inBattle && (currentLevel == 3) && (bgmBoss.frameCount > 0);
    float targetVol = isMusicMuted ? 0.0f : 0.35f;

    if (isBossFight) {
        if (bgmMenu.frameCount > 0 && IsMusicStreamPlaying(bgmMenu)) StopMusicStream(bgmMenu);
        if (bgmGameplay.frameCount > 0 && IsMusicStreamPlaying(bgmGameplay)) StopMusicStream(bgmGameplay);

        if (!IsMusicStreamPlaying(bgmBoss)) PlayMusicStream(bgmBoss);
        SetMusicVolume(bgmBoss, targetVol);
        UpdateMusicStream(bgmBoss);
    }
    else if (inBattle && bgmGameplay.frameCount > 0) {
        if (bgmMenu.frameCount > 0 && IsMusicStreamPlaying(bgmMenu)) StopMusicStream(bgmMenu);
        if (bgmBoss.frameCount > 0 && IsMusicStreamPlaying(bgmBoss)) StopMusicStream(bgmBoss);

        if (!IsMusicStreamPlaying(bgmGameplay)) PlayMusicStream(bgmGameplay);
        SetMusicVolume(bgmGameplay, targetVol);
        UpdateMusicStream(bgmGameplay);
    }
    else if (bgmMenu.frameCount > 0) {
        if (bgmGameplay.frameCount > 0 && IsMusicStreamPlaying(bgmGameplay)) StopMusicStream(bgmGameplay);
        if (bgmBoss.frameCount > 0 && IsMusicStreamPlaying(bgmBoss)) StopMusicStream(bgmBoss);

        if (!IsMusicStreamPlaying(bgmMenu)) PlayMusicStream(bgmMenu);
        SetMusicVolume(bgmMenu, targetVol);
        UpdateMusicStream(bgmMenu);
    }
}

void Game::SyncAudioButtons() {
    if (isMusicMuted) {
        btnMenuMuteMusic.SetLabel("MUSIC: OFF", Palette::CRIMSON_RED);
        btnPauseMuteMusic.SetLabel("MUSIC: OFF", Palette::CRIMSON_RED);
    }
    else {
        btnMenuMuteMusic.SetLabel("MUSIC: ON", Palette::SLIME_GREEN);
        btnPauseMuteMusic.SetLabel("MUSIC: ON", Palette::SLIME_GREEN);
    }

    if (isSfxMuted) {
        btnMenuMuteSfx.SetLabel("SFX: OFF", Palette::CRIMSON_RED);
        btnPauseMuteSfx.SetLabel("SFX: OFF", Palette::CRIMSON_RED);
    }
    else {
        btnMenuMuteSfx.SetLabel("SFX: ON", Palette::SLIME_GREEN);
        btnPauseMuteSfx.SetLabel("SFX: ON", Palette::SLIME_GREEN);
    }
}

void Game::SyncDisplayButtons() {
    if (isFullscreen) {
        btnMenuFullscreen.SetLabel("FULLSCREEN: ON", Palette::ELECTRIC_CYAN);
        btnPauseFullscreen.SetLabel("FULLSCREEN: ON", Palette::ELECTRIC_CYAN);
    }
    else {
        btnMenuFullscreen.SetLabel("FULLSCREEN: OFF", Palette::ROYAL_GOLD);
        btnPauseFullscreen.SetLabel("FULLSCREEN: OFF", Palette::ROYAL_GOLD);
    }
}

void Game::SyncLevelButtons() {
    btnLevel1.enabled = true;
    btnLevel1.SetLabel("SELECT LEVEL 1", Palette::SLIME_GREEN);

    if (unlockedLevel >= 2) {
        btnLevel2.enabled = true;
        btnLevel2.SetLabel("SELECT LEVEL 2", Palette::ARCANE_PURPLE);
    }
    else {
        btnLevel2.enabled = false;
        btnLevel2.SetLabel("LOCKED", GRAY);
    }

    if (unlockedLevel >= 3) {
        btnLevel3.enabled = true;
        btnLevel3.SetLabel("SELECT LEVEL 3", Palette::ROYAL_GOLD);
    }
    else {
        btnLevel3.enabled = false;
        btnLevel3.SetLabel("LOCKED", GRAY);
    }
}

void Game::ToggleMusicMute() {
    isMusicMuted = !isMusicMuted;
    SyncAudioButtons();
    PlaySfx(sfxClick);
}

void Game::ToggleSfxMute() {
    isSfxMuted = !isSfxMuted;
    SyncAudioButtons();
    PlaySfx(sfxClick);
}

void Game::ToggleFullscreenMode() {
    if (!isFullscreen) {
        int monitor = GetCurrentMonitor();
        SetWindowSize(GetMonitorWidth(monitor), GetMonitorHeight(monitor));
        ToggleFullscreen();
        isFullscreen = true;
    }
    else {
        ToggleFullscreen();
        SetWindowSize(SCREEN_WIDTH, SCREEN_HEIGHT);
        int monitor = GetCurrentMonitor();
        int posX = (GetMonitorWidth(monitor) - SCREEN_WIDTH) / 2;
        int posY = (GetMonitorHeight(monitor) - SCREEN_HEIGHT) / 2;
        SetWindowPosition(posX, posY);
        isFullscreen = false;
    }
    SyncDisplayButtons();
    PlaySfx(sfxClick);
}

void Game::TriggerShake(float duration, float intensity) {
    if (duration > shakeTimer) shakeTimer = duration;
    if (intensity > shakeIntensity) shakeIntensity = intensity;
}

void Game::InitArena() {
    platforms.clear();

    platforms.push_back({ 0.0f, 650.0f, (float)SCREEN_WIDTH, 70.0f });

    platforms.push_back({ 140.0f, 510.0f, 260.0f, 26.0f });
    platforms.push_back({ 880.0f, 510.0f, 260.0f, 26.0f });

    platforms.push_back({ 490.0f, 380.0f, 300.0f, 26.0f });

    platforms.push_back({ 180.0f, 250.0f, 220.0f, 26.0f });
    platforms.push_back({ 880.0f, 250.0f, 220.0f, 26.0f });
}

void Game::StartLevel(int levelNumber) {
    if (levelNumber > unlockedLevel) return;

    currentLevel = levelNumber;
    totalWaves = (currentLevel == 3) ? 1 : 3;

    InitArena();
    player.Reset(180.0f, 580.0f);
    projectiles.clear();
    enemies.clear();

    isWaveIntermission = false;
    showControlsPopup = false;
    intermissionTimer = 0.0f;
    lastHealAmount = 0;
    shakeTimer = 0.0f;
    shakeIntensity = 0.0f;
    camera.offset = { 0.0f, 0.0f };

    StartWave(1);
}

void Game::StartWave(int waveNumber) {
    currentWave = waveNumber;
    waveBannerTimer = 1.8f;
    enemies.clear();

    for (int i = (int)projectiles.size() - 1; i >= 0; i--) {
        if (!projectiles[i].isFromPlayer) {
            projectiles.erase(projectiles.begin() + i);
        }
    }

    if (currentLevel == 1) {
        if (currentWave == 1) {
            enemies.emplace_back(EnemyType::GREEN_SLIME, 740.0f, 590.0f);
            enemies.emplace_back(EnemyType::GREEN_SLIME, 1040.0f, 590.0f);
            enemies.emplace_back(EnemyType::GREEN_SLIME, 620.0f, 320.0f);
            enemies.emplace_back(EnemyType::GREEN_SLIME, 960.0f, 450.0f);
        }
        else if (currentWave == 2) {
            enemies.emplace_back(EnemyType::GREEN_SLIME, 700.0f, 590.0f);
            enemies.emplace_back(EnemyType::GREEN_SLIME, 940.0f, 590.0f);
            enemies.emplace_back(EnemyType::GREEN_SLIME, 1120.0f, 590.0f);
            enemies.emplace_back(EnemyType::GREEN_SLIME, 250.0f, 190.0f);
            enemies.emplace_back(EnemyType::GREEN_SLIME, 620.0f, 320.0f);
        }
        else if (currentWave == 3) {
            enemies.emplace_back(EnemyType::GREEN_SLIME, 740.0f, 590.0f);
            enemies.emplace_back(EnemyType::GREEN_SLIME, 1050.0f, 590.0f);
            enemies.emplace_back(EnemyType::GREEN_SLIME, 620.0f, 320.0f);
            enemies.emplace_back(EnemyType::ARCANE_SPITTER, 960.0f, 180.0f);
        }
    }
    else if (currentLevel == 2) {
        if (currentWave == 1) {
            enemies.emplace_back(EnemyType::GREEN_SLIME, 720.0f, 590.0f);
            enemies.emplace_back(EnemyType::GREEN_SLIME, 950.0f, 590.0f);
            enemies.emplace_back(EnemyType::GREEN_SLIME, 1120.0f, 590.0f);
            enemies.emplace_back(EnemyType::GREEN_SLIME, 620.0f, 320.0f);
            enemies.emplace_back(EnemyType::ARCANE_SPITTER, 960.0f, 440.0f);
            enemies.emplace_back(EnemyType::ARCANE_SPITTER, 950.0f, 180.0f);
        }
        else if (currentWave == 2) {
            enemies.emplace_back(EnemyType::GREEN_SLIME, 750.0f, 590.0f);
            enemies.emplace_back(EnemyType::GREEN_SLIME, 1050.0f, 590.0f);
            enemies.emplace_back(EnemyType::GREEN_SLIME, 250.0f, 450.0f);
            enemies.emplace_back(EnemyType::ARCANE_SPITTER, 960.0f, 440.0f);
            enemies.emplace_back(EnemyType::ARCANE_SPITTER, 950.0f, 180.0f);
            enemies.emplace_back(EnemyType::ARCANE_SPITTER, 620.0f, 320.0f);
        }
        else if (currentWave == 3) {
            enemies.emplace_back(EnemyType::GREEN_SLIME, 780.0f, 590.0f);
            enemies.emplace_back(EnemyType::GREEN_SLIME, 1060.0f, 590.0f);
            enemies.emplace_back(EnemyType::ARCANE_SPITTER, 960.0f, 440.0f);
            enemies.emplace_back(EnemyType::ARCANE_SPITTER, 950.0f, 180.0f);
            enemies.emplace_back(EnemyType::ARCANE_SPITTER, 240.0f, 180.0f);
            enemies.emplace_back(EnemyType::ARCANE_SPITTER, 620.0f, 320.0f);
        }
    }
    else if (currentLevel == 3) {
        enemies.emplace_back(EnemyType::KING_SLIME, 920.0f, 540.0f);
    }
}

void Game::Run() {
    while (!WindowShouldClose() && !shouldQuit) {
        float dt = GetFrameTime();
        if (dt > 0.05f) dt = 0.05f;

        if (IsKeyPressed(KEY_F11)) {
            ToggleFullscreenMode();
        }

        float screenW = (float)GetScreenWidth();
        float screenH = (float)GetScreenHeight();
        float scaleX = screenW / (float)SCREEN_WIDTH;
        float scaleY = screenH / (float)SCREEN_HEIGHT;
        float scale = (scaleX < scaleY) ? scaleX : scaleY;

        float destW = SCREEN_WIDTH * scale;
        float destH = SCREEN_HEIGHT * scale;
        float offsetX = (screenW - destW) * 0.5f;
        float offsetY = (screenH - destH) * 0.5f;

        Vector2 rawMouse = GetMousePosition();
        virtualMouse.x = (rawMouse.x - offsetX) / scale;
        virtualMouse.y = (rawMouse.y - offsetY) / scale;

        UpdateMusic();

        switch (currentState) {
        case GameState::MENU:
            UpdateMenu();
            break;
        case GameState::LEVEL_SELECT:
            UpdateLevelSelect();
            break;
        case GameState::GAMEPLAY:
            UpdateGameplay(dt);
            break;
        case GameState::PAUSED:
            UpdatePaused();
            break;
        case GameState::CREDITS:
            UpdateCredits();
            break;
        case GameState::VICTORY:
        case GameState::GAME_OVER:
            UpdateEndScreen();
            break;
        }

        BeginTextureMode(renderTarget);
        ClearBackground(Palette::BG_DARK);
        DrawBackgroundGrid();

        switch (currentState) {
        case GameState::MENU:
            DrawMenu();
            break;
        case GameState::LEVEL_SELECT:
            DrawLevelSelect();
            break;
        case GameState::GAMEPLAY:
            DrawGameplay();
            break;
        case GameState::PAUSED:
            DrawGameplay();
            DrawPaused();
            break;
        case GameState::CREDITS:
            DrawCredits();
            break;
        case GameState::GAME_OVER:
            DrawGameOver();
            break;
        case GameState::VICTORY:
            DrawVictory();
            break;
        }
        EndTextureMode();

        BeginDrawing();
        ClearBackground(BLACK);
        Rectangle srcRec = { 0.0f, 0.0f, (float)renderTarget.texture.width, -(float)renderTarget.texture.height };
        Rectangle destRec = { offsetX, offsetY, destW, destH };
        DrawTexturePro(renderTarget.texture, srcRec, destRec, { 0.0f, 0.0f }, 0.0f, WHITE);
        EndDrawing();
    }
}

void Game::DrawBackgroundGrid() const {
    if (texBg.id > 0) {
        DrawTexture(texBg, 0, 0, WHITE);
    }
}

void Game::DrawPlatforms() const {
    for (const auto& plat : platforms) {
        if (texPlatform.id > 0) {
            Rectangle src = { 0.0f, 0.0f, (float)texPlatform.width, (float)texPlatform.height };
            DrawTexturePro(texPlatform, src, plat, { 0.0f, 0.0f }, 0.0f, WHITE);
        }
        else {
            DrawRectangleRec(plat, Palette::PLATFORM_FILL);
            DrawRectangleLinesEx(plat, 2.0f, Palette::ARCANE_PURPLE);
            DrawLineEx({ plat.x, plat.y }, { plat.x + plat.width, plat.y }, 3.0f, Palette::ELECTRIC_CYAN);
        }
    }
}

void Game::UpdateMenu() {
    if (btnPlay.Update(virtualMouse)) {
        PlaySfx(sfxClick);
        SyncLevelButtons();
        currentState = GameState::LEVEL_SELECT;
    }
    if (btnCredits.Update(virtualMouse)) {
        PlaySfx(sfxClick);
        isEndingCredits = false;
        btnBackToMenu.SetLabel("BACK TO MENU", Palette::ELECTRIC_CYAN);
        currentState = GameState::CREDITS;
    }
    if (btnExit.Update(virtualMouse)) {
        PlaySfx(sfxClick);
        shouldQuit = true;
    }
    if (btnMenuMuteMusic.Update(virtualMouse)) {
        ToggleMusicMute();
    }
    if (btnMenuMuteSfx.Update(virtualMouse)) {
        ToggleSfxMute();
    }
    if (btnMenuFullscreen.Update(virtualMouse)) {
        ToggleFullscreenMode();
    }
}

void Game::DrawMenu() const {
    if (texLogo.id > 0) {
        Rectangle src = { 0.0f, 0.0f, (float)texLogo.width, (float)texLogo.height };
        Rectangle dest = { SCREEN_WIDTH / 2.0f - 310.0f, 95.0f, 620.0f, 140.0f };
        DrawTexturePro(texLogo, src, dest, { 0.0f, 0.0f }, 0.0f, WHITE);
    }
    else {
        const char* title = "SLIMEBOUND";
        int titleSize = 72;
        int titleW = MeasureText(title, titleSize);
        DrawText(title, (SCREEN_WIDTH - titleW) / 2, 130, titleSize, Palette::ROYAL_GOLD);
    }

    const char* subtitle = "ARCANE NEON SURVIVAL PLATFORMER";
    int subSize = 20;
    int subW = MeasureText(subtitle, subSize);
    DrawText(subtitle, (SCREEN_WIDTH - subW) / 2, 240, subSize, Palette::ELECTRIC_CYAN);

    btnPlay.Draw(texBtnFrame);
    btnCredits.Draw(texBtnFrame);
    btnExit.Draw(texBtnFrame);
    btnMenuMuteMusic.Draw(texBtnFrame);
    btnMenuMuteSfx.Draw(texBtnFrame);
    btnMenuFullscreen.Draw(texBtnFrame);
}

void Game::UpdateLevelSelect() {
    if (btnLevel1.Update(virtualMouse)) {
        PlaySfx(sfxClick);
        StartLevel(1);
        showControlsPopup = true;
        currentState = GameState::GAMEPLAY;
    }
    if (btnLevel2.Update(virtualMouse)) {
        PlaySfx(sfxClick);
        StartLevel(2);
        currentState = GameState::GAMEPLAY;
    }
    if (btnLevel3.Update(virtualMouse)) {
        PlaySfx(sfxClick);
        StartLevel(3);
        currentState = GameState::GAMEPLAY;
    }
    if (btnBackToMenu.Update(virtualMouse) || IsKeyPressed(KEY_ESCAPE)) {
        PlaySfx(sfxClick);
        currentState = GameState::MENU;
    }
}

void Game::DrawLevelSelect() const {
    const char* header = "SELECT STAGE";
    int hSize = 52;
    DrawText(header, (SCREEN_WIDTH - MeasureText(header, hSize)) / 2, 95, hSize, Palette::ROYAL_GOLD);

    Rectangle cards[3] = {
        { 140.0f, 195.0f, 320.0f, 275.0f },
        { 480.0f, 195.0f, 320.0f, 275.0f },
        { 820.0f, 195.0f, 320.0f, 275.0f }
    };
    Color accents[3] = { Palette::SLIME_GREEN, Palette::ARCANE_PURPLE, Palette::ROYAL_GOLD };
    const char* titles[3] = { "LEVEL 1", "LEVEL 2", "LEVEL 3" };
    const char* names[3] = { "SLIME OUTPOST", "ARCANE SANCTUM", "ROYAL THRONE" };
    const char* info1[3] = { "3 Waves", "3 Waves", "1 Boss Wave" };
    const char* info2[3] = { "Green Slime & Spitter", "Spitter Invasion", "King Slime (Enraged)" };
    const char* lockHints[3] = { "", "Clear Level 1 to Unlock", "Clear Level 2 to Unlock" };

    for (int i = 0; i < 3; i++) {
        bool isUnlocked = ((i + 1) <= unlockedLevel);
        Color cardAccent = isUnlocked ? accents[i] : DARKGRAY;
        Color cardBg = isUnlocked ? Fade(Palette::STONE_CARD, 0.94f) : Fade(Palette::BG_DARK, 0.92f);

        DrawRectangleRec(cards[i], cardBg);
        DrawRectangleLinesEx(cards[i], 3.0f, cardAccent);

        int cx = (int)(cards[i].x + cards[i].width * 0.5f);
        DrawText(titles[i], cx - MeasureText(titles[i], 32) / 2, 220, 32, isUnlocked ? accents[i] : GRAY);
        DrawText(names[i], cx - MeasureText(names[i], 20) / 2, 265, 20, isUnlocked ? Palette::TEXT_WHITE : GRAY);

        if (isUnlocked) {
            DrawText(info1[i], cx - MeasureText(info1[i], 18) / 2, 305, 18, Palette::ELECTRIC_CYAN);
            DrawText(info2[i], cx - MeasureText(info2[i], 17) / 2, 332, 17, Fade(Palette::TEXT_WHITE, 0.85f));
        }
        else {
            DrawText("LOCKED", cx - MeasureText("LOCKED", 18) / 2, 305, 18, Palette::CRIMSON_RED);
            DrawText(lockHints[i], cx - MeasureText(lockHints[i], 17) / 2, 332, 17, GRAY);
        }
    }

    btnLevel1.Draw(texBtnFrame);
    btnLevel2.Draw(texBtnFrame);
    btnLevel3.Draw(texBtnFrame);
    btnBackToMenu.Draw(texBtnFrame);
}

void Game::UpdateGameplay(float dt) {
    if (showControlsPopup) {
        if (btnStartStage.Update(virtualMouse) || IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_SPACE)) {
            PlaySfx(sfxClick);
            showControlsPopup = false;
            waveBannerTimer = 1.8f;
        }
        else if (IsKeyPressed(KEY_ESCAPE)) {
            PlaySfx(sfxClick);
            showControlsPopup = false;
            SyncLevelButtons();
            currentState = GameState::LEVEL_SELECT;
        }
        return;
    }

    if (IsKeyPressed(KEY_ESCAPE)) {
        PlaySfx(sfxClick);
        currentState = GameState::PAUSED;
        return;
    }

    if (waveBannerTimer > 0.0f) {
        waveBannerTimer -= dt;
    }

    if (shakeTimer > 0.0f) {
        shakeTimer -= dt;
        camera.offset = {
            (GetRandomValue(-100, 100) / 100.0f) * shakeIntensity,
            (GetRandomValue(-100, 100) / 100.0f) * shakeIntensity
        };
    }
    else {
        shakeIntensity = 0.0f;
        camera.offset = { 0.0f, 0.0f };
    }

    Sound activeJumpSfx = isSfxMuted ? Sound{ 0 } : sfxJump;
    Sound activeShootSfx = isSfxMuted ? Sound{ 0 } : sfxShoot;
    player.Update(dt, platforms, projectiles, activeJumpSfx, activeShootSfx);

    Vector2 playerCenter = player.GetCenter();
    Sound activeEnemyJumpSfx = isSfxMuted ? Sound{ 0 } : sfxEnemyJump;
    Sound activeEnemyShootSfx = isSfxMuted ? Sound{ 0 } : sfxEnemyShoot;
    for (auto& enemy : enemies) {
        enemy.Update(dt, playerCenter, platforms, projectiles, activeEnemyJumpSfx, activeEnemyShootSfx);
    }

    for (auto& proj : projectiles) {
        proj.Update(dt, platforms);
    }

    int hpBefore = player.GetHP();
    HandleCombatCollisions();
    if (player.GetHP() < hpBefore) {
        PlaySfx(sfxHurt);
        TriggerShake(0.20f, 6.5f);
    }

    bool anyKilled = false;
    bool bossKilled = false;
    for (int i = (int)enemies.size() - 1; i >= 0; i--) {
        if (enemies[i].ConsumeJustEnraged()) {
            TriggerShake(0.35f, 8.5f);
        }
        if (!enemies[i].IsActive()) {
            if (enemies[i].GetType() == EnemyType::KING_SLIME) bossKilled = true;
            anyKilled = true;
            enemies.erase(enemies.begin() + i);
        }
    }

    if (bossKilled) {
        PlaySfx(sfxKill);
        TriggerShake(0.45f, 10.0f);
    }
    else if (anyKilled) {
        PlaySfx(sfxKill);
        TriggerShake(0.14f, 4.5f);
    }

    for (int i = (int)projectiles.size() - 1; i >= 0; i--) {
        if (!projectiles[i].active) {
            projectiles.erase(projectiles.begin() + i);
        }
    }

    if (!player.IsAlive()) {
        camera.offset = { 0.0f, 0.0f };
        currentState = GameState::GAME_OVER;
        return;
    }

    if (enemies.empty()) {
        if (currentWave < totalWaves) {
            if (!isWaveIntermission) {
                isWaveIntermission = true;
                intermissionTimer = 2.2f;

                int hpBeforeHeal = player.GetHP();
                player.Heal(1);
                lastHealAmount = player.GetHP() - hpBeforeHeal;
            }
            else {
                intermissionTimer -= dt;
                if (intermissionTimer <= 0.0f) {
                    isWaveIntermission = false;
                    StartWave(currentWave + 1);
                }
            }
        }
        else {
            if (currentLevel == unlockedLevel && unlockedLevel < totalLevels) {
                unlockedLevel++;
                SyncLevelButtons();
            }
            camera.offset = { 0.0f, 0.0f };
            currentState = GameState::VICTORY;
        }
    }
}

void Game::DrawControlsPopup() const {
    DrawRectangle(0, 0, SCREEN_WIDTH, SCREEN_HEIGHT, Fade(BLACK, 0.72f));

    Rectangle panel = { SCREEN_WIDTH / 2.0f - 330.0f, 115.0f, 660.0f, 480.0f };
    DrawRectangleRec(panel, Fade(Palette::STONE_CARD, 0.98f));
    DrawRectangleLinesEx(panel, 3.0f, Palette::ELECTRIC_CYAN);

    const char* title = "STAGE 1 - CONTROLS";
    int titleSize = 40;
    DrawText(title, (SCREEN_WIDTH - MeasureText(title, titleSize)) / 2, 140, titleSize, Palette::ROYAL_GOLD);

    const char* sub = "PANDUAN TOMBOL KONTROL";
    int subSize = 18;
    DrawText(sub, (SCREEN_WIDTH - MeasureText(sub, subSize)) / 2, 188, subSize, Palette::ELECTRIC_CYAN);

    const char* keys[4] = { "[ A ] / [ D ]", "[ W ]", "[ J ]", "[ ESC ]" };
    const char* descs[4] = {
        "Bergerak ke Kiri & Kanan",
        "Melompat ke Platform",
        "Menembakkan Arcane Orb",
        "Pause, Audio & Fullscreen"
    };
    Color keyColors[4] = {
        Palette::ELECTRIC_CYAN,
        Palette::SLIME_GREEN,
        Palette::ARCANE_PURPLE,
        Palette::ROYAL_GOLD
    };

    float startY = 230.0f;
    float rowH = 54.0f;
    for (int i = 0; i < 4; i++) {
        float y = startY + i * (rowH + 10.0f);
        Rectangle badge = { panel.x + 48.0f, y, 175.0f, rowH };
        DrawRectangleRec(badge, Palette::BG_DARK);
        DrawRectangleLinesEx(badge, 2.0f, keyColors[i]);

        int kw = MeasureText(keys[i], 20);
        DrawText(keys[i], (int)(badge.x + (badge.width - kw) * 0.5f), (int)(y + 17.0f), 20, keyColors[i]);
        DrawText(descs[i], (int)(badge.x + badge.width + 28.0f), (int)(y + 16.0f), 22, Palette::TEXT_WHITE);
    }

    btnStartStage.Draw(texBtnFrame);
}

void Game::UpdatePaused() {
    if (btnResume.Update(virtualMouse) || IsKeyPressed(KEY_ESCAPE)) {
        PlaySfx(sfxClick);
        currentState = GameState::GAMEPLAY;
        return;
    }
    if (btnPauseLevelSelect.Update(virtualMouse)) {
        PlaySfx(sfxClick);
        camera.offset = { 0.0f, 0.0f };
        SyncLevelButtons();
        currentState = GameState::LEVEL_SELECT;
        return;
    }
    if (btnPauseMainMenu.Update(virtualMouse)) {
        PlaySfx(sfxClick);
        camera.offset = { 0.0f, 0.0f };
        currentState = GameState::MENU;
        return;
    }
    if (btnPauseMuteMusic.Update(virtualMouse)) {
        ToggleMusicMute();
    }
    if (btnPauseMuteSfx.Update(virtualMouse)) {
        ToggleSfxMute();
    }
    if (btnPauseFullscreen.Update(virtualMouse)) {
        ToggleFullscreenMode();
    }
}

void Game::DrawPaused() const {
    DrawRectangle(0, 0, SCREEN_WIDTH, SCREEN_HEIGHT, Fade(BLACK, 0.65f));

    Rectangle panel = { SCREEN_WIDTH / 2.0f - 360.0f, 115.0f, 720.0f, 470.0f };
    DrawRectangleRec(panel, Fade(Palette::STONE_CARD, 0.97f));
    DrawRectangleLinesEx(panel, 3.0f, Palette::ELECTRIC_CYAN);

    const char* title = "PAUSED";
    int titleSize = 54;
    DrawText(title, (SCREEN_WIDTH - MeasureText(title, titleSize)) / 2, 142, titleSize, Palette::ROYAL_GOLD);

    btnResume.Draw(texBtnFrame);
    btnPauseLevelSelect.Draw(texBtnFrame);
    btnPauseMainMenu.Draw(texBtnFrame);
    btnPauseMuteMusic.Draw(texBtnFrame);
    btnPauseMuteSfx.Draw(texBtnFrame);
    btnPauseFullscreen.Draw(texBtnFrame);

    const char* hint = "[ESC] Lanjutkan Permainan   |   [F11] Fullscreen";
    int hintSize = 18;
    DrawText(hint, (SCREEN_WIDTH - MeasureText(hint, hintSize)) / 2, 512, hintSize, Fade(Palette::TEXT_WHITE, 0.8f));
}

void Game::HandleCombatCollisions() {
    Rectangle playerBounds = player.GetBounds();

    for (auto& proj : projectiles) {
        if (!proj.active) continue;

        if (proj.isFromPlayer) {
            for (auto& enemy : enemies) {
                if (enemy.IsActive() && CheckCollisionCircleRec(proj.position, proj.radius, enemy.GetBounds())) {
                    enemy.TakeDamage(1);
                    proj.active = false;
                    PlaySfx(sfxHit);
                    break;
                }
            }
        }
        else {
            if (CheckCollisionCircleRec(proj.position, proj.radius, playerBounds)) {
                player.TakeDamage(1);
                proj.active = false;
            }
        }
    }

    for (const auto& enemy : enemies) {
        if (enemy.IsActive() && CheckCollisionRecs(playerBounds, enemy.GetBounds())) {
            player.TakeDamage(1);
        }
    }
}

void Game::DrawHUD() const {
    Rectangle hpPanel = { 20.0f, 16.0f, 275.0f, 64.0f };
    DrawRectangleRec(hpPanel, Fade(Palette::STONE_CARD, 0.9f));
    DrawRectangleLinesEx(hpPanel, 2.0f, Palette::ELECTRIC_CYAN);

    DrawText(TextFormat("KNIGHT HP  %d/%d", player.GetHP(), player.GetMaxHP()), 34, 24, 18, Palette::TEXT_WHITE);

    int maxHp = player.GetMaxHP();
    int curHp = player.GetHP();
    float segW = 42.0f;
    float segH = 16.0f;
    float startX = 34.0f;
    float startY = 50.0f;
    for (int i = 0; i < maxHp; i++) {
        Rectangle segRect = { startX + i * (segW + 6.0f), startY, segW, segH };
        if (i < curHp) {
            DrawRectangleRec(segRect, Palette::CRIMSON_RED);
            DrawRectangleLinesEx(segRect, 1.5f, Palette::ROYAL_GOLD);
        }
        else {
            DrawRectangleRec(segRect, Palette::BG_DARK);
            DrawRectangleLinesEx(segRect, 1.5f, GRAY);
        }
    }

    Rectangle wavePanel = { SCREEN_WIDTH / 2.0f - 210.0f, 16.0f, 420.0f, 64.0f };
    DrawRectangleRec(wavePanel, Fade(Palette::STONE_CARD, 0.9f));
    DrawRectangleLinesEx(wavePanel, 2.0f, Palette::ROYAL_GOLD);

    const char* waveHeader = TextFormat("LEVEL %d  |  WAVE %d / %d", currentLevel, currentWave, totalWaves);
    int whW = MeasureText(waveHeader, 24);
    DrawText(waveHeader, (SCREEN_WIDTH - whW) / 2, 36, 24, Palette::ROYAL_GOLD);

    Rectangle ctrlPanel = { SCREEN_WIDTH - 345.0f, 16.0f, 325.0f, 64.0f };
    DrawRectangleRec(ctrlPanel, Fade(Palette::STONE_CARD, 0.9f));
    DrawRectangleLinesEx(ctrlPanel, 2.0f, Palette::ARCANE_PURPLE);

    const char* ctrlLine1 = "[A/D] Gerak   |   [W] Lompat";
    const char* ctrlLine2 = "[J] Tembak    |   [ESC] Pause";
    int c1X = (int)(ctrlPanel.x + (ctrlPanel.width - MeasureText(ctrlLine1, 16)) * 0.5f);
    int c2X = (int)(ctrlPanel.x + (ctrlPanel.width - MeasureText(ctrlLine2, 16)) * 0.5f);
    DrawText(ctrlLine1, c1X, 24, 16, Palette::TEXT_WHITE);
    DrawText(ctrlLine2, c2X, 48, 16, Palette::ELECTRIC_CYAN);

    if (currentLevel == 3) {
        for (const auto& enemy : enemies) {
            if (enemy.IsActive() && enemy.GetType() == EnemyType::KING_SLIME) {
                float barPanelW = 660.0f;
                float barPanelH = 28.0f;
                float barPanelX = (SCREEN_WIDTH - barPanelW) * 0.5f;
                float barPanelY = 92.0f;
                Color borderCol = enemy.IsEnraged() ? Palette::CRIMSON_RED : Palette::ROYAL_GOLD;

                DrawRectangleRec({ barPanelX, barPanelY, barPanelW, barPanelH }, Fade(Palette::STONE_CARD, 0.94f));
                DrawRectangleLinesEx({ barPanelX, barPanelY, barPanelW, barPanelH }, 2.5f, borderCol);

                float innerX = barPanelX + 14.0f;
                float innerY = barPanelY + 7.0f;
                float innerW = barPanelW - 28.0f;
                float innerH = 14.0f;
                float hpRatio = (float)enemy.GetHP() / (float)enemy.GetMaxHP();

                DrawRectangleRec({ innerX, innerY, innerW, innerH }, Palette::BG_DARK);
                DrawRectangleRec({ innerX, innerY, innerW * hpRatio, innerH }, Palette::CRIMSON_RED);
                DrawRectangleLinesEx({ innerX, innerY, innerW, innerH }, 1.0f, Palette::ARCANE_PURPLE);

                if (enemy.IsEnraged()) {
                    const char* enragedTag = "ENRAGED!";
                    DrawText(enragedTag, (SCREEN_WIDTH - MeasureText(enragedTag, 18)) / 2, (int)barPanelY + 34, 18, Palette::CRIMSON_RED);
                }
                break;
            }
        }
    }

    if (!showControlsPopup && waveBannerTimer > 0.0f && !isWaveIntermission) {
        const char* bannerText = (currentLevel == 3)
            ? "FINAL BOSS: KING SLIME"
            : TextFormat("LEVEL %d - WAVE %d", currentLevel, currentWave);
        int bSize = 36;
        int bW = MeasureText(bannerText, bSize);
        int bX = (SCREEN_WIDTH - bW) / 2;
        int bY = 175;

        DrawRectangleRec({ (float)bX - 24.0f, (float)bY - 10.0f, (float)bW + 48.0f, 54.0f }, Fade(Palette::BG_DARK, 0.85f));
        DrawRectangleLinesEx({ (float)bX - 24.0f, (float)bY - 10.0f, (float)bW + 48.0f, 54.0f }, 2.0f, Palette::ELECTRIC_CYAN);
        DrawText(bannerText, bX, bY, bSize, Palette::ROYAL_GOLD);
    }

    if (isWaveIntermission) {
        Rectangle box = { SCREEN_WIDTH / 2.0f - 280.0f, 220.0f, 560.0f, 150.0f };
        DrawRectangleRec(box, Fade(Palette::STONE_CARD, 0.94f));
        DrawRectangleLinesEx(box, 3.0f, Palette::SLIME_GREEN);

        const char* clearMsg = TextFormat("WAVE %d CLEARED!", currentWave);
        DrawText(clearMsg, (SCREEN_WIDTH - MeasureText(clearMsg, 34)) / 2, 240, 34, Palette::ROYAL_GOLD);

        const char* healMsg = (lastHealAmount > 0)
            ? TextFormat("+%d HP RESTORED!", lastHealAmount)
            : "HP ALREADY FULL!";
        Color healCol = (lastHealAmount > 0) ? Palette::SLIME_GREEN : Palette::ELECTRIC_CYAN;
        DrawText(healMsg, (SCREEN_WIDTH - MeasureText(healMsg, 24)) / 2, 286, 24, healCol);

        const char* nextMsg = TextFormat("PREPARE FOR WAVE %d...", currentWave + 1);
        DrawText(nextMsg, (SCREEN_WIDTH - MeasureText(nextMsg, 20)) / 2, 326, 20, Palette::TEXT_WHITE);
    }
}

void Game::DrawGameplay() const {
    BeginMode2D(camera);

    DrawPlatforms();

    for (const auto& enemy : enemies) {
        enemy.Draw(texGreenSlime, texSpitter, texKingSlime, texKingSlimeEnraged);
    }

    player.Draw(texKnight);

    for (const auto& proj : projectiles) {
        proj.Draw(texProjOrb);
    }

    EndMode2D();

    DrawHUD();

    if (showControlsPopup) {
        DrawControlsPopup();
    }
}

void Game::UpdateEndScreen() {
    if (currentState == GameState::VICTORY) {
        if (currentLevel < totalLevels) {
            if (btnNextLevel.Update(virtualMouse)) {
                PlaySfx(sfxClick);
                StartLevel(currentLevel + 1);
                currentState = GameState::GAMEPLAY;
                return;
            }
            if (btnEndToMenu.Update(virtualMouse) || IsKeyPressed(KEY_ESCAPE)) {
                PlaySfx(sfxClick);
                SyncLevelButtons();
                currentState = GameState::LEVEL_SELECT;
                return;
            }
        }
        else {
            if (btnViewCredits.Update(virtualMouse) || IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_SPACE)) {
                PlaySfx(sfxClick);
                isEndingCredits = true;
                btnBackToMenu.SetLabel("MAIN MENU", Palette::ROYAL_GOLD);
                currentState = GameState::CREDITS;
                return;
            }
            if (btnVictoryPlayAgain.Update(virtualMouse)) {
                PlaySfx(sfxClick);
                StartLevel(currentLevel);
                currentState = GameState::GAMEPLAY;
                return;
            }
        }
    }
    else {
        if (btnPlayAgain.Update(virtualMouse)) {
            PlaySfx(sfxClick);
            StartLevel(currentLevel);
            currentState = GameState::GAMEPLAY;
            return;
        }
        if (btnEndToMenu.Update(virtualMouse) || IsKeyPressed(KEY_ESCAPE)) {
            PlaySfx(sfxClick);
            SyncLevelButtons();
            currentState = GameState::LEVEL_SELECT;
            return;
        }
    }
}

void Game::DrawVictory() const {
    Rectangle panel = { SCREEN_WIDTH / 2.0f - 450.0f, 145.0f, 900.0f, 385.0f };
    DrawRectangleRec(panel, Fade(Palette::STONE_CARD, 0.95f));
    DrawRectangleLinesEx(panel, 3.0f, Palette::ROYAL_GOLD);

    if (currentLevel < totalLevels) {
        const char* title = TextFormat("LEVEL %d CLEARED!", currentLevel);
        int titleSize = 64;
        int titleW = MeasureText(title, titleSize);
        DrawText(title, (SCREEN_WIDTH - titleW) / 2 + 4, 194, titleSize, Palette::ARCANE_PURPLE);
        DrawText(title, (SCREEN_WIDTH - titleW) / 2, 190, titleSize, Palette::ROYAL_GOLD);

        const char* sub = TextFormat("STAGE %d TELAH TERBUKA! LANJUT KE LEVEL BERIKUTNYA?", currentLevel + 1);
        int subSize = 18;
        DrawText(sub, (SCREEN_WIDTH - MeasureText(sub, subSize)) / 2, 305, subSize, Palette::ELECTRIC_CYAN);

        btnNextLevel.Draw(texBtnFrame);
        btnEndToMenu.Draw(texBtnFrame);
    }
    else {
        const char* title = "GAME COMPLETED!";
        int titleSize = 60;
        int titleW = MeasureText(title, titleSize);
        DrawText(title, (SCREEN_WIDTH - titleW) / 2 + 4, 184, titleSize, Palette::ARCANE_PURPLE);
        DrawText(title, (SCREEN_WIDTH - titleW) / 2, 180, titleSize, Palette::ROYAL_GOLD);

        const char* sub1 = "SELAMAT! KAMU TELAH MENYELESAIKAN GAME SLIMEBOUND!";
        int sub1Size = 20;
        DrawText(sub1, (SCREEN_WIDTH - MeasureText(sub1, sub1Size)) / 2, 275, sub1Size, Palette::SLIME_GREEN);

        const char* sub2 = "KING SLIME TELAH DIKALAHKAN & DUNGEON KEMBALI AMAN";
        int sub2Size = 18;
        DrawText(sub2, (SCREEN_WIDTH - MeasureText(sub2, sub2Size)) / 2, 315, sub2Size, Palette::ELECTRIC_CYAN);

        btnViewCredits.Draw(texBtnFrame);
        btnVictoryPlayAgain.Draw(texBtnFrame);
    }
}

void Game::DrawGameOver() const {
    Rectangle panel = { SCREEN_WIDTH / 2.0f - 420.0f, 150.0f, 840.0f, 380.0f };
    DrawRectangleRec(panel, Fade(Palette::STONE_CARD, 0.95f));
    DrawRectangleLinesEx(panel, 3.0f, Palette::CRIMSON_RED);

    const char* title = "GAME OVER";
    int titleSize = 68;
    int titleW = MeasureText(title, titleSize);
    DrawText(title, (SCREEN_WIDTH - titleW) / 2, 195, titleSize, Palette::CRIMSON_RED);

    const char* sub = TextFormat("Tumbang pada Level %d - Wave %d / %d", currentLevel, currentWave, totalWaves);
    int subSize = 24;
    DrawText(sub, (SCREEN_WIDTH - MeasureText(sub, subSize)) / 2, 295, subSize, Palette::TEXT_WHITE);

    btnPlayAgain.Draw(texBtnFrame);
    btnEndToMenu.Draw(texBtnFrame);
}

void Game::UpdateCredits() {
    if (btnBackToMenu.Update(virtualMouse) || IsKeyPressed(KEY_ESCAPE)) {
        PlaySfx(sfxClick);
        isEndingCredits = false;
        btnBackToMenu.SetLabel("BACK TO MENU", Palette::ELECTRIC_CYAN);
        currentState = GameState::MENU;
    }
}

void Game::DrawCredits() const {
    Rectangle panel = { SCREEN_WIDTH / 2.0f - 360, 100, 720, 440 };
    DrawRectangleRec(panel, Palette::STONE_CARD);
    DrawRectangleLinesEx(panel, 3.0f, isEndingCredits ? Palette::ROYAL_GOLD : Palette::ARCANE_PURPLE);

    int headerY = 145;
    int startY = 275;

    if (isEndingCredits) {
        const char* thanks = "THANK YOU FOR PLAYING SLIMEBOUND!";
        int tSize = 22;
        DrawText(thanks, (SCREEN_WIDTH - MeasureText(thanks, tSize)) / 2, 132, tSize, Palette::SLIME_GREEN);
        headerY = 180;
        startY = 285;
    }

    const char* header = "CREDITS";
    int hSize = 40;
    DrawText(header, (SCREEN_WIDTH - MeasureText(header, hSize)) / 2, headerY, hSize, Palette::ROYAL_GOLD);

    const char* members[] = {
        "Ketua Tim    : M. Farhan Zaky - 245150207111041",
        "Anggota Tim  : Gregory Daniello - 245150207111064"
    };

    int memberCount = sizeof(members) / sizeof(members[0]);
    for (int i = 0; i < memberCount; i++) {
        int mW = MeasureText(members[i], 24);
        DrawText(members[i], (SCREEN_WIDTH - mW) / 2, startY + (i * 65), 24, Palette::TEXT_WHITE);
    }

    btnBackToMenu.Draw(texBtnFrame);
}