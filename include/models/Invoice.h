#pragma once

#include <memory>
#include <string>
#include <vector>

#include "../interfaces/IEntity.h"
#include "Customer.h"
#include "InvoiceItem.h"

class Invoice : public IEntity
{
private:
    int id;

    std::shared_ptr<Customer> customer;

    std::vector<InvoiceItem> items;

public:
    Invoice(
        int id,
        const std::shared_ptr<Customer>& customer);

    int getId() const override;

    std::shared_ptr<Customer> getCustomer() const;

    void addItem(const InvoiceItem& item);

    const std::vector<InvoiceItem>& getItems() const;

    double getTotal() const;
    void print() const;
};