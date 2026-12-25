#pragma once

#include "../Random.h"

#include <array>
#include <algorithm>
#include <cmath>
#include <numeric>
#include <random>

class PerlinNoise {
private:
	std::array<int, 512> permutation{};

	static float Fade(float t) {
		return t * t * t * (t * (t * 6.f - 15.f) + 10.f);
	}

	static float Grad(int hash, float x, float y);

	static float Lerp(float a, float b, float t) { return a + t * (b - a); }

public:
	PerlinNoise(unsigned int seed = 0);

	float GetNoise(float x, float y) const;
};