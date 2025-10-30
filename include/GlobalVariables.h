#pragma once

#include "raylib.h"
#include <string>

typedef enum SceneType { Logo, Title, Gameplay, Options, Ending } SceneType;
typedef enum EnemyType { ENEMY1, ENEMY2, ENEMY3, BOSS1 } EnemyType;
typedef enum SoundType { StartGame, Shoot, PlayerImpact, EnemyImpact, BossImpact } SoundType;

const int SCREEN_WIDTH = 1280;
const int SCREEN_HEIGHT = 800;

const float X_MARGIN = SCREEN_WIDTH * 0.1f;
const float Y_MARGIN = SCREEN_HEIGHT * 0.1f;

#define GREENLIGHT CLITERAL(Color){ 170, 214, 156, 255 }     