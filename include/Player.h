#pragma once

#include "raylib.h"
#include "IShooter.h"

class Player : public IShooter
{
private:
	Texture2D texture;
	Vector2 position;
	float health;

public:
	Player();
	~Player();

	const Vector2& GetPosition() const;
	void SetPosition(Vector2& newPos);
	float GetHealth() const;
	void SetHealth(float newHealth);
	const Texture2D& GetTexture() const;

	void Update();
	void Draw();

	void CheckCollision();

	Projectile Shoot();
};
