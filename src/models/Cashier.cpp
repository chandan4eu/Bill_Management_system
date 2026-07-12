#include "../../include/models/Cashier.h"

Cashier::Cashier(int id,
                 const std::string& username,
                 const std::string& password)
    : User(id, username, password)
{
}

Role Cashier::getRole() const
{
    return Role::CASHIER;
}