#include "../../include/models/Customer.h"

Customer::Customer(
    int id,
    const std::string& name,
    const std::string& phone,
    const std::string& email,
    const std::string& address)
    : id(id),
      name(name),
      phone(phone),
      email(email),
      address(address)
{
}

int Customer::getId() const
{
    return id;
}

std::string Customer::getName() const
{
    return name;
}

std::string Customer::getPhone() const
{
    return phone;
}

std::string Customer::getEmail() const
{
    return email;
}

std::string Customer::getAddress() const
{
    return address;
}

void Customer::setName(const std::string& name)
{
    this->name = name;
}

void Customer::setPhone(const std::string& phone)
{
    this->phone = phone;
}

void Customer::setEmail(const std::string& email)
{
    this->email = email;
}

void Customer::setAddress(const std::string& address)
{
    this->address = address;
}