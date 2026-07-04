#include "./genRndPos.h"

float getUniformRandom(float min, float max) {
    static std::random_device rd;
    static std::mt19937 gen(rd());
    std::uniform_real_distribution<float> dis(min, max);
    return dis(gen);
}

std::vector<Particle> generateQuantumOrbital(int targetCount, int n, int l, int m) {
    std::vector<Particle> cloud;
    cloud.reserve(targetCount);

    float r_max = 3.0f * n * (n + 2);
    
    float p_max = 0.0f;
    for (int i = 0; i < 1000; ++i) {
        float testR = getUniformRandom(0.0f, r_max);
        float k = getUniformRandom(0.0f, 1.0f);
        float testTheta = std::acos(2.0f * k - 1.0f);
        float testPhi = getUniformRandom(0.0f, 2.0f * M_PI);
        
        p_max = std::max(p_max, getQuantumDensity(n, l, m, testR, testTheta, testPhi));
    }
    if (p_max == 0.0f) p_max = 1.0f; // This single line was the fix of my 2 day debugging(Weak Chem)

    while (cloud.size() < targetCount) {
        float r = getUniformRandom(0.0f, r_max);
        float phi = getUniformRandom(0.0f, 2.0f * M_PI);
        
        float k = getUniformRandom(0.0f, 1.0f);
        float theta = std::acos(2.0f * k - 1.0f); 

        float p = getQuantumDensity(n, l, m, r, theta, phi);

        float targetThreshold = getUniformRandom(0.0f, p_max);

        if (p > targetThreshold) {
            Particle acceptedPoint;
            acceptedPoint.x = r * std::sin(theta) * std::cos(phi);
            acceptedPoint.y = r * std::sin(theta) * std::sin(phi);
            acceptedPoint.z = r * std::cos(theta);
            

            acceptedPoint.intensity = p / p_max; 

            cloud.push_back(acceptedPoint);
        }
    }

    return cloud;
}
