#include "PerlinNoise.h"

float PerlinNoise::Grad(int hash, float x, float y)
{
    static constexpr float gradients[8][2] = {
            { 1.f, 0.f },
            { -1.f, 0.f },
            { 0.f, 1.f },
            { 0.f,-1.f },
            { 0.7071f, 0.7071f },
            { -0.7071f, 0.7071f },
            { 0.7071f,-0.7071f },
            { -0.7071f,-0.7071f }
    };

    const auto& g = gradients[hash & 7];
    return g[0] * x + g[1] * y;
}

PerlinNoise::PerlinNoise(unsigned int seed){
    std::array<int, 256> values;
    std::iota(values.begin(), values.end(), 0);

    std::mt19937 rng(seed);
    std::shuffle(values.begin(), values.end(), rng);

    for (int i = 0; i < 512; i++) {
        permutation[i] = values[i & 255];
    }
}

float PerlinNoise::GetNoise(float x, float y) const
{
    int xi = static_cast<int>(std::floor(x)) & 255;
    int yi = static_cast<int>(std::floor(y)) & 255;

    float xf = x - std::floor(x);
    float yf = y - std::floor(y);

    float u = Fade(xf);
    float v = Fade(yf);

    int aa = permutation[permutation[xi] + yi];
    int ab = permutation[permutation[xi] + yi + 1];
    int ba = permutation[permutation[xi + 1] + yi];
    int bb = permutation[permutation[xi + 1] + yi + 1];

    float x1 = Lerp(
        Grad(aa, xf, yf),
        Grad(ba, xf - 1.f, yf),
        u
    );

    float x2 = Lerp(
        Grad(ab, xf, yf - 1.f),
        Grad(bb, xf - 1.f, yf - 1.f),
        u
    );

    return std::clamp(Lerp(x1, x2, v) * 1.4142f,
        -1.f, 1.f);

}
