#pragma once

class GameManager
{
// Singleton
private:
	GameManager();
	static GameManager instance;

public:
	GameManager(const GameManager&) = delete;

	static GameManager& Instance();

	static void InitGame();

	static void TerminateGame();
};