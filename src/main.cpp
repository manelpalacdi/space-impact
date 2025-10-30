#include "raylib.h"

#include "GameManager.h"
#include "SceneManager.h"
#include "GlobalVariables.h"

int main(void)
{

	InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "Space Impact");

	GameManager::Instance().InitGame();

	SetTargetFPS(60);

	while (!WindowShouldClose())
	{
		SceneManager::Instance().UpdateCurrentScene(GetFrameTime());

		BeginDrawing();

			ClearBackground(BLACK);
			SceneManager::Instance().DrawCurrentScene();

		EndDrawing();
	}

	GameManager::Instance().TerminateGame();
	
	CloseWindow();

	return 0;
}