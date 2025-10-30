#include "Enemy.h"
#include "raylib.h"
#include "GlobalFunctions.h"
#include "Player.h"

Enemy::Enemy()
{
	texture = {};
	position = {};
	health = 1.0f;
	defeatScore = 0;
}

const Vector2& Enemy::GetPosition() const
{
	return position;
}

void Enemy::SetPosition(Vector2& newPos)
{
	position = newPos;
}

float Enemy::GetHealth() const
{
	return health;
}

void Enemy::SetHealth(float newHealth)
{
	health = MathUtils::Max(newHealth, 0.0f);
}

const Texture2D& Enemy::GetTexture() const
{
	return texture;
}

void Enemy::SetDefeatScore(unsigned int newDefeatScore)
{
	defeatScore = newDefeatScore;
}

unsigned int Enemy::GetDefeatScore() const
{
	return defeatScore;
}
