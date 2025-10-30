#pragma once
#include "Enemy.h"
#include "IShooter.h"

class Enemy2 : public Enemy, IShooter
{
private:
public:
	Enemy2(Vector2 pos);
	~Enemy2() override;

	void Update() override;
	void TakeDamage(float dmg) override;
	void Draw() override;

	Projectile Shoot() override;
};