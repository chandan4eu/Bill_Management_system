#pragma once

#include <string>

#include "../interfaces/IEntity.h"

class Customer : public IEntity
{
private:
    int id;
    std::string name;
    std::string phone;
    std::string email;
    std::string address;

public:
    Customer(
        int id,
        const std::string& name,
        const std::string& phone,
        const std::string& email,
        const std::string& address
    );

    int getId() const override;

    std::string getName() const;
    std::string getPhone() const;
    std::string getEmail() const;
    std::string getAddress() const;

    void setName(const std::string& name);
    void setPhone(const std::string& phone);
    void setEmail(const std::string& email);
    void setAddress(const std::string& address);
};