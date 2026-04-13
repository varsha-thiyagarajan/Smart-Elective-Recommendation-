#pragma once

#include "models.h"
#include <string>
#include <map>
#include <vector>

using namespace std;

namespace SmartElective {
class Student {
public:
    Student(const string& name);
    const string& getName() const;
    const map<Category, int>& getAptitudeScores() const;
    const map<string, int>& getSkillRatings() const;
    const vector<string>& getInterests() const;
    void setAptitudeResult(const AptitudeResult& result);
    void setSkillRating(const string& skill, int rating);
    void addInterest(const string& interest);
    bool hasInterest(const string& interest) const;
    void printProfile() const;

private:

    string m_name;
    map<Category, int>   m_aptitudeScores;   
    map<Category, float> m_aptitudeNorm;     
    map<string, int>     m_skillRatings;     
    vector<string>       m_interests;
    friend class RecommendationEngine;
};
} 