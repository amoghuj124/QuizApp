#include "..\include\Question.h"
#include <iostream>
#include <sstream>

using namespace std;

Question::Question() : questionId(0), quizId(0), questionText(""), 
                       questionType(""), correctAnswer(0), points(10) {}

Question::Question(int questionId, int quizId, const string& questionText,
                   const string& questionType, const vector<string>& options,
                   int correctAnswer, int points)
    : questionId(questionId), quizId(quizId), questionText(questionText),
      questionType(questionType), options(options), correctAnswer(correctAnswer), points(points) {}

int Question::getQuestionId() const {
    return questionId;
}

int Question::getQuizId() const {
    return quizId;
}

string Question::getQuestionText() const {
    return questionText;
}

string Question::getQuestionType() const {
    return questionType;
}

vector<string> Question::getOptions() const {
    return options;
}

int Question::getCorrectAnswer() const {
    return correctAnswer;
}

int Question::getPoints() const {
    return points;
}

void Question::setPoints(int newPoints) {
    points = newPoints;
}

void Question::display() const {
    cout << "\nQ: " << questionText << endl;
    for (size_t i = 0; i < options.size(); ++i) {
        cout << (i + 1) << ". " << options[i] << endl;
    }
}

string Question::toString() const {
    string result = to_string(questionId) + "|" +
                        to_string(quizId) + "|" +
                        questionText + "|" +
                        questionType + "|";
    
    for (size_t i = 0; i < options.size(); ++i) {
        result += options[i];
        if (i < options.size() - 1) result += ";";
    }
    result += "|" + to_string(correctAnswer) + "|" + to_string(points);
    
    return result;
}

Question Question::fromString(const string& line) {
    try {
        istringstream iss(line);
        string token;
        
        // Parse: questionId|quizId|questionText|questionType|options|correctAnswer
        getline(iss, token, '|');
        if (token.empty()) return Question();
        int questionId = stoi(token);
        
        getline(iss, token, '|');
        if (token.empty()) return Question();
        int quizId = stoi(token);
        
        string questionText;
        getline(iss, questionText, '|');
        
        string questionType;
        getline(iss, questionType, '|');
        
        string optionsStr;
        getline(iss, optionsStr, '|');
        
        vector<string> options;
        istringstream optStream(optionsStr);
        string opt;
        while (getline(optStream, opt, ';')) {
            options.push_back(opt);
        }
        
        getline(iss, token, '|');
        if (token.empty()) return Question();
        int correctAnswer = stoi(token);
        
        int points = 10; // Default points
        getline(iss, token, '|');
        if (!token.empty()) {
            points = stoi(token);
        }
        
        return Question(questionId, quizId, questionText, questionType, options, correctAnswer, points);
    } catch (const exception&) {
        return Question();
    }
}
