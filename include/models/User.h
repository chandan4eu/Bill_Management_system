#pragma once

#include <string>
#include "../enums/Role.h"
#include "../interfaces/IEntity.h"

class User : public IEntity {
private:
    int id;
    std::string username;
    std::string password;

public:
    User(int id,
         const std::string& username,
         const std::string& password);

    virtual ~User() = default;

    int getId() const;

    std::string getUsername() const;

    bool verifyPassword(const std::string& password) const;
    std::string getPassword() const;

    virtual Role getRole() const = 0;
};