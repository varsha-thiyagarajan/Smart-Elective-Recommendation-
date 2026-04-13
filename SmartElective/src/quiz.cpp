#include "quiz.h"
#include <iostream>
#include <algorithm>
#include <random>
#include <chrono>
#include <sstream>
#include <stdexcept>
using namespace std;
namespace SmartElective {
QuizEngine::QuizEngine(vector<Question> questions)
    : m_questions(move(questions))
{
    if (m_questions.empty()) {
        throw runtime_error("QuizEngine: no questions loaded.");
    }
}
AptitudeResult QuizEngine::run() {
    shuffleQuestions();
    map<Category, int> scores;
    map<Category, int> totals;
    for (Category c : {Category::LOGICAL, Category::TECHNICAL, Category::CREATIVE}) {
        scores[c] = 0;
        totals[c] = 0;
    }
    cout << "\nStarting Aptitude Quiz (" << m_questions.size()
         << " questions)...\n\n";
    for (size_t i = 0; i < m_questions.size(); ++i) {

        const Question& q = m_questions[i];

        displayQuestion(i + 1, q);
        int answer = promptAnswer(q);

        totals[q.category]++;
        if (answer == q.correctOption) {
            scores[q.category]++;
            cout << "✓ Correct!\n\n";
        } else {
            cout << "✗ Incorrect. Correct answer: "
                 << q.options[q.correctOption] << "\n\n";
        }
    }
    AptitudeResult result;
    result.scores = scores;
    result.totals = totals;
    for (Category c : {Category::LOGICAL, Category::TECHNICAL, Category::CREATIVE}) {
        result.normalized[c] =
            computeNormalizedScore(scores[c], totals[c]);
    }
    return result;
}
size_t QuizEngine::questionCount() const {
    return m_questions.size();
}
void QuizEngine::shuffleQuestions() {

    unsigned seed = chrono::steady_clock::now()
                        .time_since_epoch()
                        .count();

    shuffle(m_questions.begin(), m_questions.end(),
            default_random_engine(seed));
}
void QuizEngine::displayQuestion(size_t index,
                                 const Question& q) const {

    cout << "Q" << index
         << " [" << categoryToString(q.category) << "]\n";

    cout << q.text << "\n\n";

    for (size_t i = 0; i < q.options.size(); ++i) {
        cout << (i + 1) << ". " << q.options[i] << "\n";
    }

    cout << "\n";
}
int QuizEngine::promptAnswer(const Question& q) const {

    int choice = -1;
    int maxChoice = q.options.size();

    while (true) {

        cout << "Enter your answer (1-" << maxChoice << "): ";

        string input;
        if (!getline(cin, input)) {
            return 0;
        }
        istringstream ss(input);
        if (ss >> choice && choice >= 1 && choice <= maxChoice) {
            return choice - 1;
        }
        cout << "Invalid input. Try again.\n";
    }
}
float QuizEngine::computeNormalizedScore(int correct, int total) const {

    if (total == 0) return 0.0f;

    return static_cast<float>(correct) / total;
}

} 