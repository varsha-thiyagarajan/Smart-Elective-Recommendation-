#pragma once

#include "models.h"
#include "student.h"
#include <vector>

namespace SmartElective {
struct EngineWeights {
    float aptitude = 0.45f;
    float skill    = 0.35f;
    float interest = 0.20f;
};
class RecommendationEngine {
public:
    explicit RecommendationEngine(std::vector<Elective> electives,
    EngineWeights weights = EngineWeights{});
    std::vector<RecommendationEntry> recommend(const Student& student) const;
    std::vector<RecommendationEntry> topN(const Student& student, int n) const;

private:
    std::vector<Elective> m_electives;
    EngineWeights         m_weights;
    float scoreAptitude(const Student& student, const Elective& elective) const;
    float scoreSkills  (const Student& student, const Elective& elective) const;
    float scoreInterest(const Student& student, const Elective& elective) const;
    static float clamp01(float v);
};

} 