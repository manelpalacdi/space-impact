#include "raylib.h"
#include "Projectile.h"
#include "GlobalVariables.h"

Projectile::Projectile(Vector2 position, Vector2 direction, float projectileSpeed, bool fromEnemy)
{
	pos = position;
	dir = direction;
	speed = projectileSpeed;
	isFromEnemy = fromEnemy;
}

void Projectile::Update()
{
	pos = { pos.x + dir.x * speed * GetFrameTime(), pos.y + dir.y * speed * GetFrameTime() };
}

bool Projectile::CheckCollision(Rectangle other)
{
	Rectangle projectile_rect = { pos.x, pos.y, SIZE_X, SIZE_Y };
	return CheckCollisionRecs(projectile_rect, other);
}

Rectangle Projectile::GetRect()
{
	Rectangle rect = { pos.x, pos.y, SIZE_X, SIZE_Y };
	return rect;
}

void Projectile::Draw() const
{
	if (pos.x < X_MARGIN || pos.x > SCREEN_WIDTH - X_MARGIN)
	{
		return;
	}

	DrawRectangle((int)pos.x, (int)pos.y, (int)SIZE_X, (int)SIZE_Y, GREENLIGHT);
}

bool Projectile::IsFromEnemy()
{
	return isFromEnemy;
}
