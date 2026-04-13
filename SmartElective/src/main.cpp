#include "data_loader.h"
#include "quiz.h"
#include "student.h"
#include "engine.h"
#include "models.h"
#include <iostream>
#include <iomanip>
#include <string>
#include <vector>
#include <sstream>
#include <exception>
using namespace std;
using namespace SmartElective;
void printBanner() {
    cout << "\n=====================================\n";
    cout << " SMART ELECTIVE RECOMMENDATION SYSTEM\n";
    cout << "=====================================\n\n";
}
void printSection(const string& title) {
    cout << "\n-------------------------------------\n";
    cout << " " << title << "\n";
    cout << "-------------------------------------\n\n";
}
string getInput(const string& prompt) {
    string input;
    cout << prompt;
    getline(cin, input);
    return input;
}
int getNumber(const string& prompt, int min, int max) {
    while (true) {
        string input = getInput(prompt);
        stringstream ss(input);
        int value;
        if (ss >> value && value >= min && value <= max) {
            return value;
        }

        cout << "Invalid input. Try again.\n";
    }
}
void collectSkills(Student& student) {

    printSection("STEP 3 - Enter Skills");

    vector<string> skills = {
        "Programming", "Mathematics", "Data Analysis",
        "Communication", "Creativity", "Problem Solving",
        "Research", "Teamwork"
    };

    cout << "Rate each skill from 1 to 5\n\n";

    for (const string& skill : skills) {
        int rating = getNumber(skill + " (1-5): ", 1, 5);
        student.setSkillRating(skill, rating);
    }
}
void collectInterests(Student& student) {

    printSection("STEP 4 - Select Interests");

    vector<string> interests = {
        "Artificial Intelligence", "Cybersecurity",
        "Data Science", "Software Development",
        "Networks", "UI/UX Design",
        "Cloud Computing", "Game Development"
    };
    for (int i = 0; i < interests.size(); i++) {
        cout << i + 1 << ". " << interests[i] << endl;
    }

    string input = getInput("\nEnter your choices: ");
    stringstream ss(input);

    int choice;
    while (ss >> choice) {
        if (choice >= 1 && choice <= interests.size()) {
            student.addInterest(interests[choice - 1]);
        }
    }
}
void showRecommendations(const vector<RecommendationEntry>& results) {

    printSection("TOP RECOMMENDATIONS");

    for (int i = 0; i < results.size() && i < 5; i++) {

        const auto& r = results[i];

        cout << i + 1 << ". " << r.elective.name << endl;

        cout << "   Score: "
             << fixed << setprecision(2)
             << r.totalScore * 100 << "%\n";

        cout << "   Breakdown -> "
             << "Aptitude: " << r.aptitudeContribution * 100 << "%, "
             << "Skills: " << r.skillContribution * 100 << "%, "
             << "Interest: " << r.interestContribution * 100 << "%\n\n";
    }
}
int main(int argc, char* argv[]) {
//argc-> argument count
//argv->argument values(the actual input)
    printBanner();
    string questionFile = (argc > 1) ? argv[1] : "data/questions.txt";
    string electiveFile = (argc > 2) ? argv[2] : "data/electives.txt";
    vector<Question> questions;
    vector<Elective> electives;
    try {
        cout << "Loading data...\n";
        questions = DataLoader::loadQuestions(questionFile);
        electives = DataLoader::loadElectives(electiveFile);
        cout << "Questions loaded: " << questions.size() << endl;
        cout << "Electives loaded: " << electives.size() << endl;
    } catch (exception& e) {
        cout << "Error: " << e.what() << endl;
        return 1;
    }
    printSection("STEP 1 - Student Info");
    string name = getInput("Enter your name: ");
    if (name.empty()) name = "Anonymous";
    Student student(name);
    printSection("STEP 2 - Aptitude Test");
    try {
        QuizEngine quiz(questions);
        AptitudeResult result = quiz.run();
        student.setAptitudeResult(result);

    } catch (exception& e) {
        cout << "Quiz Error: " << e.what() << endl;
        return 1;
    }
    collectSkills(student);
    collectInterests(student);
    student.printProfile();
    RecommendationEngine engine(electives);
    auto results = engine.topN(student, 5);
    showRecommendations(results);
    cout << "\nThank you!\n";
    return 0;
}
// g++ -std=c++17 src/*.cpp -Iinclude -o build/app
// .\build\app