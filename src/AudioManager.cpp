#include "AudioManager.h"
#include "raylib.h"
#include "GlobalVariables.h"

AudioManager AudioManager::instance;

Sound AudioManager::startGame;
Sound AudioManager::shoot;
Sound AudioManager::playerImpact;
Sound AudioManager::enemyImpact;
Sound AudioManager::bossImpact;

AudioManager::AudioManager() {}

AudioManager& AudioManager::Instance()
{
	return instance;
}

void AudioManager::InitAudio()
{
	if (!IsWindowReady())
	{
		return;
	}

	startGame = LoadSound("resources/Sounds/StartGame.mp3");
	shoot = LoadSound("resources/Sounds/Shoot.mp3");
	playerImpact = LoadSound("resources/Sounds/PlayerImpact.mp3");
	enemyImpact = LoadSound("resources/Sounds/EnemyImpact.mp3");
	bossImpact = LoadSound("resources/Sounds/BossImpact.mp3");
}

void AudioManager::TerminateAudio()
{
	if (!IsWindowReady())
	{
		return;
	}

	UnloadSound(startGame);
	UnloadSound(shoot);
	UnloadSound(playerImpact);
	UnloadSound(enemyImpact);
	UnloadSound(bossImpact);
}

void AudioManager::PlaySFX(SoundType s)
{
	switch (s)
	{
	case StartGame:
		PlaySound(startGame);
		break;
	case Shoot:
		PlaySound(shoot);
		break;
	case PlayerImpact:
		PlaySound(playerImpact);
		break;
	case EnemyImpact:
		PlaySound(enemyImpact);
		break;
	case BossImpact:
		PlaySound(bossImpact);
		break;
	default:
		break;
	}
}
