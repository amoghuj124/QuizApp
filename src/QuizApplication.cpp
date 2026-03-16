#include "..\include\QuizApplication.h"
#include "..\include\UserFactory.h"
#include <iostream>
#include <sstream>
#include <algorithm>
#include <iomanip>
#include <map>
#include <chrono>
#include <thread>
#include <atomic>

using namespace std;

QuizApplication::QuizApplication(const string& dataDir)
    : fileManager(dataDir), currentUser(), isLoggedIn(false) {
    // Create hardcoded admin account if it doesn't exist
    if (!fileManager.userExists("admin")) {
        User adminUser("admin", "a", true);
        fileManager.saveUser(adminUser);
    }
}

// Template specializations must be defined before use
template<>
int QuizApplication::getUserInput<int>(const string& prompt) {
    cout << prompt;
    int value = 0;
    int attempts = 0;
    const int MAX_ATTEMPTS = 5;
    
    while (attempts < MAX_ATTEMPTS) {
        if (!(cin >> value)) {
            if (cin.eof()) {
                cerr << "End of input reached" << endl;
                return 0;
            }
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Invalid input! Please enter a number: ";
            attempts++;
        } else {
            cin.ignore(10000, '\n');
            return value;
        }
    }
    
    cerr << "Maximum input attempts exceeded" << endl;
    return 0;
}

template<>
string QuizApplication::getUserInput<string>(const string& prompt) {
    cout << prompt;
    string value;
    getline(cin, value);
    return value;
}

void QuizApplication::run() {
    while (true) {
        if (!isLoggedIn) {
            displayMainMenu();
        } else {
            if (currentUser.getIsAdmin()) {
                displayAdminMenu();
            } else {
                displayUserMenu();
            }
        }
    }
}

void QuizApplication::displayMainMenu() {
    clearScreen();
    cout << "========================================" << endl;
    cout << "   Welcome to Quiz Application" << endl;
    cout << "========================================" << endl;
    cout << "1. Login" << endl;
    cout << "2. Register" << endl;
    cout << "3. Exit" << endl;
    cout << "========================================" << endl;

    int choice = getUserInput<int>("Enter your choice: ");

    switch (choice) {
        case 1:
            loginUser();
            break;
        case 2:
            registerUser();
            break;
        case 3:
            cout << "Thank you for using Quiz Application. Goodbye!" << endl;
            exit(0);
        default:
            cout << "Invalid choice! Please try again." << endl;
            pauseScreen();
    }
}

void QuizApplication::loginUser() {
    clearScreen();
    cout << "========================================" << endl;
    cout << "   User Login" << endl;
    cout << "========================================" << endl;

    string username = getUserInput<string>("Enter username: ");

    if (!fileManager.userExists(username)) {
        cout << "User does not exist!" << endl;
        pauseScreen();
        return;
    }

    User user = fileManager.loadUser(username);
    string password = getUserInput<string>("Enter password: ");

    if (user.validatePassword(password)) {
        currentUser = user;
        isLoggedIn = true;
        std::cout << "Login successful! Welcome, " << username << "!" << std::endl;
        pauseScreen();
    } else {
        std::cout << "Incorrect password!" << std::endl;
        pauseScreen();
    }
}

void QuizApplication::registerUser() {
    clearScreen();
    std::cout << "========================================" << std::endl;
    std::cout << "   User Registration" << std::endl;
    std::cout << "========================================" << std::endl;

    std::string username = getUserInput<std::string>("Enter username: ");

    if (fileManager.userExists(username)) {
        std::cout << "Username already exists!" << std::endl;
        pauseScreen();
        return;
    }

    std::string password = getUserInput<std::string>("Enter password: ");
    std::string confirmPassword = getUserInput<std::string>("Confirm password: ");

    if (password != confirmPassword) {
        std::cout << "Passwords do not match!" << std::endl;
        pauseScreen();
        return;
    }

    // All new registrations are regular users (not admin)
    User newUser(username, password, false);
    if (fileManager.saveUser(newUser)) {
        std::cout << "Registration successful! You can now login as a regular user." << std::endl;
    } else {
        std::cout << "Registration failed. Please try again." << std::endl;
    }
    pauseScreen();
}

void QuizApplication::logout() {
    isLoggedIn = false;
    currentUser = User();
    std::cout << "Logged out successfully." << std::endl;
    pauseScreen();
}

void QuizApplication::displayUserMenu() {
    clearScreen();
    cout << "========================================" << endl;
    cout << "   User Menu - Welcome " << currentUser.getUsername() << endl;
    cout << "========================================" << endl;
    cout << "1. Take a Quiz" << endl;
    cout << "2. View Progress" << endl;
    cout << "3. View Leaderboard" << endl;
    cout << "4. Logout" << endl;
    cout << "========================================" << endl;

    int choice = getUserInput<int>("Enter your choice: ");

    switch (choice) {
        case 1:
            takeQuiz();
            break;
        case 2:
            viewProgress();
            break;
        case 3:
            viewLeaderboard();
            break;
        case 4:
            logout();
            break;
        default:
            cout << "Invalid choice! Please try again." << endl;
            pauseScreen();
    }
}

void QuizApplication::takeQuiz() {
    clearScreen();
    cout << "========================================" << endl;
    cout << "   Available Quizzes" << endl;
    cout << "========================================" << endl;

    vector<Quiz> quizzes = fileManager.loadAllQuizzes();

    if (quizzes.empty()) {
        cout << "No quizzes available." << endl;
        pauseScreen();
        return;
    }

    for (size_t i = 0; i < quizzes.size(); ++i) {
        cout << (i + 1) << ". " << quizzes[i].getTitle() << " - " 
                  << quizzes[i].getDescription() << endl;
    }

    int quizChoice = getUserInput<int>("Select a quiz (0 to cancel): ");

    if (quizChoice == 0 || quizChoice < 1 || quizChoice > static_cast<int>(quizzes.size())) {
        return;
    }

    Quiz selectedQuiz = quizzes[quizChoice - 1];
    vector<Question> questions = fileManager.loadQuestionsByQuizId(selectedQuiz.getQuizId());

    if (questions.empty()) {
        cout << "This quiz has no questions." << endl;
        pauseScreen();
        return;
    }

    vector<int> userAnswers;
    int correctCount = 0;
    int totalPointsEarned = 0;

    clearScreen();
    cout << "========================================" << endl;
    cout << "   Quiz: " << selectedQuiz.getTitle() << endl;
    cout << "========================================" << endl;
    cout << "Total Questions: " << questions.size() << endl;
    
    // Check for time limit
    int timeLimit = selectedQuiz.getTimeLimit();
    bool hasTimeLimit = (timeLimit > 0);
    if (hasTimeLimit) {
        cout << "Time Limit: " << timeLimit << " seconds" << endl;
    }
    cout << "========================================\n" << endl;

    auto startTime = chrono::steady_clock::now();
    
    for (size_t i = 0; i < questions.size(); ++i) {
        // Check if time limit exceeded
        if (hasTimeLimit) {
            auto currentTime = chrono::steady_clock::now();
            auto elapsed = chrono::duration_cast<chrono::seconds>(currentTime - startTime).count();
            int remaining = timeLimit - static_cast<int>(elapsed);
            
            if (remaining <= 0) {
                cout << "\nTime's up! Submitting your answers..." << endl;
                break;
            }
            
            cout << "Time remaining: " << remaining << " seconds | ";
        }
        
        cout << "Question " << (i + 1) << " of " << questions.size() 
                  << " (" << questions[i].getPoints() << " points)" << endl;
        questions[i].display();

        int answer = getUserInput<int>("Your answer (1-" + to_string(questions[i].getOptions().size()) + "): ");

        // Validate answer
        if (answer < 1 || answer > static_cast<int>(questions[i].getOptions().size())) {
            cout << "Invalid answer! Skipping..." << endl;
            userAnswers.push_back(0);
        } else {
            userAnswers.push_back(answer - 1); // Convert to 0-based index
            if (answer - 1 == questions[i].getCorrectAnswer()) {
                correctCount++;
                totalPointsEarned += questions[i].getPoints();
            }
        }
        cout << endl;
    }

    clearScreen();
    cout << "========================================" << endl;
    cout << "   Quiz Results" << endl;
    cout << "========================================" << endl;
    cout << "Quiz: " << selectedQuiz.getTitle() << endl;
    cout << "Score: " << correctCount << " / " << questions.size() << endl;
    cout << "Points Earned: " << totalPointsEarned << " points" << endl;
    cout << "Percentage: " << fixed << setprecision(2) 
              << (static_cast<double>(correctCount) / questions.size()) * 100.0 << "%" << endl;
    cout << "\n--- Correct Answers ---" << endl;
    for (size_t i = 0; i < questions.size(); ++i) {
        cout << "Q" << (i + 1) << ": " << questions[i].getOptions()[questions[i].getCorrectAnswer()] << endl;
    }
    cout << "========================================" << endl;

    // Save attempt
    Attempt attempt(fileManager.getNextAttemptId(), currentUser.getUsername(), 
                   selectedQuiz.getQuizId(), userAnswers, correctCount, questions.size(), totalPointsEarned);
    fileManager.saveAttempt(attempt);

    cout << "Results saved to your profile." << endl;
    pauseScreen();
}

void QuizApplication::viewProgress() {
    clearScreen();
    std::cout << "========================================" << std::endl;
    std::cout << "   Your Progress" << std::endl;
    std::cout << "========================================" << std::endl;

    std::vector<Attempt> attempts = fileManager.loadUserAttempts(currentUser.getUsername());

    if (attempts.empty()) {
        std::cout << "You haven't taken any quizzes yet." << std::endl;
        pauseScreen();
        return;
    }

    std::cout << "Quiz Attempts: " << std::endl;
    for (const auto& attempt : attempts) {
        Quiz quiz = fileManager.loadQuiz(attempt.getQuizId());
        std::cout << "\nQuiz: " << quiz.getTitle() << std::endl;
        std::cout << "Score: " << attempt.getScore() << " / " << attempt.getTotalQuestions() << std::endl;
        std::cout << "Points Earned: " << attempt.getTotalPoints() << " points" << std::endl;
        std::cout << "Percentage: " << std::fixed << std::setprecision(2) << attempt.getPercentage() << "%" << std::endl;
    }
    std::cout << "\n========================================" << std::endl;
    pauseScreen();
}

void QuizApplication::viewLeaderboard() {
    clearScreen();
    std::cout << "========================================" << std::endl;
    std::cout << "   Leaderboard - Top Players" << std::endl;
    std::cout << "========================================" << std::endl;

    std::vector<Attempt> allAttempts = fileManager.loadAllAttempts();

    if (allAttempts.empty()) {
        std::cout << "No quiz attempts yet. Be the first to play!" << std::endl;
        pauseScreen();
        return;
    }

    // Calculate total points per user
    std::map<std::string, int> userPoints;
    for (const auto& attempt : allAttempts) {
        userPoints[attempt.getUsername()] += attempt.getTotalPoints();
    }

    // Sort by points (descending)
    vector<pair<string, int>> leaderboard(userPoints.begin(), userPoints.end());
    struct PointsComparator {
        bool operator()(const pair<string, int>& a, const pair<string, int>& b) const {
            return a.second > b.second;
        }
    };
    sort(leaderboard.begin(), leaderboard.end(), PointsComparator());

    // Display leaderboard
    std::cout << std::left << std::setw(5) << "Rank" 
              << std::setw(20) << "Username" 
              << std::setw(10) << "Points" << std::endl;
    std::cout << "----------------------------------------" << std::endl;

    for (size_t i = 0; i < leaderboard.size(); ++i) {
        std::cout << std::left << std::setw(5) << (i + 1) 
                  << std::setw(20) << leaderboard[i].first 
                  << std::setw(10) << leaderboard[i].second << std::endl;
    }

    std::cout << "========================================" << std::endl;
    pauseScreen();
}

void QuizApplication::displayAdminMenu() {
    clearScreen();
    std::cout << "========================================" << std::endl;
    std::cout << "   Admin Menu - Welcome " << currentUser.getUsername() << std::endl;
    std::cout << "========================================" << std::endl;
    std::cout << "1. Manage Quizzes" << std::endl;
    std::cout << "2. Manage Questions" << std::endl;
    std::cout << "3. Take a Quiz" << std::endl;
    std::cout << "4. View Progress" << std::endl;
    std::cout << "5. Logout" << std::endl;
    std::cout << "========================================" << std::endl;

    int choice = getUserInput<int>("Enter your choice: ");

    switch (choice) {
        case 1:
            manageQuizzes();
            break;
        case 2:
            manageQuestions();
            break;
        case 3:
            takeQuiz();
            break;
        case 4:
            viewProgress();
            break;
        case 5:
            logout();
            break;
        default:
            std::cout << "Invalid choice! Please try again." << std::endl;
            pauseScreen();
    }
}

void QuizApplication::manageQuizzes() {
    clearScreen();
    std::cout << "========================================" << std::endl;
    std::cout << "   Manage Quizzes" << std::endl;
    std::cout << "========================================" << std::endl;
    std::cout << "1. Add New Quiz" << std::endl;
    std::cout << "2. Edit Quiz" << std::endl;
    std::cout << "3. Delete Quiz" << std::endl;
    std::cout << "4. View All Quizzes" << std::endl;
    std::cout << "5. Back to Menu" << std::endl;
    std::cout << "========================================" << std::endl;

    int choice = getUserInput<int>("Enter your choice: ");

    switch (choice) {
        case 1:
            addQuiz();
            break;
        case 2:
            editQuiz();
            break;
        case 3:
            deleteQuiz();
            break;
        case 4: {
            clearScreen();
            std::vector<Quiz> quizzes = fileManager.loadAllQuizzes();
            std::cout << "========================================" << std::endl;
            std::cout << "   All Quizzes" << std::endl;
            std::cout << "========================================" << std::endl;
            if (quizzes.empty()) {
                std::cout << "No quizzes available." << std::endl;
            } else {
                for (const auto& quiz : quizzes) {
                    std::cout << "ID: " << quiz.getQuizId() << " | " << quiz.getTitle() 
                              << " | " << quiz.getDescription() << std::endl;
                }
            }
            std::cout << "========================================" << std::endl;
            pauseScreen();
            break;
        }
        case 5:
            break;
        default:
            std::cout << "Invalid choice! Please try again." << std::endl;
            pauseScreen();
    }
}

void QuizApplication::addQuiz() {
    clearScreen();
    std::cout << "========================================" << std::endl;
    std::cout << "   Add New Quiz" << std::endl;
    std::cout << "========================================" << std::endl;

    std::string title = getUserInput<std::string>("Enter quiz title: ");
    std::string description = getUserInput<std::string>("Enter quiz description: ");
    int timeLimit = getUserInput<int>("Enter time limit in seconds (0 for no limit): ");

    int quizId = fileManager.getNextQuizId();
    Quiz newQuiz(quizId, title, description, timeLimit);

    if (fileManager.saveQuiz(newQuiz)) {
        std::cout << "Quiz added successfully with ID: " << quizId << std::endl;
    } else {
        std::cout << "Failed to add quiz." << std::endl;
    }
    pauseScreen();
}

void QuizApplication::editQuiz() {
    clearScreen();
    std::cout << "========================================" << std::endl;
    std::cout << "   Edit Quiz" << std::endl;
    std::cout << "========================================" << std::endl;

    int quizId = getUserInput<int>("Enter quiz ID to edit: ");
    Quiz quiz = fileManager.loadQuiz(quizId);

    if (quiz.getQuizId() == 0) {
        std::cout << "Quiz not found!" << std::endl;
        pauseScreen();
        return;
    }

    std::string newTitle = getUserInput<std::string>("Enter new title (current: " + quiz.getTitle() + "): ");
    std::string newDescription = getUserInput<std::string>("Enter new description (current: " + quiz.getDescription() + "): ");

    quiz.setTitle(newTitle);
    quiz.setDescription(newDescription);

    if (fileManager.updateQuiz(quiz)) {
        std::cout << "Quiz updated successfully." << std::endl;
    } else {
        std::cout << "Failed to update quiz." << std::endl;
    }
    pauseScreen();
}

void QuizApplication::deleteQuiz() {
    clearScreen();
    std::cout << "========================================" << std::endl;
    std::cout << "   Delete Quiz" << std::endl;
    std::cout << "========================================" << std::endl;

    int quizId = getUserInput<int>("Enter quiz ID to delete: ");

    if (fileManager.deleteQuiz(quizId)) {
        std::cout << "Quiz deleted successfully." << std::endl;
    } else {
        std::cout << "Failed to delete quiz." << std::endl;
    }
    pauseScreen();
}

void QuizApplication::manageQuestions() {
    clearScreen();
    std::cout << "========================================" << std::endl;
    std::cout << "   Manage Questions" << std::endl;
    std::cout << "========================================" << std::endl;
    std::cout << "1. Add New Question" << std::endl;
    std::cout << "2. Edit Question" << std::endl;
    std::cout << "3. Delete Question" << std::endl;
    std::cout << "4. Back to Menu" << std::endl;
    std::cout << "========================================" << std::endl;

    int choice = getUserInput<int>("Enter your choice: ");

    switch (choice) {
        case 1:
            addQuestion();
            break;
        case 2:
            editQuestion();
            break;
        case 3:
            deleteQuestion();
            break;
        case 4:
            break;
        default:
            std::cout << "Invalid choice! Please try again." << std::endl;
            pauseScreen();
    }
}

void QuizApplication::addQuestion() {
    clearScreen();
    std::cout << "========================================" << std::endl;
    std::cout << "   Add New Question" << std::endl;
    std::cout << "========================================" << std::endl;

    int quizId = getUserInput<int>("Enter quiz ID: ");
    Quiz quiz = fileManager.loadQuiz(quizId);

    if (quiz.getQuizId() == 0) {
        std::cout << "Quiz not found!" << std::endl;
        pauseScreen();
        return;
    }

    std::string questionText = getUserInput<std::string>("Enter question text: ");
    std::cout << "Question type:" << std::endl;
    std::cout << "1. Multiple Choice" << std::endl;
    std::cout << "2. True/False" << std::endl;
    int typeChoice = getUserInput<int>("Select type: ");

    std::string questionType = (typeChoice == 2) ? "TRUE_FALSE" : "MULTIPLE_CHOICE";
    std::vector<std::string> options;
    int numOptions = (typeChoice == 2) ? 2 : getUserInput<int>("Enter number of options: ");

    for (int i = 0; i < numOptions; ++i) {
        std::string option = getUserInput<std::string>("Option " + std::to_string(i + 1) + ": ");
        if (typeChoice == 2) {
            options.push_back((i == 0) ? "True" : "False");
        } else {
            options.push_back(option);
        }
    }

    int correctAnswer = getUserInput<int>("Correct answer number (1-" + std::to_string(numOptions) + "): ") - 1;

    if (correctAnswer < 0 || correctAnswer >= numOptions) {
        std::cout << "Invalid correct answer!" << std::endl;
        pauseScreen();
        return;
    }

    int points = getUserInput<int>("Points for this question (default 10): ");
    if (points <= 0) points = 10;

    int questionId = fileManager.getNextQuestionId();
    Question newQuestion(questionId, quizId, questionText, questionType, options, correctAnswer, points);

    if (fileManager.saveQuestion(newQuestion)) {
        quiz.addQuestion(questionId);
        fileManager.updateQuiz(quiz);
        std::cout << "Question added successfully with ID: " << questionId << std::endl;
    } else {
        std::cout << "Failed to add question." << std::endl;
    }
    pauseScreen();
}

void QuizApplication::editQuestion() {
    clearScreen();
    std::cout << "========================================" << std::endl;
    std::cout << "   Edit Question" << std::endl;
    std::cout << "========================================" << std::endl;

    int questionId = getUserInput<int>("Enter question ID to edit: ");
    Question question = fileManager.loadQuestion(questionId);

    if (question.getQuestionId() == 0) {
        std::cout << "Question not found!" << std::endl;
        pauseScreen();
        return;
    }

    std::string newQuestionText = getUserInput<std::string>("Enter new question text (current: " + question.getQuestionText() + "): ");
    int newCorrectAnswer = getUserInput<int>("Enter correct answer number (1-" + std::to_string(question.getOptions().size()) + "): ") - 1;

    if (newCorrectAnswer < 0 || newCorrectAnswer >= static_cast<int>(question.getOptions().size())) {
        std::cout << "Invalid correct answer!" << std::endl;
        pauseScreen();
        return;
    }

    int newPoints = getUserInput<int>("Enter points (current: " + std::to_string(question.getPoints()) + ", default 10): ");
    if (newPoints <= 0) newPoints = question.getPoints();

    Question updatedQuestion(question.getQuestionId(), question.getQuizId(), newQuestionText,
                            question.getQuestionType(), question.getOptions(), newCorrectAnswer, newPoints);

    if (fileManager.updateQuestion(updatedQuestion)) {
        std::cout << "Question updated successfully." << std::endl;
    } else {
        std::cout << "Failed to update question." << std::endl;
    }
    pauseScreen();
}

void QuizApplication::deleteQuestion() {
    clearScreen();
    std::cout << "========================================" << std::endl;
    std::cout << "   Delete Question" << std::endl;
    std::cout << "========================================" << std::endl;

    int questionId = getUserInput<int>("Enter question ID to delete: ");
    Question question = fileManager.loadQuestion(questionId);

    if (question.getQuestionId() == 0) {
        std::cout << "Question not found!" << std::endl;
        pauseScreen();
        return;
    }

    if (fileManager.deleteQuestion(questionId)) {
        // Also remove from quiz
        Quiz quiz = fileManager.loadQuiz(question.getQuizId());
        quiz.removeQuestion(questionId);
        fileManager.updateQuiz(quiz);
        std::cout << "Question deleted successfully." << std::endl;
    } else {
        std::cout << "Failed to delete question." << std::endl;
    }
    pauseScreen();
}

void QuizApplication::clearScreen() {
    system("cls");
}

void QuizApplication::pauseScreen() {
    cout << "\nPress Enter to continue...";
    string dummy;
    if (!getline(cin, dummy) && cin.eof()) {
        // Input reached EOF, just continue
    }
}
