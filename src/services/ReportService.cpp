#include "../../include/services/ReportService.h"

#include <iomanip>
#include <iostream>

ReportService::ReportService(Database& database)
    : database(database)
{
}

void ReportService::inventoryReport() const
{
    auto products = database.getAllProducts();

    std::cout << "\n============= INVENTORY REPORT =============\n\n";

    std::cout
        << std::left
        << std::setw(8) << "ID"
        << std::setw(25) << "Product"
        << std::setw(12) << "Price"
        << std::setw(10) << "Stock"
        << '\n';

    std::cout
        << "-------------------------------------------------------\n";

    for(const auto& product : products)
    {
        std::cout
            << std::setw(8) << product->getId()
            << std::setw(25) << product->getName()
            << std::setw(12) << product->getPrice()
            << std::setw(10) << product->getQuantity()
            << '\n';
    }
}

void ReportService::salesReport() const
{
    double revenue = 0;

    for(const auto& invoice : database.getAllInvoices())
    {
        revenue += invoice->getTotal();
    }

    std::cout << "\n========== SALES REPORT ==========\n";

    std::cout
        << "Invoices : "
        << database.invoiceCount()
        << '\n';

    std::cout
        << "Revenue  : ₹"
        << revenue
        << '\n';
}

void ReportService::lowStockReport(int threshold) const
{
    std::cout
        << "\n========== LOW STOCK ==========\n";

    for(const auto& product :
        database.getAllProducts())
    {
        if(product->getQuantity() <= threshold)
        {
            std::cout
                << product->getName()
                << " -> "
                << product->getQuantity()
                << '\n';
        }
    }
}