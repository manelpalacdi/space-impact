#pragma once

#include "Scene.h"
#include "GlobalVariables.h"
#include <memory>

class SceneManager
{
private:
	SceneManager() {}
	static SceneManager instance;
	static std::unique_ptr<Scene> currentScene;

public:
	static SceneManager& Instance();

	static void SetCurrentScene(SceneType sceneType);
	static void UpdateCurrentScene(float deltaTime);
	static void DrawCurrentScene();
};