#ifndef ATTEMPT_H
#define ATTEMPT_H

#include <string>
#include <vector>
#include <ctime>

class Attempt {
private:
    int attemptId;
    std::string username;
    int quizId;
    std::vector<int> userAnswers;
    int score;
    int totalQuestions;
    int totalPoints; // Total points earned in this attempt
    std::time_t attemptDate;

public:
    Attempt();
    Attempt(int attemptId, const std::string& username, int quizId,
            const std::vector<int>& userAnswers, int score, int totalQuestions, int totalPoints = 0);

    // Getters
    int getAttemptId() const;
    std::string getUsername() const;
    int getQuizId() const;
    std::vector<int> getUserAnswers() const;
    int getScore() const;
    int getTotalQuestions() const;
    int getTotalPoints() const;
    std::time_t getAttemptDate() const;

    // Setters
    void setAttemptDate(std::time_t date);

    // Utility functions
    double getPercentage() const;
    std::string toString() const;
    static Attempt fromString(const std::string& line);
};

#endif
