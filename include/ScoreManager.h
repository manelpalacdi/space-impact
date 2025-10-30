#pragma once

class ScoreManager
{
private:
	static ScoreManager instance;
	static unsigned int totalScore;
	ScoreManager();
public:
	ScoreManager(const ScoreManager&) = delete;
	static ScoreManager& Instance();

	static void AddScore(unsigned int score);

	static void SetTotalScore(unsigned int newTotalScore);
	static unsigned int GetTotalScore();

};