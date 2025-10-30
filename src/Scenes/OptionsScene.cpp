#include "OptionsScene.h"
#include "SceneManager.h"
#include "GlobalVariables.h"

void OptionsScene::EnterScene()
{
	isActive = true;
}

void OptionsScene::UpdateScene(float deltaTime)
{
	if (!isActive)
	{
		return;
	}

	if (IsKeyPressed(KEY_ENTER))
	{
		ExitScene();
	}
}

void OptionsScene::ExitScene()
{
	if (!isActive)
	{
		return;
	}

	isActive = false;

	SceneManager::Instance().SetCurrentScene(SceneType::Gameplay);
}

void OptionsScene::DrawScene()
{
	if (!isActive)
	{
		return;
	}
	float aspectRatio = (float)SCREEN_WIDTH / SCREEN_HEIGHT;

	DrawText("How to play:", (int)(SCREEN_WIDTH * 0.15f), (int)(SCREEN_HEIGHT * 0.3f), (int)(aspectRatio * 32), WHITE);
	DrawText("- Move with WASD keys", (int)(SCREEN_WIDTH * 0.2f), (int)(SCREEN_HEIGHT * 0.4f), (int)(aspectRatio * 24), WHITE);
	DrawText("- Shoot with spacebar", (int)(SCREEN_WIDTH * 0.2f), (int)(SCREEN_HEIGHT * 0.5f), (int)(aspectRatio * 24), WHITE);
	DrawText("- Defeat all enemies and don't get hit!", (int)(SCREEN_WIDTH * 0.2f), (int)(SCREEN_HEIGHT * 0.6f), (int)(aspectRatio * 24), WHITE);
	DrawText("Press Enter to play", (int)(SCREEN_WIDTH * 0.3f), (int)(SCREEN_HEIGHT * 0.75f), (int)(aspectRatio * 32), GREENLIGHT);
}
