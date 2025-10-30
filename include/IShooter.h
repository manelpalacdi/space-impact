#pragma once
#include "raylib.h"
#include "Projectile.h"

class IShooter
{
public:
	virtual ~IShooter() = default;

	virtual Projectile Shoot() = 0;
};