#pragma once

#include <memory>
#include <vector>

#include "Database.h"

class InvoiceService
{
private:
    Database& database;

public:
    explicit InvoiceService(Database& database);

    void addInvoice(const std::shared_ptr<Invoice>& invoice);

    std::shared_ptr<Invoice> getInvoice(int id) const;

    bool containsInvoice(int id) const;

    void removeInvoice(int id);

    std::vector<std::shared_ptr<Invoice>> getAllInvoices() const;

    std::size_t invoiceCount() const;
};