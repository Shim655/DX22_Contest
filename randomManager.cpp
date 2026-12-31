/*
* +-------------------------------------+
* File   : [Particle.cpp]
* Author : Shim KyuHyun
* Date   : 2026/12/30
*
*
* ƒ‰ƒ“ƒ_ƒ€‚È’l‚ð“¾‚ç‚ê‚é
*
* +-------------------------------------+
*/
#include <random>
#include "randomManager.h"

std::random_device g_seed;
std::mt19937 g_randomGenerator(g_seed());


float GetRandom_Range(float min, float max)
{
    std::uniform_real_distribution<float> randomValue(min, max);

    return randomValue(g_randomGenerator);
}

float GetRandom_Normal(float center, float standardDeviation)
{
    std::normal_distribution<float> randomValue(center, standardDeviation);

    return randomValue(g_randomGenerator);
}
