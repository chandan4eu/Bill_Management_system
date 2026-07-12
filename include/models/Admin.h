#pragma once

#include "User.h"

class Admin : public User
{
public:
    Admin(int id,
          const std::string& username,
          const std::string& password);

    Role getRole() const override;
};