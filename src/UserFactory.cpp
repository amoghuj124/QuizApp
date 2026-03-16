#include "..\include\UserFactory.h"
#include "..\include\User.h"
#include <sstream>

using namespace std;

User UserFactory::createUser(const std::string& username, const std::string& password, UserType type) {
    bool isAdmin = (type == UserType::ADMIN);
    return User(username, password, isAdmin);
}

User UserFactory::createUserFromString(const std::string& line) {
    return User::fromString(line);
}

bool UserFactory::validateCredentials(const std::string& username, const std::string& password) {
    // Basic validation
    if (username.empty() || password.empty()) {
        return false;
    }
    // Additional validation rules could be added here
    // - Minimum password length
    // - Username format rules, etc.
    return true;
}

UserFactory::UserType UserFactory::getUserTypeFromString(const std::string& typeStr) {
    if (typeStr == "ADMIN" || typeStr == "1") {
        return UserType::ADMIN;
    }
    return UserType::REGULAR;
}

std::string UserFactory::getUserTypeString(UserType type) {
    return (type == UserType::ADMIN) ? "ADMIN" : "REGULAR";
}
