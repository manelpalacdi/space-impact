#pragma once

#include "Enemy.h"
#include "IShooter.h"

class Boss1 : public Enemy, IShooter
{
private:
public:
	Boss1(Vector2 pos);
	~Boss1() override;
	
	void Update() override;
	void TakeDamage(float dmg) override;

	void Draw() override;

	Projectile Shoot();
};
