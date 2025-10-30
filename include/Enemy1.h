#pragma once
#include "Enemy.h"
#include "IShooter.h"

class Enemy1 : public Enemy, IShooter
{
private:
public:
	Enemy1(Vector2 pos);
	~Enemy1() override;

	void Update() override;
	void TakeDamage(float dmg) override;
	void Draw() override;

	Projectile Shoot() override;
};