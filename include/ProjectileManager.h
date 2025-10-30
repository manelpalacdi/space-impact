#pragma once

#include "Projectile.h"
#include "Player.h"
#include <vector>

class ProjectileManager
{
private:
	ProjectileManager();
	static ProjectileManager instance;
	static std::vector<Projectile> projectiles;
public:
	ProjectileManager(const ProjectileManager&) = delete;

	static ProjectileManager& Instance();

	static void AddProjectile(Projectile& p);
	static void RemoveProjectile(Projectile& p);
	static const std::vector<Projectile>& GetProjectileList();

	static void UpdateProjectiles();
	static void CheckPlayerCollision(Player& player);
	static void CheckEnemyCollision();
	static void Reset();
};