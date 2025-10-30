#pragma once

#include "raylib.h"
#include "GlobalVariables.h"

class Projectile
{
private:
	static constexpr float SIZE_X = SCREEN_WIDTH * 0.015f;
	static constexpr float SIZE_Y = SCREEN_HEIGHT * 0.01f;

	Vector2 pos;
	Vector2 dir;
	float speed;
	bool isFromEnemy;

public:
	Projectile(Vector2 position, Vector2 direction, float projectileSpeed, bool fromEnemy);

	void Update();
	void Draw() const;

	bool CheckCollision(Rectangle other);
	Rectangle GetRect();
	bool IsFromEnemy();
};