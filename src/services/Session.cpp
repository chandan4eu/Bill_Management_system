#include "../../include/services/Session.h"

Session& Session::getInstance()
{
    static Session instance;
    return instance;
}

void Session::login(const std::shared_ptr<User>& user)
{
    currentUser = user;
}

void Session::logout()
{
    currentUser.reset();
}

bool Session::isLoggedIn() const
{
    return currentUser != nullptr;
}

std::shared_ptr<User> Session::getCurrentUser() const
{
    return currentUser;
}