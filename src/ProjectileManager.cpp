#include "Projectile.h"
#include <vector>
#include "ProjectileManager.h"
#include "EnemyManager.h"
#include "GlobalVariables.h"
#include "Player.h"
#include "ScoreManager.h"
#include <iostream>

ProjectileManager ProjectileManager::instance;
std::vector<Projectile> ProjectileManager::projectiles;

ProjectileManager::ProjectileManager() {}

ProjectileManager& ProjectileManager::Instance()
{
	return instance;
}

void ProjectileManager::AddProjectile(Projectile& p)
{
	projectiles.push_back(p);
}

void ProjectileManager::RemoveProjectile(Projectile& p)
{
	auto it = std::remove_if(projectiles.begin(), projectiles.end(),
		[p](const Projectile& projectile)
		{
			return &p == &projectile;
		});

	projectiles.erase(it, projectiles.end());
}

const std::vector<Projectile>& ProjectileManager::GetProjectileList()
{
	return projectiles;
}

void ProjectileManager::UpdateProjectiles()
{
	for (auto it = projectiles.begin(); it != projectiles.end(); ) {

		// We eliminate the projectiles that are no longer on screen
		if (it->GetRect().x < X_MARGIN || it->GetRect().x > SCREEN_WIDTH - X_MARGIN)
		{
			it = projectiles.erase(it);
		}
		else
		{
			it->Update();
			++it;
		}
	}
}

void ProjectileManager::CheckPlayerCollision(Player& player)
{
	for (auto it = projectiles.begin(); it != projectiles.end(); )
	{
		bool erased = false;

		if (it->IsFromEnemy())
		{
			if (CheckCollisionRecs(it->GetRect(), Rectangle{ player.GetPosition().x, player.GetPosition().y, (float)player.GetTexture().width, (float)player.GetTexture().height }))
			{
				// Remove projectile from vector
				it = projectiles.erase(it);
				erased = true;

				// Damage player
				player.SetHealth(player.GetHealth() - 1.0f);
			}
		}

		if (!erased)
		{
			++it;
		}
	}
}

void ProjectileManager::CheckEnemyCollision()
{
	for (auto it = projectiles.begin(); it != projectiles.end(); )
	{
		bool erased = false;

		if (!it->IsFromEnemy())
		{
			for (auto& e : EnemyManager::Instance().GetEnemyList())
			{
				if (CheckCollisionRecs(it->GetRect(), Rectangle{ e->GetPosition().x, e->GetPosition().y, (float)e->GetTexture().width, (float)e->GetTexture().height }))
				{
					// Remove projectile from vector
					it = projectiles.erase(it);
					erased = true;

					// Damage enemy
					e->TakeDamage(1.0f);
					if (e->GetHealth() <= 0.0f)
					{
						ScoreManager::Instance().AddScore(e->GetDefeatScore());
						EnemyManager::Instance().RemoveEnemy(e.get());
					}
					break;
				}
			}
		}

		if (!erased)
		{
			++it;
		}
	}
}

void ProjectileManager::Reset()
{
	projectiles.clear();
}

