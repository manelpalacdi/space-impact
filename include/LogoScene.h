#pragma once

#include "Scene.h"
#include "raylib.h"

class LogoScene : public Scene
{
private:
	Texture2D logoTexture;
public:
	LogoScene();

	~LogoScene() override;

	void EnterScene() override;

	void UpdateScene(float deltaTime) override;

	void ExitScene() override;

	void DrawScene() override;
};