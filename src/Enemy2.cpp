#include "Enemy2.h"
#include "GlobalVariables.h"
#include "AudioManager.h"

Enemy2::Enemy2(Vector2 pos = { 0.0f, 0.0f })
{
	texture = LoadTexture("resources/Game/Enemy2.png");

	position = pos;
	health = 2.0f;
	defeatScore = 50;
}

Enemy2::~Enemy2()
{
	if (IsWindowReady())
	{
		UnloadTexture(texture);
	}
}

void Enemy2::Update()
{
	position.x -= GetFrameTime() * 150.f;
}

void Enemy2::TakeDamage(float dmg)
{
	SetHealth(health - dmg);

	if (health <= 0.0f)
	{
		AudioManager::Instance().PlaySFX(SoundType::EnemyImpact);
	}
}

void Enemy2::Draw()
{
	if (position.x < X_MARGIN || position.x > SCREEN_WIDTH - X_MARGIN)
	{
		return;
	}

	DrawTextureV(texture, position, WHITE);
}

Projectile Enemy2::Shoot()
{
	Vector2 origin = { position.x, position.y + texture.height / 2.0f };
	Vector2 dir = { -1.0f, 0.0f };
	return Projectile(origin, dir, 500.0f, true);
}