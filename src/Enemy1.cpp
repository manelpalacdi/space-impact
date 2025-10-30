#include "Enemy1.h"
#include "GlobalVariables.h"
#include "raylib.h"
#include "AudioManager.h"

Enemy1::Enemy1(Vector2 pos = { 0.0f, 0.0f })
{
	texture = LoadTexture("resources/Game/Enemy1.png");

	position = pos;
	health = 1.0f;
	defeatScore = 40;
}

Enemy1::~Enemy1()
{
	if (IsWindowReady())
	{
		UnloadTexture(texture);
	}
}

void Enemy1::Update()
{
	position.x -= GetFrameTime() * 150.f;
}

void Enemy1::TakeDamage(float dmg)
{
	SetHealth(health - dmg);

	if (health <= 0.0f)
	{
		AudioManager::Instance().PlaySFX(SoundType::EnemyImpact);
	}
}

void Enemy1::Draw()
{
	if (position.x < X_MARGIN || position.x > SCREEN_WIDTH - X_MARGIN)
	{
		return;
	}

	DrawTextureV(texture, position, WHITE);
}

Projectile Enemy1::Shoot()
{
	Vector2 origin = { position.x, position.y + texture.height / 2.0f };
	Vector2 dir = { -1.0f, 0.0f };
	return Projectile(origin, dir, 500.0f, true);
}