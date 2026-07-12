#pragma once

#include <memory>

#include "../models/Product.h"

class InvoiceItem
{
private:
    std::shared_ptr<Product> product;
    int quantity;

public:
    InvoiceItem(
        const std::shared_ptr<Product>& product,
        int quantity);

    std::shared_ptr<Product> getProduct() const;

    int getQuantity() const;

    double getTotal() const;

    void setQuantity(int quantity);
};