#pragma once
#include "Enemy.h"
#include "IShooter.h"

class Enemy3 : public Enemy, IShooter
{
private:
public:
	Enemy3(Vector2 pos);
	~Enemy3() override;

	void Update() override;
	void TakeDamage(float dmg) override;
	void Draw() override;

	Projectile Shoot() override;
};
