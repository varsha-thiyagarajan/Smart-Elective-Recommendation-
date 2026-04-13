#include "engine.h"
#include <algorithm>

using namespace std;

namespace SmartElective {
RecommendationEngine::RecommendationEngine(vector<Elective> electives,
    EngineWeights weights)
{
    m_electives = electives;
    m_weights = weights;
}
vector<RecommendationEntry>
RecommendationEngine::recommend(const Student& student) const {

    vector<RecommendationEntry> results;
    for (const auto& elective : m_electives) {
        RecommendationEntry entry;
        entry.elective = elective;
        entry.aptitudeContribution = scoreAptitude(student, elective);
        entry.skillContribution    = scoreSkills(student, elective);
        entry.interestContribution = scoreInterest(student, elective);
        entry.totalScore =
            m_weights.aptitude * entry.aptitudeContribution +
            m_weights.skill    * entry.skillContribution +
            m_weights.interest * entry.interestContribution;

        entry.totalScore = clamp01(entry.totalScore);
        results.push_back(entry);
    }
    sort(results.begin(), results.end(),
        [](const RecommendationEntry& a, const RecommendationEntry& b) {
            return a.totalScore > b.totalScore;
        });

    return results;
}
vector<RecommendationEntry>
RecommendationEngine::topN(const Student& student, int n) const {

    vector<RecommendationEntry> all = recommend(student);

    if (n > all.size()) n = all.size();

    return vector<RecommendationEntry>(all.begin(), all.begin() + n);
}
float RecommendationEngine::scoreAptitude(const Student& student,
    const Elective& elective) const {

    float total = 0.0f;
    float weightSum = 0.0f;

    for (auto& pair : elective.weightProfile) {

        Category cat = pair.first;
        float weight = pair.second;

        float studentScore = 0.0f;

        if (student.m_aptitudeNorm.count(cat)) {
            studentScore = student.m_aptitudeNorm.at(cat);
        }

        total += weight * studentScore;
        weightSum += weight;
    }

    if (weightSum == 0) return 0.0f;

    return clamp01(total / weightSum);
}
float RecommendationEngine::scoreSkills(const Student& student,
    const Elective& elective) const {

    if (elective.skillRequirements.empty())
        return 0.5f; 

    float total = 0.0f;
    int count = 0;

    for (auto& pair : elective.skillRequirements) {

        string skill = pair.first;
        int required = pair.second;

        float studentRating = 1.0f;

        if (student.m_skillRatings.count(skill)) {
            studentRating = student.m_skillRatings.at(skill);
        }

        total += clamp01(studentRating / required);
        count++;
    }

    return (count > 0) ? clamp01(total / count) : 0.0f;
}
float RecommendationEngine::scoreInterest(const Student& student,
     const Elective& elective) const {

    if (elective.relatedInterests.empty())
        return 0.0f;

    int matches = 0;

    for (auto& interest : elective.relatedInterests) {
        if (student.hasInterest(interest)) {
            matches++;
        }
    }

    return clamp01((float)matches /
    elective.relatedInterests.size());
}
float RecommendationEngine::clamp01(float value) {

    if (value < 0.0f) return 0.0f;
    if (value > 1.0f) return 1.0f;

    return value;
}

} 