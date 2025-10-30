#pragma once

#include "Scene.h"

class EndingScene : public Scene
{
private:
	bool goToOptions;
	bool goToGameplay;
public:
	void EnterScene() override;

	void UpdateScene(float deltaTime) override;

	void ExitScene() override;

	void DrawScene() override;
};