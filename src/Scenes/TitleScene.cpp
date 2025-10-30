#include "TitleScene.h"
#include "SceneManager.h"
#include "raylib.h"
#include "GlobalFunctions.h"

TitleScene::TitleScene()
{
	titleTexture = LoadTexture("resources/Menu/MainLogo.png");
}

TitleScene::~TitleScene()
{
	if (isActive && IsWindowReady()) 
	{
		UnloadTexture(titleTexture);
	}
}

void TitleScene::EnterScene()
{
	isActive = true;
}

void TitleScene::UpdateScene(float deltaTime)
{
	if (!isActive)
	{
		return;
	}

	if (IsKeyPressed(KEY_ENTER))
	{
		goToGameplay = true;
		ExitScene();
	}
	else if (IsKeyPressed(KEY_O))
	{
		goToOptions = true;
		ExitScene();
	}
}

void TitleScene::ExitScene()
{
	if (!isActive)
	{
		return;
	}

	UnloadTexture(titleTexture);

	if (goToGameplay)
	{
		isActive = false;
		goToGameplay = false;
		SceneManager::Instance().SetCurrentScene(SceneType::Gameplay);
	}
	else if (goToOptions)
	{
		isActive = false;
		goToOptions = false;
		SceneManager::Instance().SetCurrentScene(SceneType::Options);
	}

}

void TitleScene::DrawScene()
{
	if (!isActive)
	{
		return;
	}

	// Title
	static float titleAnimElapsedTime = 0.0f;
	const float TITLE_ANIM_TIME = 1.0f;

	Rectangle srcRecTitle = { 0.0f, 0.0f, (float)titleTexture.width, (float)titleTexture.height };
	Rectangle dstRecTitle;

	if (titleAnimElapsedTime < TITLE_ANIM_TIME)
	{
		titleAnimElapsedTime += GetFrameTime();
		dstRecTitle = { 
			MathUtils::Lerp(SCREEN_WIDTH / 2.0f, SCREEN_WIDTH * 0.1f, titleAnimElapsedTime / TITLE_ANIM_TIME),
			MathUtils::Lerp(SCREEN_HEIGHT / 2.0f, SCREEN_HEIGHT * 0.1f, titleAnimElapsedTime / TITLE_ANIM_TIME),
			MathUtils::Lerp(0.0f, SCREEN_WIDTH * 0.8f, titleAnimElapsedTime / TITLE_ANIM_TIME), 
			MathUtils::Lerp(0.0f, SCREEN_HEIGHT / 2 * 0.8f, 
			titleAnimElapsedTime / TITLE_ANIM_TIME)};
	}
	else
	{
		dstRecTitle = { SCREEN_WIDTH * 0.1f,  SCREEN_HEIGHT * 0.1f, SCREEN_WIDTH * 0.8f, SCREEN_HEIGHT / 2.0f * 0.8f };
	}

	DrawTexturePro(titleTexture, srcRecTitle, dstRecTitle, { 0.0f, 0.0f }, 0.0f, WHITE);

	// Text
	float aspectRatio = (float)SCREEN_WIDTH / SCREEN_HEIGHT;

	DrawText("by Manel Palacin", (int)(SCREEN_WIDTH * 0.4f), (int)(SCREEN_HEIGHT * 0.55f), (int)(aspectRatio * 24), WHITE);

	static float textElapsedtime = 0.0f;
	textElapsedtime += GetFrameTime() * 2.0f;

	if ((int)textElapsedtime % 2 == 0)
	{
		DrawText("Press Enter to play", (int)(SCREEN_WIDTH * 0.3f), (int)(SCREEN_HEIGHT * 0.7f), (int)(aspectRatio * 32), WHITE);
	}
	DrawText("Press \"O\" for instructions", (int)(SCREEN_WIDTH * 0.3f), (int)(SCREEN_HEIGHT * 0.8f), (int)(aspectRatio * 32), WHITE);
	
}
