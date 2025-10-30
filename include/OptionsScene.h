#pragma once

#include "Scene.h"

class OptionsScene : public Scene
{
private:
public:
	void EnterScene() override;

	void UpdateScene(float deltaTime) override;

	void ExitScene() override;

	void DrawScene() override;
};
