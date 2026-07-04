#ifndef NERDY_H
#define NERDY_H
#include <cmath>
#include <algorithm>

#ifndef M_PI
#define M_PI 3.14159265358979323846f
#endif

double getFactorial(int t);
float evaluateLaguerre(int n_minus_l_minus_1, int two_l_plus_1, float rho);
float evaluateLegendre(int l, int m, float x);
float calculateRadialPart(int n, int l, float r);
float calculateAngularPart(int l, int m, float theta, float phi);
float getQuantumDensity(int n, int l, int m, float r, float theta, float phi);

#endif
