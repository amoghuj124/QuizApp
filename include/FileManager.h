#ifndef FILEMANAGER_H
#define FILEMANAGER_H

#include "User.h"
#include "Quiz.h"
#include "Question.h"
#include "Attempt.h"
#include <vector>
#include <string>

class FileManager {
private:
    std::string dataDir;

public:
    FileManager(const std::string& dataDirectory);

    // User file operations
    bool saveUser(const User& user);
    User loadUser(const std::string& username);
    std::vector<User> loadAllUsers();
    bool userExists(const std::string& username);
    bool updateUser(const User& user);

    // Quiz file operations
    bool saveQuiz(const Quiz& quiz);
    Quiz loadQuiz(int quizId);
    std::vector<Quiz> loadAllQuizzes();
    bool deleteQuiz(int quizId);
    bool updateQuiz(const Quiz& quiz);
    int getNextQuizId();

    // Question file operations
    bool saveQuestion(const Question& question);
    Question loadQuestion(int questionId);
    std::vector<Question> loadAllQuestions();
    std::vector<Question> loadQuestionsByQuizId(int quizId);
    bool deleteQuestion(int questionId);
    bool updateQuestion(const Question& question);
    int getNextQuestionId();

    // Attempt file operations
    bool saveAttempt(const Attempt& attempt);
    Attempt loadAttempt(int attemptId);
    std::vector<Attempt> loadAllAttempts();
    std::vector<Attempt> loadUserAttempts(const std::string& username);
    int getNextAttemptId();

    // Utility functions
    static bool fileExists(const std::string& filename);
    static void initializeDataFiles(const std::string& dataDir);
};

#endif
