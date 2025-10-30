#include "Enemy3.h"
#include "GlobalVariables.h"
#include "AudioManager.h"

Enemy3::Enemy3(Vector2 pos = { 0.0f, 0.0f })
{
	texture = LoadTexture("resources/Game/Enemy3.png");

	position = pos;
	health = 3.0f;
	defeatScore = 60;
}

Enemy3::~Enemy3()
{
	if (IsWindowReady())
	{
		UnloadTexture(texture);
	}
}

void Enemy3::Update()
{
	position.x -= GetFrameTime() * 150.f;
}

void Enemy3::TakeDamage(float dmg)
{
	SetHealth(health - dmg);

	if (health <= 0.0f)
	{
		AudioManager::Instance().PlaySFX(SoundType::EnemyImpact);
	}
}

void Enemy3::Draw()
{
	if (position.x < X_MARGIN || position.x > SCREEN_WIDTH - X_MARGIN)
	{
		return;
	}

	DrawTextureV(texture, position, WHITE);
}

Projectile Enemy3::Shoot()
{
	Vector2 origin = { position.x, position.y + texture.height / 2.0f };
	Vector2 dir = { -1.0f, 0.0f };
	return Projectile(origin, dir, 500.0f, true);
}