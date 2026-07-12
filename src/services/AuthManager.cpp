#include "../../include/services/AuthManager.h"

AuthManager::AuthManager(Database& database)
    : database(database)
{
}

std::optional<std::shared_ptr<User>> AuthManager::login(
    const std::string& username,
    const std::string& password) const
{
    if (!database.containsUsername(username))
    {
        return std::nullopt;
    }

    auto user = database.getUserByUsername(username);

    if (!user->verifyPassword(password))
    {
        return std::nullopt;
    }

    return user;
}