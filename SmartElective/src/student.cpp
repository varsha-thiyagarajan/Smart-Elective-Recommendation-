#include "student.h"
#include <iostream>
#include <iomanip>
#include <algorithm>

using namespace std;

namespace SmartElective {
Student::Student(const string& name) {
    m_name = name;
}
const string& Student::getName() const {
    return m_name;
}

const map<Category, int>& Student::getAptitudeScores() const {
    return m_aptitudeScores;
}

const map<string, int>& Student::getSkillRatings() const {
    return m_skillRatings;
}

const vector<string>& Student::getInterests() const {
    return m_interests;
}
void Student::setAptitudeResult(const AptitudeResult& result) {
    m_aptitudeScores = result.scores;
    m_aptitudeNorm   = result.normalized;
}

void Student::setSkillRating(const string& skill, int rating) {
    if (rating < 1) rating = 1;
    if (rating > 5) rating = 5;

    m_skillRatings[skill] = rating;
}

void Student::addInterest(const string& interest) {

    if (!hasInterest(interest)) {
        m_interests.push_back(interest);
    }
}
bool Student::hasInterest(const string& interest) const {

    return find(m_interests.begin(),
                m_interests.end(),
                interest) != m_interests.end();
}
void Student::printProfile() const {

    cout << "\n------------------------------------------\n";
    cout << "STUDENT PROFILE: " << m_name << "\n";
    cout << "------------------------------------------\n";
    cout << "\nAptitude Scores:\n";

    for (auto& pair : m_aptitudeScores) {

        Category cat = pair.first;
        int score = pair.second;

        float percent = 0.0f;

        if (m_aptitudeNorm.count(cat)) {
            percent = m_aptitudeNorm.at(cat) * 100;
        }

        cout << "  " << setw(25) << left
             << categoryToString(cat)
             << score << " pts (" << percent << "%)\n";
    }

    
    cout << "\nSkills:\n";

    for (auto& pair : m_skillRatings) {
        cout << "  " << setw(25) << left
             << pair.first << pair.second << "/5\n";
    }

    // Interests
    cout << "\nInterests:\n";

    for (auto& interest : m_interests) {
        cout << "  - " << interest << "\n";
    }

    cout << "------------------------------------------\n";
}

} // namespace SmartElective