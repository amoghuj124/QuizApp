#ifndef USER_H
#define USER_H

#include <string>
#include <vector>

class User {
private:
    std::string username;
    std::string password;
    bool isAdmin;

public:
    User();
    User(const std::string& username, const std::string& password, bool isAdmin = false);

    // Getters
    std::string getUsername() const;
    std::string getPassword() const;
    bool getIsAdmin() const;

    // Setters
    void setPassword(const std::string& newPassword);
    void setIsAdmin(bool admin);

    // Utility functions
    bool validatePassword(const std::string& inputPassword) const;
    std::string toString() const;
    static User fromString(const std::string& line);
};

#endif
