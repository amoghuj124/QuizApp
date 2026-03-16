#ifndef USERFACTORY_H
#define USERFACTORY_H

#include "User.h"
#include <string>
#include <vector>

class UserFactory {
public:
    enum class UserType {
        REGULAR,
        ADMIN
    };

    // Factory method to create users
    static User createUser(const std::string& username, const std::string& password, UserType type = UserType::REGULAR);
    
    // Create user from stored data (for loading from file)
    static User createUserFromString(const std::string& line);
    
    // Validate user credentials
    static bool validateCredentials(const std::string& username, const std::string& password);
    
    // Get user type from string
    static UserType getUserTypeFromString(const std::string& typeStr);
    
    // Get string representation of user type
    static std::string getUserTypeString(UserType type);
};

#endif
