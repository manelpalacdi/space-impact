#pragma once

#include "raylib.h"
#include "GlobalVariables.h"

class AudioManager
{
private:
	static AudioManager instance;

	static Sound startGame;
	static Sound shoot;
	static Sound playerImpact;
	static Sound enemyImpact;
	static Sound bossImpact;

	AudioManager();
public:
	static AudioManager& Instance();
	AudioManager(const AudioManager&) = delete;
	
	static void InitAudio();
	static void TerminateAudio();
	static void PlaySFX(SoundType s);
};