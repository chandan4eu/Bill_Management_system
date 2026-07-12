#pragma once

#include <memory>

#include "../models/User.h"

class Session
{
private:
    std::shared_ptr<User> currentUser;

    Session() = default;

public:
    Session(const Session&) = delete;
    Session& operator=(const Session&) = delete;

    static Session& getInstance();

    void login(const std::shared_ptr<User>& user);

    void logout();

    bool isLoggedIn() const;

    std::shared_ptr<User> getCurrentUser() const;
};