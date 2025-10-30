#include "Boss1.h"
#include "GlobalVariables.h"
#include "ProjectileManager.h"
#include "AudioManager.h"

Boss1::Boss1(Vector2 pos = { 0.0f, 0.0f })
{
	texture = LoadTexture("resources/Game/Boss1.png");

	position = pos;
	health = 5.0f;
	defeatScore = 100;
}

Boss1::~Boss1()
{
	if (IsWindowReady())
	{
		UnloadTexture(texture);
	}
}

void Boss1::Update()
{
	if (position.x > (SCREEN_WIDTH - X_MARGIN) * 0.7f)
	{
		position.x -= GetFrameTime() * 100.f;
	}

	// Shoot approx 1 time each 2 secs
	int rand = GetRandomValue(0, (int)(1.5f * GetFPS()));
	if (rand == 0)
	{
		ProjectileManager::Instance().AddProjectile(Shoot());
	}
}

void Boss1::TakeDamage(float dmg)
{
	SetHealth(health - dmg);
	
	if (health <= 0.0f)
	{
		AudioManager::Instance().PlaySFX(SoundType::BossImpact);
	}
}

void Boss1::Draw()
{
	DrawTextureV(texture, position, WHITE);
}

Projectile Boss1::Shoot()
{
	AudioManager::Instance().PlaySFX(SoundType::Shoot);

	Vector2 projPos = { position.x, position.y + texture.height / 2.0f };
	return Projectile(projPos, Vector2{ -1.0f, 0.0f }, 300.0f, true);
}