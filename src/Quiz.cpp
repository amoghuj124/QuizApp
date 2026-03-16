#include "..\include\Quiz.h"
#include <sstream>
#include <algorithm>
#include <algorithm>

using namespace std;

Quiz::Quiz() : quizId(0), title(""), description(""), timeLimit(0) {}

Quiz::Quiz(int quizId, const string& title, const string& description, int timeLimit)
    : quizId(quizId), title(title), description(description), timeLimit(timeLimit) {}

int Quiz::getQuizId() const {
    return quizId;
}

string Quiz::getTitle() const {
    return title;
}

string Quiz::getDescription() const {
    return description;
}

vector<int> Quiz::getQuestionIds() const {
    return questionIds;
}

int Quiz::getTimeLimit() const {
    return timeLimit;
}

void Quiz::setTitle(const string& newTitle) {
    title = newTitle;
}

void Quiz::setDescription(const string& newDescription) {
    description = newDescription;
}

void Quiz::setTimeLimit(int seconds) {
    timeLimit = seconds;
}

void Quiz::addQuestion(int questionId) {
    auto it = find(questionIds.begin(), questionIds.end(), questionId);
    if (it == questionIds.end()) {
        questionIds.push_back(questionId);
    }
}

void Quiz::removeQuestion(int questionId) {
    auto it = find(questionIds.begin(), questionIds.end(), questionId);
    if (it != questionIds.end()) {
        questionIds.erase(it);
    }
}

string Quiz::toString() const {
    string result = to_string(quizId) + "|" + title + "|" + description + "|" +
                        to_string(timeLimit) + "|";
    
    for (size_t i = 0; i < questionIds.size(); ++i) {
        result += to_string(questionIds[i]);
        if (i < questionIds.size() - 1) result += ";";
    }
    
    return result;
}

Quiz Quiz::fromString(const string& line) {
    try {
        istringstream iss(line);
        string token;
        
        getline(iss, token, '|');
        if (token.empty()) return Quiz();
        int quizId = stoi(token);
        
        string title;
        getline(iss, title, '|');
        
        string description;
        getline(iss, description, '|');
        
        string timeStr;
        getline(iss, timeStr, '|');
        int timeLimit = 0;
        if (!timeStr.empty()) {
            // Check if it's a number (new format) or question IDs (old format)
            bool isNumber = true;
            for (char c : timeStr) {
                if (!isdigit(c)) {
                    isNumber = false;
                    break;
                }
            }
            if (isNumber) {
                timeLimit = stoi(timeStr);
            }
        }
        
        string questionIdsStr;
        getline(iss, questionIdsStr);
        
        // If questionIdsStr is empty, timeStr might have been the question IDs (old format)
        if (questionIdsStr.empty() && !timeStr.empty()) {
            bool isNumber = true;
            for (char c : timeStr) {
                if (!isdigit(c)) {
                    isNumber = false;
                    break;
                }
            }
            if (!isNumber) {
                questionIdsStr = timeStr;
                timeLimit = 0;
            }
        }
        
        Quiz quiz(quizId, title, description, timeLimit);
        
        if (!questionIdsStr.empty()) {
            istringstream qidStream(questionIdsStr);
            string qidToken;
            while (getline(qidStream, qidToken, ';')) {
                if (!qidToken.empty()) {
                    quiz.addQuestion(stoi(qidToken));
                }
            }
        }
        
        return quiz;
    } catch (const exception&) {
        return Quiz();
    }
}
