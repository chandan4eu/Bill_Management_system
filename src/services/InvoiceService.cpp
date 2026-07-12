#include "../../include/services/InvoiceService.h"

InvoiceService::InvoiceService(Database& database)
    : database(database)
{
}

void InvoiceService::addInvoice(
    const std::shared_ptr<Invoice>& invoice)
{
    database.addInvoice(invoice);
}

std::shared_ptr<Invoice>
InvoiceService::getInvoice(int id) const
{
    return database.getInvoice(id);
}

std::vector<std::shared_ptr<Invoice>>
InvoiceService::getAllInvoices() const
{
    return database.getAllInvoices();
}

bool InvoiceService::containsInvoice(int id) const
{
    return database.containsInvoice(id);
}

void InvoiceService::removeInvoice(int id)
{
    database.removeInvoice(id);
}

std::size_t InvoiceService::invoiceCount() const
{
    return database.invoiceCount();
}