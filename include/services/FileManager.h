#pragma once

#include <string>

#include "Database.h"

class FileManager
{
private:
    std::string dataDirectory;

public:
    explicit FileManager(const std::string& dataDirectory);

    void loadUsers(Database& database) const;

    void saveUsers(const Database& database) const;

    void loadCustomers(Database& database) const;

    void saveCustomers(const Database& database) const;

    void loadProducts(Database& database) const;

    void saveProducts(const Database& database) const;

    void loadInvoices(Database& database) const;

    void saveInvoices(const Database& database) const;
    
    void loadInvoiceItems(Database& database) const;

    void saveInvoiceItems(const Database& database) const;
};