
#include <fstream>
#include <sstream>

#include "../../include/models/Admin.h"
#include "../../include/models/Cashier.h"
#include "../../include/models/Customer.h"
#include "../../include/services/FileManager.h"
#include "../../include/models/Invoice.h"

FileManager::FileManager(const std::string& dataDirectory)
    : dataDirectory(dataDirectory)
{
}

void FileManager::loadUsers(Database& database) const
{
    std::ifstream file(dataDirectory + "/users.dat");

    if (!file.is_open())
    {
        return;
    }

    std::string line;

    while (std::getline(file, line))
    {
        std::stringstream ss(line);

        std::string idStr;
        std::string username;
        std::string password;
        std::string role;

        std::getline(ss, idStr, ',');
        std::getline(ss, username, ',');
        std::getline(ss, password, ',');
        std::getline(ss, role);

        int id = std::stoi(idStr);

        if (role == "ADMIN")
        {
            database.addUser(
                std::make_shared<Admin>(
                    id,
                    username,
                    password));
        }
        else if (role == "CASHIER")
        {
            database.addUser(
                std::make_shared<Cashier>(
                    id,
                    username,
                    password));
        }
    }
}

void FileManager::saveUsers(const Database& database) const
{
    std::ofstream file(dataDirectory + "/users.dat");

    for (const auto& user : database.getAllUsers())
    {
        file
            << user->getId() << ","
            << user->getUsername() << ","
            << user->getPassword() << ",";

        if (user->getRole() == Role::ADMIN)
        {
            file << "ADMIN";
        }
        else
        {
            file << "CASHIER";
        }

        file << '\n';
    }
}

void FileManager::loadCustomers(Database& database) const
{
    std::ifstream file(dataDirectory + "/customers.dat");

    if (!file.is_open())
    {
        return;
    }

    std::string line;

    while (std::getline(file, line))
    {
        std::stringstream ss(line);

        std::string idStr;
        std::string name;
        std::string phone;
        std::string email;
        std::string address;

        std::getline(ss, idStr, ',');
        std::getline(ss, name, ',');
        std::getline(ss, phone, ',');
        std::getline(ss, email, ',');
        std::getline(ss, address);

        auto customer = std::make_shared<Customer>(
            std::stoi(idStr),
            name,
            phone,
            email,
            address);

        database.addCustomer(customer);
    }
}

void FileManager::saveCustomers(const Database& database) const
{
    std::ofstream file(dataDirectory + "/customers.dat");

    for (const auto& customer : database.getAllCustomers())
    {
        file
            << customer->getId() << ","
            << customer->getName() << ","
            << customer->getPhone() << ","
            << customer->getEmail() << ","
            << customer->getAddress()
            << '\n';
    }
}

void FileManager::loadProducts(Database& database) const
{
    std::ifstream file(dataDirectory + "/products.dat");

    if (!file.is_open())
    {
        return;
    }

    std::string line;

    while (std::getline(file, line))
    {
        std::stringstream ss(line);

        std::string idStr;
        std::string name;
        std::string priceStr;
        std::string quantityStr;

        std::getline(ss, idStr, ',');
        std::getline(ss, name, ',');
        std::getline(ss, priceStr, ',');
        std::getline(ss, quantityStr);

        auto product = std::make_shared<Product>(
            std::stoi(idStr),
            name,
            std::stod(priceStr),
            std::stoi(quantityStr));

        database.addProduct(product);
    }
}

void FileManager::saveProducts(const Database& database) const
{
    std::ofstream file(dataDirectory + "/products.dat");

    for (const auto& product : database.getAllProducts())
    {
        file
            << product->getId() << ","
            << product->getName() << ","
            << product->getPrice() << ","
            << product->getQuantity()
            << '\n';
    }
}

void FileManager::loadInvoices(Database& database) const
{
    std::ifstream file(dataDirectory + "/invoices.dat");

    if (!file.is_open())
    {
        return;
    }

    std::string line;

    while (std::getline(file, line))
    {
        std::stringstream ss(line);

        std::string invoiceIdStr;
        std::string customerIdStr;

        std::getline(ss, invoiceIdStr, ',');
        std::getline(ss, customerIdStr);

        int invoiceId = std::stoi(invoiceIdStr);
        int customerId = std::stoi(customerIdStr);

        if (!database.containsCustomer(customerId))
        {
            continue;
        }

        auto customer =
            database.getCustomer(customerId);

        auto invoice =
            std::make_shared<Invoice>(
                invoiceId,
                customer);

        database.addInvoice(invoice);
    }
}

void FileManager::saveInvoices(
    const Database& database) const
{
    std::ofstream file(
        dataDirectory + "/invoices.dat");

    for (const auto& invoice :
            database.getAllInvoices())
    {
        file
            << invoice->getId()
            << ","
            << invoice->getCustomer()->getId()
            << '\n';
    }
}

void FileManager::saveInvoiceItems(
    const Database& database) const
{
    std::ofstream file(
        dataDirectory + "/invoice_items.dat");

    for(const auto& invoice :
        database.getAllInvoices())
    {
        for(const auto& item :
            invoice->getItems())
        {
            file
                << invoice->getId() << ","
                << item.getProduct()->getId() << ","
                << item.getQuantity()
                << '\n';
        }
    }
}

void FileManager::loadInvoiceItems(
    Database& database) const
{
    std::ifstream file(
        dataDirectory + "/invoice_items.dat");

    if(!file.is_open())
        return;

    std::string line;

    while(std::getline(file,line))
    {
        std::stringstream ss(line);

        std::string invoiceIdStr;
        std::string productIdStr;
        std::string quantityStr;

        std::getline(ss,invoiceIdStr,',');
        std::getline(ss,productIdStr,',');
        std::getline(ss,quantityStr);

        int invoiceId=std::stoi(invoiceIdStr);
        int productId=std::stoi(productIdStr);
        int quantity=std::stoi(quantityStr);

        if(!database.containsInvoice(invoiceId))
            continue;

        if(!database.containsProduct(productId))
            continue;

        auto invoice=
            database.getInvoice(invoiceId);

        auto product=
            database.getProduct(productId);

        invoice->addItem(
            InvoiceItem(product,quantity));
    }
}