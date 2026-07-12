#include "../../include/services/CustomerService.h"

CustomerService::CustomerService(Database& database)
    : database(database)
{
}

void CustomerService::addCustomer(const std::shared_ptr<Customer>& customer)
{
    database.addCustomer(customer);
}

std::shared_ptr<Customer> CustomerService::getCustomer(int id) const
{
    return database.getCustomer(id);
}

bool CustomerService::containsCustomer(int id) const
{
    return database.containsCustomer(id);
}

void CustomerService::removeCustomer(int id)
{
    database.removeCustomer(id);
}

std::vector<std::shared_ptr<Customer>>
CustomerService::getAllCustomers() const
{
    return database.getAllCustomers();
}