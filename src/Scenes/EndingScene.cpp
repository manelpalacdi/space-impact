#include "EndingScene.h"
#include "raylib.h"
#include "SceneManager.h"
#include "GlobalVariables.h"
#include <iostream>

void EndingScene::EnterScene()
{
	isActive = true;
	goToOptions = false;
	goToGameplay = false;
}

void EndingScene::UpdateScene(float deltaTime)
{
	if (!isActive)
	{
		return;
	}

	if (IsKeyPressed(KEY_O))
	{
		goToOptions = true;
		ExitScene();
	}
	else if (IsKeyPressed(KEY_ENTER))
	{
		goToGameplay = true;
		ExitScene();
	}
}

void EndingScene::ExitScene()
{
	if (!isActive)
	{
		return;
	}

	isActive = false;

	if (goToOptions)
	{
		goToOptions = false;
		SceneManager::Instance().SetCurrentScene(SceneType::Options);
	}
	else if (goToGameplay)
	{
		goToGameplay = false;
		SceneManager::Instance().SetCurrentScene(SceneType::Gameplay);
	}
}

void EndingScene::DrawScene()
{
	if (!isActive)
	{
		return;
	}

	float aspectRatio = (float)SCREEN_WIDTH / SCREEN_HEIGHT;

	DrawText("End of the game!", (int)(SCREEN_WIDTH * 0.4f), (int)(SCREEN_HEIGHT / 2.0f), (int)(aspectRatio * 32), GREENLIGHT);
	DrawText("Press Enter to play again", (int)(SCREEN_WIDTH * 0.3f), (int)(SCREEN_HEIGHT * 0.7f), (int)(aspectRatio * 32), WHITE);
	DrawText("Press \"O\" for instructions", (int)(SCREEN_WIDTH * 0.3f), (int)(SCREEN_HEIGHT * 0.8f), (int)(aspectRatio * 32), WHITE);
}
