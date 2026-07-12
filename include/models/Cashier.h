#pragma once

#include "User.h"

class Cashier : public User
{
public:
    Cashier(int id,
            const std::string& username,
            const std::string& password);

    Role getRole() const override;
};