#include "ScoreManager.h"

ScoreManager ScoreManager::instance;
unsigned int ScoreManager::totalScore = 0;

ScoreManager::ScoreManager() = default;

ScoreManager& ScoreManager::Instance()
{
	return instance;
}

void ScoreManager::AddScore(unsigned int score)
{
	totalScore += score;
}

void ScoreManager::SetTotalScore(unsigned int newTotalScore)
{
	totalScore = newTotalScore;
}

unsigned int ScoreManager::GetTotalScore()
{
	return totalScore;
}
