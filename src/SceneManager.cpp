#include "SceneManager.h"
#include "LogoScene.h"
#include "TitleScene.h"
#include "GameplayScene.h"
#include "OptionsScene.h"
#include "EndingScene.h"


SceneManager SceneManager::instance;
std::unique_ptr<Scene> SceneManager::currentScene;

SceneManager& SceneManager::Instance()
{
	return instance;
}

void SceneManager::SetCurrentScene(SceneType sceneType)
{
	if (currentScene)
	{
		currentScene->ExitScene();
	}

	currentScene.reset();

	switch (sceneType)
	{
	case Logo:
		currentScene = std::make_unique<LogoScene>();
		break;
	case Title:
		currentScene = std::make_unique<TitleScene>();
		break;
	case Gameplay:
		currentScene = std::make_unique<GameplayScene>();
		break;
	case Options:
		currentScene = std::make_unique<OptionsScene>();
		break;
	case Ending:
		currentScene = std::make_unique<EndingScene>();
		break;
	default:
		break;
	}

	if (currentScene)
	{
		currentScene->EnterScene();
	}
}

void SceneManager::UpdateCurrentScene(float deltaTime)
{
	if (currentScene != nullptr)
	{
		currentScene->UpdateScene(deltaTime);
	}
}

void SceneManager::DrawCurrentScene()
{
	if (currentScene != nullptr)
	{
		currentScene->DrawScene();
	}
}