#include <vector>
#include "EnemyManager.h"
#include "Enemy.h"
#include "Enemy1.h"
#include "Enemy2.h"
#include "Enemy3.h"
#include "Boss1.h"
#include "GlobalVariables.h"
#include <memory>

EnemyManager EnemyManager::instance;
std::vector<std::unique_ptr<Enemy>> EnemyManager::enemies;

EnemyManager::EnemyManager() {}

EnemyManager& EnemyManager::Instance()
{
	return instance;
}

void EnemyManager::AddEnemy(Vector2& spawnPosition, EnemyType enemyType)
{
	switch (enemyType)
	{
	case ENEMY1:
		enemies.push_back(std::make_unique<Enemy1>(spawnPosition));
		break;
	case ENEMY2:
		enemies.push_back(std::make_unique<Enemy2>(spawnPosition));
		break;
	case ENEMY3:
		enemies.push_back(std::make_unique<Enemy3>(spawnPosition));
		break;
	case BOSS1:
		enemies.push_back(std::make_unique<Boss1>(spawnPosition));
		break;
	default:
		break;
	}
}

void EnemyManager::RemoveEnemy(Enemy* enemy)
{
	auto it = std::remove_if(enemies.begin(), enemies.end(),
		[enemy](const std::unique_ptr<Enemy>& e)
		{
			return e.get() == enemy;
		});

	enemies.erase(it, enemies.end());
}

void EnemyManager::UpdateEnemies()
{
	for (auto it = enemies.begin(); it != enemies.end(); ) {

		// We eliminate the enemies that are no longer on screen
		if (it->get()->GetPosition().x < X_MARGIN || it->get()->GetPosition().x > SCREEN_WIDTH - X_MARGIN)
		{
			it = enemies.erase(it);
		}
		else
		{
			it->get()->Update();
			++it;
		}
	}
}

void EnemyManager::Reset()
{
	enemies.clear();
}

const std::vector<std::unique_ptr<Enemy>>& EnemyManager::GetEnemyList()
{
	return enemies;
}
