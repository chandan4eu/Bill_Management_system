#include "../../include/models/Invoice.h"

Invoice::Invoice(
    int id,
    const std::shared_ptr<Customer>& customer)
    : id(id),
      customer(customer)
{
}

int Invoice::getId() const
{
    return id;
}

std::shared_ptr<Customer> Invoice::getCustomer() const
{
    return customer;
}

void Invoice::addItem(const InvoiceItem& item)
{
    items.push_back(item);
}

const std::vector<InvoiceItem>&
Invoice::getItems() const
{
    return items;
}

double Invoice::getTotal() const
{
    double total = 0.0;

    for (const auto& item : items)
    {
        total += item.getTotal();
    }

    return total;
}

#include <iomanip>
#include <iostream>

#include <iomanip>
#include <iostream>

void Invoice::print() const
{
    std::cout << "\n";
    std::cout << "=============================================\n";
    std::cout << "                 SALES INVOICE\n";
    std::cout << "=============================================\n";

    std::cout << "Invoice ID : " << id << '\n';
    std::cout << "Customer   : " << customer->getName() << "\n\n";

    std::cout
        << std::left
        << std::setw(20) << "Product"
        << std::setw(10) << "Qty"
        << std::setw(12) << "Price"
        << std::setw(12) << "Total"
        << '\n';

    std::cout
        << "---------------------------------------------\n";

    for (const auto& item : items)
    {
        std::cout
            << std::setw(20)
            << item.getProduct()->getName()

            << std::setw(10)
            << item.getQuantity()

            << std::setw(12)
            << item.getProduct()->getPrice()

            << std::setw(12)
            << item.getTotal()

            << '\n';
    }

    std::cout
        << "---------------------------------------------\n";

    std::cout
        << "Grand Total : ₹"
        << getTotal()
        << '\n';

    std::cout
        << "=============================================\n";
}