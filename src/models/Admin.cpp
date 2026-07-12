#include "../../include/models/Admin.h"

Admin::Admin(int id,
             const std::string& username,
             const std::string& password)
    : User(id, username, password)
{
}

Role Admin::getRole() const
{
    return Role::ADMIN;
}