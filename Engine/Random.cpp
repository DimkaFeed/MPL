#include "Random.h"

#include <random>
#include <chrono>

int MyRandom(int min, int max)
{
	static std::mt19937 generator(
		static_cast<unsigned int>(
			std::chrono::steady_clock::now().time_since_epoch().count()
			)
	);

	std::uniform_int_distribution<int> distribution(min, max);

	return distribution(generator);
}