#ifndef QUIZ_H
#define QUIZ_H

#include <string>
#include <vector>

class Quiz {
private:
    int quizId;
    std::string title;
    std::string description;
    std::vector<int> questionIds;
    int timeLimit; // Time limit in seconds (0 = no limit)

public:
    Quiz();
    Quiz(int quizId, const std::string& title, const std::string& description, int timeLimit = 0);

    // Getters
    int getQuizId() const;
    std::string getTitle() const;
    std::string getDescription() const;
    std::vector<int> getQuestionIds() const;
    int getTimeLimit() const;

    // Setters
    void setTitle(const std::string& newTitle);
    void setDescription(const std::string& newDescription);
    void setTimeLimit(int seconds);

    // Question management
    void addQuestion(int questionId);
    void removeQuestion(int questionId);

    // Utility functions
    std::string toString() const;
    static Quiz fromString(const std::string& line);
};

#endif
