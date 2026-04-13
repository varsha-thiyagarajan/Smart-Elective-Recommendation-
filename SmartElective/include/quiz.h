#pragma once

#include "models.h"
#include <vector>
using namespace std;

namespace SmartElective {

class QuizEngine {
public:
    explicit QuizEngine(vector<Question> questions);
    AptitudeResult run();
    size_t questionCount() const;

private:
    vector<Question> m_questions;

    void shuffleQuestions();
    int  promptAnswer(const Question& q) const;
    void displayQuestion(size_t index,
                         const Question& q) const;
    float computeNormalizedScore(int correct, int total) const;
};

} 