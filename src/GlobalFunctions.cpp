#include "GlobalFunctions.h"

float MathUtils::Clamp(float min, float max, float value)
{
	if (value < min)
		return min;
	else if (value > max)
		return max;
	else
		return value;
}

float MathUtils::Min(float a, float b)
{
	return a < b ? a : b;
}

float MathUtils::Max(float a, float b)
{
	return a > b ? a : b;
}

float MathUtils::Lerp(float start, float end, float t)
{
	t = Clamp(0, 1, t);

	return start * (1 - t) + end * t;
}