#include "../../include/services/Database.h"

#include <stdexcept>

void Database::addUser(const std::shared_ptr<User>& user)
{
    users.add(user);
    usersByUsername[user->getUsername()] = user;
}

std::shared_ptr<User> Database::getUser(int id) const
{
    return users.get(id);
}

std::shared_ptr<User> Database::getUserByUsername(const std::string& username) const
{
    auto it = usersByUsername.find(username);

    if (it == usersByUsername.end())
    {
        throw std::runtime_error("User not found.");
    }

    return it->second;
}

bool Database::containsUser(int id) const
{
    return users.contains(id);
}

bool Database::containsUsername(const std::string& username) const
{
    return usersByUsername.find(username) != usersByUsername.end();
}

void Database::removeUser(int id)
{
    auto user = users.get(id);

    usersByUsername.erase(user->getUsername());

    users.remove(id);
}

std::vector<std::shared_ptr<User>> Database::getAllUsers() const
{
    return users.getAll();
}

std::size_t Database::userCount() const
{
    return users.size();
}


void Database::addCustomer(const std::shared_ptr<Customer>& customer)
{
    customers.add(customer);
}

std::shared_ptr<Customer> Database::getCustomer(int id) const
{
    return customers.get(id);
}

bool Database::containsCustomer(int id) const
{
    return customers.contains(id);
}

void Database::removeCustomer(int id)
{
    customers.remove(id);
}

std::vector<std::shared_ptr<Customer>> Database::getAllCustomers() const
{
    return customers.getAll();
}

std::size_t Database::customerCount() const
{
    return customers.size();
}


void Database::addProduct(const std::shared_ptr<Product>& product)
{
    products.add(product);
}

std::shared_ptr<Product> Database::getProduct(int id) const
{
    return products.get(id);
}

bool Database::containsProduct(int id) const
{
    return products.contains(id);
}

void Database::removeProduct(int id)
{
    products.remove(id);
}

std::vector<std::shared_ptr<Product>> Database::getAllProducts() const
{
    return products.getAll();
}

std::size_t Database::productCount() const
{
    return products.size();
}

void Database::addInvoice(
    const std::shared_ptr<Invoice>& invoice)
{
    invoices.add(invoice);
}

std::shared_ptr<Invoice>
Database::getInvoice(int id) const
{
    return invoices.get(id);
}

bool Database::containsInvoice(int id) const
{
    return invoices.contains(id);
}

void Database::removeInvoice(int id)
{
    invoices.remove(id);
}

std::vector<std::shared_ptr<Invoice>>
Database::getAllInvoices() const
{
    return invoices.getAll();
}

std::size_t Database::invoiceCount() const
{
    return invoices.size();
}