#pragma once

#include "raylib.h"

class Enemy
{
protected:
	Texture2D texture;
	Vector2 position;
	float health;
	unsigned int defeatScore;
public:
	Enemy();
	virtual ~Enemy() = default;

	virtual void Update() = 0;
	virtual void TakeDamage(float dmg) = 0;

	virtual void Draw() = 0;

	const Vector2& GetPosition() const;
	void SetPosition(Vector2& newPos);
	float GetHealth() const;
	void SetHealth(float newHealth);
	const Texture2D& GetTexture() const;
	void SetDefeatScore(unsigned int newDefeatScore);
	unsigned int GetDefeatScore() const;
};