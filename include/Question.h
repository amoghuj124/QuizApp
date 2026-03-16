#ifndef QUESTION_H
#define QUESTION_H

#include <string>
#include <vector>

class Question {
private:
    int questionId;
    int quizId;
    std::string questionText;
    std::string questionType; // "MULTIPLE_CHOICE" or "TRUE_FALSE"
    std::vector<std::string> options;
    int correctAnswer; // Index of correct answer (0-based)
    int points; // Points awarded for correct answer

public:
    Question();
    Question(int questionId, int quizId, const std::string& questionText,
             const std::string& questionType, const std::vector<std::string>& options,
             int correctAnswer, int points = 10);

    // Getters
    int getQuestionId() const;
    int getQuizId() const;
    std::string getQuestionText() const;
    std::string getQuestionType() const;
    std::vector<std::string> getOptions() const;
    int getCorrectAnswer() const;
    int getPoints() const;

    // Setters
    void setPoints(int newPoints);

    // Utility functions
    void display() const;
    std::string toString() const;
    static Question fromString(const std::string& line);
};

#endif
