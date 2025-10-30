#pragma once

#include "raylib.h"
#include "Scene.h"
#include "Player.h"
#include "GlobalVariables.h"
#include <vector>

class GameplayScene : public Scene
{
private:
	// Textures
	Texture2D landscapeTexture;
	Texture2D livesTexture;

	// Player
	Player player;

public:
	GameplayScene();

	~GameplayScene() override;

	void EnterScene() override;

	void UpdateScene(float deltaTime) override;

	void ExitScene() override;

	void DrawScene() override;
};
