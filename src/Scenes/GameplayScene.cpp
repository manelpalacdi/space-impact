#include "GameplayScene.h"
#include "Player.h"
#include "GlobalVariables.h"
#include "GlobalFunctions.h"
#include "EnemyManager.h"
#include "ProjectileManager.h"
#include "SceneManager.h"
#include "ScoreManager.h"
#include "AudioManager.h"
#include <string>

GameplayScene::GameplayScene()
{
	landscapeTexture = LoadTexture("resources/Game/Landscape.png");
	livesTexture = LoadTexture("resources/Game/LivesIcon.png");
}

GameplayScene::~GameplayScene()
{
	if (isActive && IsWindowReady())
	{
		UnloadTexture(landscapeTexture);
		UnloadTexture(livesTexture);
	}
}

void GameplayScene::EnterScene()
{
	isActive = true;

	// Player
	Vector2 spawnPoint = { SCREEN_WIDTH * 0.1f, SCREEN_HEIGHT / 2.0f };
	player.SetPosition(spawnPoint);

	// Audio
	AudioManager::Instance().PlaySFX(SoundType::StartGame);
}

void GameplayScene::UpdateScene(float deltaTime)
{
	if (!isActive)
	{
		return;
	}

	// Player updating
	player.Update();

	// Update projectiles
	ProjectileManager::Instance().UpdateProjectiles();

	// Check projectile collisions
	ProjectileManager::Instance().CheckEnemyCollision();
	ProjectileManager::Instance().CheckPlayerCollision(player);

	// Enemy spawning
	static float elapsedTimeEnemySpawn = 0.0f;
	static float spawnInterval = 0.5f;
	static int enemyCounter = 0;

	elapsedTimeEnemySpawn += deltaTime;

	if (elapsedTimeEnemySpawn > spawnInterval)
	{
		if (enemyCounter < 5)
		{
			EnemyManager::Instance().AddEnemy(Vector2{ SCREEN_WIDTH - X_MARGIN , (float)GetRandomValue((int)Y_MARGIN, (int)(0.9f * (SCREEN_HEIGHT - Y_MARGIN))) }, ENEMY1);
			enemyCounter += 1;
		}
		else if (enemyCounter < 9)
		{
			EnemyManager::Instance().AddEnemy(Vector2{ SCREEN_WIDTH - X_MARGIN , (float)GetRandomValue((int)Y_MARGIN, (int)(0.9f * (SCREEN_HEIGHT - Y_MARGIN))) }, ENEMY2);
			enemyCounter += 1;
		}
		else if (enemyCounter < 13)
		{
			EnemyManager::Instance().AddEnemy(Vector2{ SCREEN_WIDTH - X_MARGIN , (float)GetRandomValue((int)Y_MARGIN, (int)(0.9f * (SCREEN_HEIGHT - Y_MARGIN))) }, ENEMY3);
			enemyCounter += 1;
		}
		else if (enemyCounter > 12 && EnemyManager::Instance().GetEnemyList().size() == 0)
		{
			EnemyManager::Instance().AddEnemy(Vector2{ SCREEN_WIDTH - X_MARGIN , SCREEN_HEIGHT / 2.0f }, BOSS1);
			enemyCounter += 1;
		}
		spawnInterval = (float)GetRandomValue(2, 5);
		elapsedTimeEnemySpawn = 0.0f;
	}

	// Enemy updating
	EnemyManager::Instance().UpdateEnemies();

	// Check exit condition
	if (player.GetHealth() <= 0.0f || (enemyCounter > 13 && EnemyManager::Instance().GetEnemyList().size() == 0))
	{
		elapsedTimeEnemySpawn = 0;
		enemyCounter = 0;
		ExitScene();
	}
}


void GameplayScene::ExitScene()
{
	if (!isActive)
	{
		return;
	}

	UnloadTexture(landscapeTexture);
	UnloadTexture(livesTexture);

	EnemyManager::Instance().Reset();
	ProjectileManager::Instance().Reset();
	ScoreManager::Instance().SetTotalScore(0);

	isActive = false;

	SceneManager::Instance().SetCurrentScene(SceneType::Ending);
}

void GameplayScene::DrawScene()
{
	if (!isActive)
	{
		return;
	}

	// Landscape
	Rectangle srcLandscapeRec = { 0.0f, 0.0f, (float)landscapeTexture.width, (float)landscapeTexture.height };
	Rectangle dstLandscapeRec = { X_MARGIN, Y_MARGIN, SCREEN_WIDTH - X_MARGIN * 2.0f, SCREEN_HEIGHT - Y_MARGIN * 2.0f };

	DrawTexturePro(landscapeTexture, srcLandscapeRec, dstLandscapeRec, { 0.0f, 0.0f }, 0.0f, WHITE);

	// Player
	player.Draw();

	// Projectiles
	for (auto& p : ProjectileManager::Instance().GetProjectileList())
	{
		p.Draw();
	}

	// Enemies
	for (auto& e : EnemyManager::Instance().GetEnemyList())
	{
		e->Draw();
	}

	// Lives
	for (float i = 0.0f; player.GetHealth() - i > 0.0f; i += 1.0f)
	{
		DrawTextureV(livesTexture, Vector2{ X_MARGIN + SCREEN_WIDTH * 0.05f + i * 100.0f,Y_MARGIN + SCREEN_HEIGHT * 0.05f }, WHITE);
	}

	// Score
	float aspectRatio = (float)SCREEN_WIDTH / SCREEN_HEIGHT;
	DrawText("Score:", (int)(X_MARGIN + SCREEN_WIDTH * 0.5f), (int)(Y_MARGIN + SCREEN_HEIGHT * 0.05f), (int)(aspectRatio * 32), WHITE);
	DrawText(std::to_string(ScoreManager::Instance().GetTotalScore()).c_str(), (int)(X_MARGIN + SCREEN_WIDTH * 0.65f), (int)(Y_MARGIN + SCREEN_HEIGHT * 0.05f), (int)(aspectRatio * 32), WHITE);

}
