#include "LogoScene.h"
#include "raylib.h"
#include "GlobalVariables.h"
#include "SceneManager.h"

LogoScene::LogoScene()
{
	logoTexture = LoadTexture("resources/logo.png");
}

LogoScene::~LogoScene()
{
	if (isActive && IsWindowReady())
	{
		UnloadTexture(logoTexture);
	}
}

void LogoScene::EnterScene()
{
	isActive = true;
}

void LogoScene::UpdateScene(float deltaTime)
{
	if (!isActive)
	{
		return;
	}

	static float elapsedTime = 0;
	const float TOTAL_TIME = 1.0f;

	elapsedTime += deltaTime;
	if (elapsedTime > TOTAL_TIME)
	{
		ExitScene();
	}
}

void LogoScene::ExitScene()
{
	if (!isActive)
	{
		return;
	}
	
	UnloadTexture(logoTexture);

	isActive = false;
	SceneManager::Instance().SetCurrentScene(SceneType::Title);
}

void LogoScene::DrawScene()
{
	if (!isActive)
	{
		return;
	}

	DrawTexture(logoTexture, 0, 0, WHITE);
}
