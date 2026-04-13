#pragma once

#include <string>
#include <vector>
#include <map>

using namespace std;

namespace SmartElective {
enum class Category {
    LOGICAL,
    TECHNICAL,
    CREATIVE
};
inline string categoryToString(Category c) {
    switch (c) {
        case Category::LOGICAL:   return "Logical Reasoning";
        case Category::TECHNICAL: return "Technical Skills";
        case Category::CREATIVE:  return "Creative Thinking";
        default:                  return "Unknown";
    }
}
inline Category stringToCategory(const string& s) {
    if (s == "LOGICAL")   return Category::LOGICAL;
    if (s == "TECHNICAL") return Category::TECHNICAL;
    if (s == "CREATIVE")  return Category::CREATIVE;

    return Category::LOGICAL; 
}
struct Question {
    string text;                  
    vector<string> options;       
    int correctOption;            
    Category category;            
};
struct Elective {
    string name;                          
    string description;                       
    map<Category, float> weightProfile;   
    map<string, int> skillRequirements;  
    vector<string> relatedInterests;      
};
struct AptitudeResult {
    map<Category, int> scores;        
    map<Category, int> totals;        
    map<Category, float> normalized;  
};
struct RecommendationEntry {
    Elective elective;
    float totalScore;
    float aptitudeContribution;
    float skillContribution;
    float interestContribution;
    bool operator>(const RecommendationEntry& other) const {
        return totalScore > other.totalScore;
    }
};

} 