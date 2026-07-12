#pragma once

#include <memory>
#include <vector>

#include "Database.h"
#include "../models/Customer.h"

class CustomerService
{
private:
    Database& database;

public:
    explicit CustomerService(Database& database);

    void addCustomer(const std::shared_ptr<Customer>& customer);

    std::shared_ptr<Customer> getCustomer(int id) const;

    bool containsCustomer(int id) const;

    void removeCustomer(int id);

    std::vector<std::shared_ptr<Customer>> getAllCustomers() const;
};