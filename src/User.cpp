#include "..\include\User.h"
#include <sstream>

using namespace std;

User::User() : username(""), password(""), isAdmin(false) {}

User::User(const string& username, const string& password, bool isAdmin)
    : username(username), password(password), isAdmin(isAdmin) {}

string User::getUsername() const {
    return username;
}

string User::getPassword() const {
    return password;
}

bool User::getIsAdmin() const {
    return isAdmin;
}

void User::setPassword(const string& newPassword) {
    password = newPassword;
}

void User::setIsAdmin(bool admin) {
    isAdmin = admin;
}

bool User::validatePassword(const string& inputPassword) const {
    return password == inputPassword;
}

string User::toString() const {
    return username + "|" + password + "|" + (isAdmin ? "1" : "0");
}

User User::fromString(const std::string& line) {
    std::istringstream iss(line);
    std::string username, password, adminStr;
    
    std::getline(iss, username, '|');
    std::getline(iss, password, '|');
    std::getline(iss, adminStr, '|');
    
    bool isAdmin = (adminStr == "1");
    return User(username, password, isAdmin);
}
