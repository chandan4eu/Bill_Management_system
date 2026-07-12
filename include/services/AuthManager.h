#pragma once

#include <memory>
#include <optional>
#include <string>

#include "Database.h"
#include "../models/User.h"

class AuthManager
{
private:
    Database& database;

public:
    explicit AuthManager(Database& database);

    std::optional<std::shared_ptr<User>> login(
        const std::string& username,
        const std::string& password
    ) const;
};