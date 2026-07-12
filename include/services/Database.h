#pragma once

#include <memory>
#include <string>
#include <unordered_map>
#include <vector>

#include "../models/User.h"
#include "../repository/Repository.h"
#include "../models/Customer.h"
#include "../models/Product.h"
#include "../models/Invoice.h"

class Database
{
private:
    Repository<User> users;
    Repository<Customer> customers;
    Repository<Product> products;
    Repository<Invoice> invoices;

    // Secondary index for fast username lookup
    std::unordered_map<std::string, std::shared_ptr<User>> usersByUsername;

public:
    Database() = default;

    // User Operations
    void addUser(const std::shared_ptr<User>& user);

    std::shared_ptr<User> getUser(int id) const;

    std::shared_ptr<User> getUserByUsername(const std::string& username) const;

    bool containsUser(int id) const;

    bool containsUsername(const std::string& username) const;

    void removeUser(int id);

    std::vector<std::shared_ptr<User>> getAllUsers() const;

    std::size_t userCount() const;

    // Customer Operations
    void addCustomer(const std::shared_ptr<Customer>& customer);

    std::shared_ptr<Customer> getCustomer(int id) const;

    bool containsCustomer(int id) const;

    void removeCustomer(int id);

    std::vector<std::shared_ptr<Customer>> getAllCustomers() const;

    std::size_t customerCount() const;

    // Product Operations
    void addProduct(const std::shared_ptr<Product>& product);

    std::shared_ptr<Product> getProduct(int id) const;

    bool containsProduct(int id) const;

    void removeProduct(int id);

    std::vector<std::shared_ptr<Product>> getAllProducts() const;

    std::size_t productCount() const;

    // Invoice Operations

    void addInvoice(const std::shared_ptr<Invoice>& invoice);

    std::shared_ptr<Invoice> getInvoice(int id) const;

    bool containsInvoice(int id) const;

    void removeInvoice(int id);

    std::vector<std::shared_ptr<Invoice>> getAllInvoices() const;

    std::size_t invoiceCount() const;
};