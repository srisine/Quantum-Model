#include "nerdy.h"

//FAHHHHHHHHHHHHHHHHHHHHHH WTF IS THIS TOOK ME 4 FREAKING MONTHS TO UNDERSTAND THIS IS TOTAL SHIT

double getFactorial(int t) {
    double fact = 1.0;
    for (int i = 1; i <= t; ++i) fact *= i;
    return fact;
}

float evaluateLaguerre(int n_minus_l_minus_1, int two_l_plus_1, float rho) {
    int k = n_minus_l_minus_1;
    int alpha = two_l_plus_1;
    
    if (k == 0) return 1.0f;
    if (k == 1) return 1.0f + alpha - rho;

    float L_prev2 = 1.0f;
    float L_prev1 = 1.0f + alpha - rho;
    float L_curr = 0.0f;

    for (int j = 2; j <= k; ++j) {
        L_curr = ((2 * j - 1 + alpha - rho) * L_prev1 - (j - 1 + alpha) * L_prev2) / j;
        L_prev2 = L_prev1;
        L_prev1 = L_curr;
    }
    return L_curr;
}

float evaluateLegendre(int l, int m, float x) {
    float pmm = 1.0f;
    if (m > 0) {
        float somx2 = std::sqrt((1.0f - x) * (1.0f + x));
        float fact = 1.0f;
        for (int i = 1; i <= m; i++) {
            pmm *= -fact * somx2;
            fact += 2.0f;
        }
    }
    if (l == m) return pmm;

    float pmmp1 = x * (2 * m + 1) * pmm;
    if (l == m + 1) return pmmp1;

    float pll = 0.0f;
    for (int ll = m + 2; ll <= l; ll++) {
        pll = (x * (2 * ll - 1) * pmmp1 - (ll + m - 1) * pmm) / (ll - m);
        pmm = pmmp1;
        pmmp1 = pll;
    }
    return pmmp1;
}

float calculateRadialPart(int n, int l, float r) {
    float rho = (2.0f * r) / static_cast<float>(n);
    double numerator = getFactorial(n - l - 1);
    double denominator = 2.0 * n * std::pow(getFactorial(n + l), 3);
    double constant = std::sqrt(std::pow(2.0 / n, 3) * (numerator / denominator));

    float laguerre = evaluateLaguerre(n - l - 1, 2 * l + 1, rho);

    return static_cast<float>(constant * std::exp(-rho / 2.0f) * std::pow(rho, l) * laguerre);
}

float calculateAngularPart(int l, int m, float theta, float phi) {
    int absM = std::abs(m);
    
    double num = (2 * l + 1) * getFactorial(l - absM);
    double den = 4.0 * M_PI * getFactorial(l + absM);
    double constant = std::sqrt(num / den);

    float legendre = evaluateLegendre(l, absM, std::cos(theta));

     if (m > 0) {
        return static_cast<float>(constant * legendre * std::cos(m * phi));
    } else if (m < 0) {
        return static_cast<float>(constant * legendre * std::sin(absM * phi));
    }
    return static_cast<float>(constant * legendre); // m == 0 case
}

float getQuantumDensity(int n, int l, int m, float r, float theta, float phi) {
    if (n < 1 || l < 0 || l >= n || std::abs(m) > l) {
        return 0.0f; 
    }

    float R = calculateRadialPart(n, l, r);
    float Y = calculateAngularPart(l, m, theta, phi);

    float psi = R * Y;

    return psi * psi;
}
