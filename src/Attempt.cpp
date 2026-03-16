#include "..\include\Attempt.h"
#include <sstream>
#include <ctime>
#include <iomanip>
#include <algorithm>

using namespace std;

Attempt::Attempt() : attemptId(0), username(""), quizId(0), score(0), 
                     totalQuestions(0), totalPoints(0), attemptDate(time(nullptr)) {}

Attempt::Attempt(int attemptId, const string& username, int quizId,
                 const vector<int>& userAnswers, int score, int totalQuestions, int totalPoints)
    : attemptId(attemptId), username(username), quizId(quizId),
      userAnswers(userAnswers), score(score), totalQuestions(totalQuestions),
      totalPoints(totalPoints), attemptDate(time(nullptr)) {}

int Attempt::getAttemptId() const {
    return attemptId;
}

string Attempt::getUsername() const {
    return username;
}

int Attempt::getQuizId() const {
    return quizId;
}

vector<int> Attempt::getUserAnswers() const {
    return userAnswers;
}

int Attempt::getScore() const {
    return score;
}

int Attempt::getTotalQuestions() const {
    return totalQuestions;
}

int Attempt::getTotalPoints() const {
    return totalPoints;
}

time_t Attempt::getAttemptDate() const {
    return attemptDate;
}

void Attempt::setAttemptDate(time_t date) {
    attemptDate = date;
}

double Attempt::getPercentage() const {
    if (totalQuestions == 0) return 0.0;
    return (static_cast<double>(score) / totalQuestions) * 100.0;
}

string Attempt::toString() const {
    std::string result = std::to_string(attemptId) + "|" +
                        username + "|" +
                        std::to_string(quizId) + "|";
    
    for (size_t i = 0; i < userAnswers.size(); ++i) {
        result += std::to_string(userAnswers[i]);
        if (i < userAnswers.size() - 1) result += ";";
    }
    
    result += "|" + std::to_string(score) + "|" +
              std::to_string(totalQuestions) + "|" +
              std::to_string(totalPoints) + "|" +
              std::to_string(attemptDate);
    
    return result;
}

Attempt Attempt::fromString(const string& line) {
    try {
        // Count total pipes to determine format
        // Old format: 5 pipes (6 fields) - attemptId|username|quizId|answers|score|timestamp
        // New format: 7 pipes (8 fields) - attemptId|username|quizId|answers|score|totalQuestions|totalPoints|timestamp
        size_t pipeCount = std::count(line.begin(), line.end(), '|');
        
istringstream iss(line);
    string token;
        
getline(iss, token, '|');
    if (token.empty()) return Attempt();
    int attemptId = stoi(token);
        
string username;
    getline(iss, username, '|');
        
getline(iss, token, '|');
    if (token.empty()) return Attempt();
    int quizId = stoi(token);
        
        std::string answersStr;
        std::getline(iss, answersStr, '|');
        
        std::vector<int> userAnswers;
        if (!answersStr.empty()) {
            std::istringstream ansStream(answersStr);
            std::string ansToken;
            while (std::getline(ansStream, ansToken, ';')) {
                if (!ansToken.empty()) {
                    userAnswers.push_back(std::stoi(ansToken));
                }
            }
        }
        
getline(iss, token, '|');
    if (token.empty()) return Attempt();
    int score = stoi(token);
        
        int totalQuestions = 0;
        int totalPoints = 0;
        std::time_t parsedDate = std::time(nullptr);
        
        if (pipeCount == 5) {
            // Old format: attemptId|username|quizId|answers|score|timestamp (6 fields)
            std::getline(iss, token, '|');
            if (!token.empty()) {
                parsedDate = std::stoll(token);
            }
            totalQuestions = static_cast<int>(userAnswers.size());
            totalPoints = score * 10; // Estimate: 10 points per correct answer
        } else {
            // New format: attemptId|username|quizId|answers|score|totalQuestions|totalPoints|timestamp (8 fields)
            std::getline(iss, token, '|');
            if (!token.empty()) {
                totalQuestions = std::stoi(token);
            }
            std::getline(iss, token, '|');
            if (!token.empty()) {
                totalPoints = std::stoi(token);
            }
            std::getline(iss, token, '|');
            if (!token.empty()) {
                parsedDate = std::stoll(token);
            }
        }
        
        Attempt attempt(attemptId, username, quizId, userAnswers, score, totalQuestions, totalPoints);
        attempt.setAttemptDate(parsedDate);
        return attempt;
    } catch (const exception&) {
        return Attempt();
    }
}
