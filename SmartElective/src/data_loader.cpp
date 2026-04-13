#include "data_loader.h"
#include <fstream>
#include <sstream>
#include <iostream>
#include <stdexcept>
#include <algorithm>
#include <cctype>
using namespace std;
namespace SmartElective {
vector<Question> DataLoader::loadQuestions(const string& filepath) {

    ifstream file(filepath);
    if (!file.is_open()) {
        throw runtime_error("Cannot open questions file: " + filepath);
    }
    vector<Question> questions;
    string line, block;
    int lineNumber = 0;
    int blockStart = 0;
    auto processBlock = [&]() {
        if (block.empty()) return;
        Question q;
        if (parseQuestion(block, q)) {
            questions.push_back(q);
        } else {
            cerr << "Warning: Invalid question near line "
                 << blockStart << endl;
        }
        block.clear();
    };

    while (getline(file, line)) {
        lineNumber++;
        // Ignore comments
        if (!line.empty() && line[0] == '#') continue;
        if (trim(line).empty()) {
            processBlock();
            blockStart = lineNumber + 1;
        } else {
            block += line + "\n";
        }
    }

    processBlock(); 

    if (questions.empty()) {
        throw runtime_error("No valid questions found.");
    }

    return questions;
}
vector<Elective> DataLoader::loadElectives(const string& filepath) {

    ifstream file(filepath);
    if (!file.is_open()) {
        throw runtime_error("Cannot open electives file: " + filepath);
    }

    vector<Elective> electives;
    string line, block;

    int lineNumber = 0;
    int blockStart = 0;

    auto processBlock = [&]() {

        if (block.empty()) return;

        Elective e;
        if (parseElective(block, e)) {
            electives.push_back(e);
        } else {
            cerr << "Warning: Invalid elective near line "
                 << blockStart << endl;
        }

        block.clear();
    };

    while (getline(file, line)) {

        lineNumber++;

        if (!line.empty() && line[0] == '#') continue;

        if (trim(line).empty()) {
            processBlock();
            blockStart = lineNumber + 1;
        } else {
            block += line + "\n";
        }
    }

    processBlock();

    if (electives.empty()) {
        throw runtime_error("No valid electives found.");
    }

    return electives;
}
bool DataLoader::parseQuestion(const string& block, Question& q) {

    istringstream ss(block);//convert block into stream
    string line;
    bool hasCategory = false;
    bool hasText = false;
    bool hasAnswer = false;

    while (getline(ss, line)) {

        line = trim(line);
        if (line.empty()) continue;

        int pos = line.find(':');
        if (pos == string::npos) continue;

        string key = trim(line.substr(0, pos));
        string value = trim(line.substr(pos + 1));

        if (key == "CATEGORY") {
            q.category = stringToCategory(value);
            hasCategory = true;
        }
        else if (key == "TEXT") {
            q.text = value;
            hasText = true;
        }
        else if (key == "OPT") {
            q.options.push_back(value);
        }
        else if (key == "ANS") {
            try {
                q.correctOption = stoi(value) - 1;
                hasAnswer = true;
            } catch (...) {
                return false;
            }
        }
    }
    if (!hasCategory || !hasText || !hasAnswer) return false;
    if (q.options.size() < 2) return false;
    if (q.correctOption < 0 || q.correctOption >= q.options.size()) return false;

    return true;
}
bool DataLoader::parseElective(const string& block, Elective& e) {

    istringstream ss(block);
    string line;

    bool hasName = false;

    while (getline(ss, line)) {

        line = trim(line);
        if (line.empty()) continue;

        int pos = line.find(':');
        if (pos == string::npos) continue;

        string key = trim(line.substr(0, pos));
        string value = trim(line.substr(pos + 1));

        if (key == "NAME") {
            e.name = value;
            hasName = true;
        }
        else if (key == "DESC") {
            e.description = value;
        }
        else if (key == "WEIGHT") {

            vector<string> parts = split(value, ':');
            if (parts.size() < 2) continue;

            try {
                Category cat = stringToCategory(trim(parts[0]));
                float weight = stof(trim(parts[1]));
                e.weightProfile[cat] = weight;
            } catch (...) {}
        }
        else if (key == "SKILL") {

            vector<string> parts = split(value, ':');
            if (parts.size() < 2) continue;

            try {
                string skill = trim(parts[0]);
                int level = stoi(trim(parts[1]));
                e.skillRequirements[skill] = level;
            } catch (...) {}
        }
        else if (key == "INTEREST") {
            e.relatedInterests.push_back(value);
        }
    }

    return hasName && !e.weightProfile.empty();
}
string DataLoader::trim(const string& s) {

    int start = 0;
    int end = s.length() - 1;

    while (start <= end && isspace(s[start])) start++;
    while (end >= start && isspace(s[end])) end--;

    return (start <= end) ? s.substr(start, end - start + 1) : "";
}
vector<string> DataLoader::split(const string& s, char delim) {

    vector<string> result;
    string token;
    istringstream ss(s);

    while (getline(ss, token, delim)) {
        result.push_back(token);
    }

    return result;
}

} 