#pragma once

#include "models.h"
#include <string>
#include <vector>

using namespace std;

namespace SmartElective {
class DataLoader {
public:
    static vector<Question> loadQuestions(const string& filepath);
    static vector<Elective> loadElectives(const string& filepath);

private:
    static bool parseQuestion(const string& text, Question& result);
    static bool parseElective(const string& text, Elective& result);
    static string trim(const string& str);
    static vector<string> split(const string& str, char delimiter);
};

} 