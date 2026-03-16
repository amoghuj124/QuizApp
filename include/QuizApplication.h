#ifndef QUIZAPPLICATION_H
#define QUIZAPPLICATION_H

#include "User.h"
#include "Quiz.h"
#include "Question.h"
#include "Attempt.h"
#include "FileManager.h"
#include "UserFactory.h"
#include <string>
#include <vector>

class QuizApplication {
private:
    FileManager fileManager;
    User currentUser;
    bool isLoggedIn;

    // Authentication methods
    void loginUser();
    void registerUser();
    void logout();

    // User menu methods
    void displayUserMenu();
    void takeQuiz();
    void viewProgress();
    void viewLeaderboard();

    // Admin menu methods
    void displayAdminMenu();
    void manageQuizzes();
    void manageQuestions();
    void addQuiz();
    void editQuiz();
    void deleteQuiz();
    void addQuestion();
    void editQuestion();
    void deleteQuestion();

    // Utility methods
    void clearScreen();
    void pauseScreen();
    template<typename T>
    T getUserInput(const std::string& prompt);

public:
    QuizApplication(const std::string& dataDir);
    void run();
    void displayMainMenu();
};

#endif
