#include "GameManager.h"
#include "SceneManager.h"
#include "GlobalVariables.h"
#include "AudioManager.h"
#include "raylib.h"


GameManager GameManager::instance;

GameManager::GameManager() {}

GameManager& GameManager::Instance()
{
	return instance;
}

void GameManager::InitGame()
{
	// Audio
	InitAudioDevice();
	AudioManager::Instance().InitAudio();

	// Start logo scene
	SceneManager::Instance().SetCurrentScene(SceneType::Logo);
}

void GameManager::TerminateGame()
{
	// Audio 
	CloseAudioDevice();
	AudioManager::Instance().TerminateAudio();
}

