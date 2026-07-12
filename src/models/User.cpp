#include "../../include/models/User.h"

User::User(int id,
           const std::string& username,
           const std::string& password)
    : id(id),
      username(username),
      password(password)
{
}

int User::getId() const {
    return id;
}

std::string User::getUsername() const {
    return username;
}

bool User::verifyPassword(const std::string& password) const {
    return this->password == password;
}

std::string User::getPassword() const
{
    return password;
}