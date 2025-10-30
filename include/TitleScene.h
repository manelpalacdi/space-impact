#pragma once

#include "Scene.h"
#include "raylib.h"

class TitleScene : public Scene
{
private:
	Texture2D titleTexture;
	bool goToGameplay = false;
	bool goToOptions = false;
public:
	TitleScene();

	~TitleScene() override;

	void EnterScene() override;

	void UpdateScene(float deltaTime) override;

	void ExitScene() override;

	void DrawScene() override;
};
