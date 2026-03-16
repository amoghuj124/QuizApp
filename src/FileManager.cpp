#include "..\include\FileManager.h"
#include <fstream>
#include <sstream>
#include <iostream>
#include <algorithm>

using namespace std;

FileManager::FileManager(const string& dataDirectory) 
    : dataDir(dataDirectory) {
    initializeDataFiles(dataDirectory);
}

// User file operations
bool FileManager::saveUser(const User& user) {
    string filename = dataDir + "\\users.txt";
    ifstream infile(filename);
    vector<string> lines;
    string line;
    bool userFound = false;

    if (infile.is_open()) {
        while (std::getline(infile, line)) {
            // Skip empty lines and comment lines
            if (!line.empty() && line[0] != '#') {
                User u = User::fromString(line);
                if (u.getUsername() == user.getUsername()) {
                    lines.push_back(user.toString());
                    userFound = true;
                } else {
                    lines.push_back(line);
                }
            }
        }
        infile.close();
    }

    if (!userFound) {
        lines.push_back(user.toString());
    }

    std::ofstream outfile(filename);
    if (outfile.is_open()) {
        for (const auto& l : lines) {
            outfile << l << "\n";
        }
        outfile.close();
        return true;
    }
    return false;
}

User FileManager::loadUser(const string& username) {
    string filename = dataDir + "\\users.txt";
    ifstream infile(filename);
    string line;

    if (infile.is_open()) {
        while (std::getline(infile, line)) {
            if (!line.empty() && line[0] != '#') {
                User u = User::fromString(line);
                if (u.getUsername() == username) {
                    infile.close();
                    return u;
                }
            }
        }
        infile.close();
    }
    return User();
}

vector<User> FileManager::loadAllUsers() {
    vector<User> users;
    string filename = dataDir + "\\users.txt";
    ifstream infile(filename);
    string line;

    if (infile.is_open()) {
        while (std::getline(infile, line)) {
            if (!line.empty() && line[0] != '#') {
                users.push_back(User::fromString(line));
            }
        }
        infile.close();
    }
    return users;
}

bool FileManager::userExists(const string& username) {
    string filename = dataDir + "\\users.txt";
    ifstream infile(filename);
    string line;

    if (infile.is_open()) {
        while (std::getline(infile, line)) {
            if (!line.empty() && line[0] != '#') {
                User u = User::fromString(line);
                if (u.getUsername() == username) {
                    infile.close();
                    return true;
                }
            }
        }
        infile.close();
    }
    return false;
}

bool FileManager::updateUser(const User& user) {
    return saveUser(user);
}

// Quiz file operations
bool FileManager::saveQuiz(const Quiz& quiz) {
    string filename = dataDir + "\\quizzes.txt";
    ifstream infile(filename);
    vector<string> lines;
    string line;
    bool quizFound = false;

    if (infile.is_open()) {
        while (std::getline(infile, line)) {
            if (!line.empty() && line[0] != '#') {
                Quiz q = Quiz::fromString(line);
                if (q.getQuizId() == quiz.getQuizId()) {
                    lines.push_back(quiz.toString());
                    quizFound = true;
                } else {
                    lines.push_back(line);
                }
            }
        }
        infile.close();
    }

    if (!quizFound) {
        lines.push_back(quiz.toString());
    }

    std::ofstream outfile(filename);
    if (outfile.is_open()) {
        for (const auto& l : lines) {
            outfile << l << "\n";
        }
        outfile.close();
        return true;
    }
    return false;
}

Quiz FileManager::loadQuiz(int quizId) {
    string filename = dataDir + "\\quizzes.txt";
    ifstream infile(filename);
    string line;

    if (infile.is_open()) {
        while (std::getline(infile, line)) {
            if (!line.empty() && line[0] != '#') {
                Quiz q = Quiz::fromString(line);
                if (q.getQuizId() == quizId) {
                    infile.close();
                    return q;
                }
            }
        }
        infile.close();
    }
    return Quiz();
}

vector<Quiz> FileManager::loadAllQuizzes() {
    vector<Quiz> quizzes;
    string filename = dataDir + "\\quizzes.txt";
    ifstream infile(filename);
    string line;

    if (infile.is_open()) {
        while (std::getline(infile, line)) {
            if (!line.empty() && line[0] != '#') {
                quizzes.push_back(Quiz::fromString(line));
            }
        }
        infile.close();
    }
    return quizzes;
}

bool FileManager::deleteQuiz(int quizId) {
    string filename = dataDir + "\\quizzes.txt";
    ifstream infile(filename);
    vector<string> lines;
    std::string line;

    if (infile.is_open()) {
        while (std::getline(infile, line)) {
            if (!line.empty() && line[0] != '#') {
                Quiz q = Quiz::fromString(line);
                if (q.getQuizId() != quizId) {
                    lines.push_back(line);
                }
            }
        }
        infile.close();
    }

    std::ofstream outfile(filename);
    if (outfile.is_open()) {
        for (const auto& l : lines) {
            outfile << l << "\n";
        }
        outfile.close();
        return true;
    }
    return false;
}

bool FileManager::updateQuiz(const Quiz& quiz) {
    return saveQuiz(quiz);
}

int FileManager::getNextQuizId() {
    std::vector<Quiz> quizzes = loadAllQuizzes();
    int maxId = 0;
    for (const auto& q : quizzes) {
        if (q.getQuizId() > maxId) {
            maxId = q.getQuizId();
        }
    }
    return maxId + 1;
}

// Question file operations
bool FileManager::saveQuestion(const Question& question) {
    string filename = dataDir + "\\questions.txt";
    ifstream infile(filename);
    vector<string> lines;
    string line;
    bool questionFound = false;

    if (infile.is_open()) {
        while (std::getline(infile, line)) {
            if (!line.empty() && line[0] != '#') {
                Question q = Question::fromString(line);
                if (q.getQuestionId() == question.getQuestionId()) {
                    lines.push_back(question.toString());
                    questionFound = true;
                } else {
                    lines.push_back(line);
                }
            }
        }
        infile.close();
    }

    if (!questionFound) {
        lines.push_back(question.toString());
    }

    std::ofstream outfile(filename);
    if (outfile.is_open()) {
        for (const auto& l : lines) {
            outfile << l << "\n";
        }
        outfile.close();
        return true;
    }
    return false;
}

Question FileManager::loadQuestion(int questionId) {
    string filename = dataDir + "\\questions.txt";
    ifstream infile(filename);
    string line;

    if (infile.is_open()) {
        while (std::getline(infile, line)) {
            if (!line.empty() && line[0] != '#') {
                Question q = Question::fromString(line);
                if (q.getQuestionId() == questionId) {
                    infile.close();
                    return q;
                }
            }
        }
        infile.close();
    }
    return Question();
}

vector<Question> FileManager::loadAllQuestions() {
    vector<Question> questions;
    string filename = dataDir + "\\questions.txt";
    ifstream infile(filename);
    string line;

    if (infile.is_open()) {
        while (std::getline(infile, line)) {
            if (!line.empty() && line[0] != '#') {
                questions.push_back(Question::fromString(line));
            }
        }
        infile.close();
    }
    return questions;
}

vector<Question> FileManager::loadQuestionsByQuizId(int quizId) {
    vector<Question> questions;
    string filename = dataDir + "\\questions.txt";
    ifstream infile(filename);
    string line;

    if (infile.is_open()) {
        while (std::getline(infile, line)) {
            if (!line.empty() && line[0] != '#') {
                Question q = Question::fromString(line);
                if (q.getQuizId() == quizId) {
                    questions.push_back(q);
                }
            }
        }
        infile.close();
    }
    return questions;
}

bool FileManager::deleteQuestion(int questionId) {
    string filename = dataDir + "\\questions.txt";
    ifstream infile(filename);
    vector<string> lines;
    std::string line;

    if (infile.is_open()) {
        while (std::getline(infile, line)) {
            if (!line.empty() && line[0] != '#') {
                Question q = Question::fromString(line);
                if (q.getQuestionId() != questionId) {
                    lines.push_back(line);
                }
            }
        }
        infile.close();
    }

    std::ofstream outfile(filename);
    if (outfile.is_open()) {
        for (const auto& l : lines) {
            outfile << l << "\n";
        }
        outfile.close();
        return true;
    }
    return false;
}

bool FileManager::updateQuestion(const Question& question) {
    return saveQuestion(question);
}

int FileManager::getNextQuestionId() {
    std::vector<Question> questions = loadAllQuestions();
    int maxId = 0;
    for (const auto& q : questions) {
        if (q.getQuestionId() > maxId) {
            maxId = q.getQuestionId();
        }
    }
    return maxId + 1;
}

// Attempt file operations
bool FileManager::saveAttempt(const Attempt& attempt) {
    std::string filename = dataDir + "\\attempts.txt";
    std::ofstream outfile(filename, std::ios::app);
    
    if (outfile.is_open()) {
        outfile << attempt.toString() << "\n";
        outfile.close();
        return true;
    }
    return false;
}

Attempt FileManager::loadAttempt(int attemptId) {
    string filename = dataDir + "\\attempts.txt";
    ifstream infile(filename);
    string line;

    if (infile.is_open()) {
        while (std::getline(infile, line)) {
            if (!line.empty() && line[0] != '#') {
                Attempt a = Attempt::fromString(line);
                if (a.getAttemptId() == attemptId) {
                    infile.close();
                    return a;
                }
            }
        }
        infile.close();
    }
    return Attempt();
}

vector<Attempt> FileManager::loadAllAttempts() {
    vector<Attempt> attempts;
    string filename = dataDir + "\\attempts.txt";
    ifstream infile(filename);
    string line;

    if (infile.is_open()) {
        while (std::getline(infile, line)) {
            if (!line.empty() && line[0] != '#') {
                attempts.push_back(Attempt::fromString(line));
            }
        }
        infile.close();
    }
    return attempts;
}

vector<Attempt> FileManager::loadUserAttempts(const string& username) {
    vector<Attempt> attempts;
    string filename = dataDir + "\\attempts.txt";
    ifstream infile(filename);
    string line;

    if (infile.is_open()) {
        while (std::getline(infile, line)) {
            if (!line.empty() && line[0] != '#') {
                Attempt a = Attempt::fromString(line);
                if (a.getUsername() == username) {
                    attempts.push_back(a);
                }
            }
        }
        infile.close();
    }
    return attempts;
}

int FileManager::getNextAttemptId() {
    std::vector<Attempt> attempts = loadAllAttempts();
    int maxId = 0;
    for (const auto& a : attempts) {
        if (a.getAttemptId() > maxId) {
            maxId = a.getAttemptId();
        }
    }
    return maxId + 1;
}

// Utility functions
bool FileManager::fileExists(const string& filename) {
    ifstream f(filename);
    return f.good();
}

void FileManager::initializeDataFiles(const string& dataDir) {
    vector<string> files = {"users.txt", "quizzes.txt", "questions.txt", "attempts.txt"};
    
    for (const auto& file : files) {
        string filepath = dataDir + "\\" + file;
        if (!fileExists(filepath)) {
            ofstream outfile(filepath);
            if (outfile.is_open()) {
                outfile.close();
            }
        }
    }
}
