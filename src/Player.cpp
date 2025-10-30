#include "Player.h"
#include "raylib.h"
#include "GlobalVariables.h"
#include "GlobalFunctions.h"
#include "ProjectileManager.h"
#include "EnemyManager.h"
#include "AudioManager.h"

Player::Player()
{
	texture = LoadTexture("resources/Game/Player.png");
	position = { 0.0f, 0.0f };
	health = 3.0f;
}

Player::~Player()
{
	if (IsWindowReady())
	{
		UnloadTexture(texture);
	}
}

const Vector2& Player::GetPosition() const
{
	return position;
}
void Player::SetPosition(Vector2 &newPos)
{
	position = newPos;
}

float Player::GetHealth() const
{
	return health;
}

void Player::SetHealth(float newHealth)
{
	health = newHealth;
	if (health <= 0.0f)
	{
		AudioManager::Instance().PlaySFX(SoundType::PlayerImpact);
	}
}

const Texture2D& Player::GetTexture() const
{
	return texture;
}

void Player::Update()
{

	// Movement
	Vector2 dir = { 0.0f, 0.0f };
	const float PLAYER_SPEED = 200.0f;

	if (IsKeyDown(KEY_W))
	{
		dir.y -= 1.0f;
	}
	else if (IsKeyDown(KEY_A))
	{
		dir.x -= 1.0f;
	}
	else if (IsKeyDown(KEY_S))
	{
		dir.y += 1.0f;
	}
	else if (IsKeyDown(KEY_D))
	{
		dir.x += 1.0f;
	}

	Vector2 newPos = { position.x + dir.x * PLAYER_SPEED * GetFrameTime(), position.y + dir.y * PLAYER_SPEED * GetFrameTime() };
	newPos.x = MathUtils::Clamp(X_MARGIN, SCREEN_WIDTH - X_MARGIN - texture.width, newPos.x);
	newPos.y = MathUtils::Clamp(Y_MARGIN, SCREEN_HEIGHT - Y_MARGIN - texture.height, newPos.y);

	position = newPos;

	// Shoot
	static bool canShoot = true;
	static float elapsedTimePlayerShoot = 0.0f;

	if (canShoot == false)
	{
		elapsedTimePlayerShoot += GetFrameTime();
		if (elapsedTimePlayerShoot > 0.5f)
		{
			canShoot = true;
			elapsedTimePlayerShoot = 0.0f;
		}
	}

	if (IsKeyPressed(KEY_SPACE) && canShoot)
	{
		ProjectileManager::AddProjectile(Shoot());
		canShoot = false;
	}

	// Enemy collision
	CheckCollision();
}

void Player::Draw()
{
	DrawTextureV(texture, position, WHITE);
}

void Player::CheckCollision()
{
	Rectangle playerRect = { position.x, position.y, (float)texture.width, (float)texture.height };

	static bool canCollide = true;
	static float elapsedTimeInvencibility = 0.0f;
	const float INVENCIBILITY_TIME = 1.0f;

	elapsedTimeInvencibility += GetFrameTime();
	if (!canCollide && elapsedTimeInvencibility > INVENCIBILITY_TIME)
	{
		canCollide = true;
	}

	if (canCollide)
	{
		for (auto& e : EnemyManager::Instance().GetEnemyList())
		{
			Rectangle enemyRect = { e->GetPosition().x, e->GetPosition().y, (float)e->GetTexture().width, (float)e->GetTexture().height };
			if (CheckCollisionRecs(playerRect, enemyRect))
			{
				// Take damage
				SetHealth(health - 1.0f);

				// Invincibility frame
				elapsedTimeInvencibility = 0.0f;
				canCollide = false;

				break;
			}
		}
	}
}

Projectile Player::Shoot()
{
	AudioManager::Instance().PlaySFX(SoundType::Shoot);

	Vector2 proj_pos = { position.x + texture.width, position.y + texture.height / 2.0f };
	return Projectile(proj_pos, Vector2{ 1.0f, 0.0f }, 300.0f, false);
}