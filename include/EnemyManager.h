#pragma once

#include <vector>
#include <memory>
#include "Enemy.h"
#include "GlobalVariables.h"

class EnemyManager
{
private:
	EnemyManager();
	static EnemyManager instance;
	static std::vector<std::unique_ptr<Enemy>> enemies;
public:
	EnemyManager(const EnemyManager&) = delete;

	static EnemyManager& Instance();

	static void AddEnemy(Vector2& spawnPosition, EnemyType enemyType);
	static void RemoveEnemy(Enemy* enemy);
	static const std::vector<std::unique_ptr<Enemy>>& GetEnemyList();

	static void UpdateEnemies();
	static void Reset();

};
