#ifndef GENRNDPOS_H
#define GENRNDPOS_H

#include <random>
#include <iostream>
#include "./defs.h"
#include "./nerdy.h"

float getUniformRandom(float min, float max);
std::vector<Particle> generateQuantumOrbital(int targetCount, int n, int l, int m); 

#endif
