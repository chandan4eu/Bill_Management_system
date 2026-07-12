#include "../../include/models/InvoiceItem.h"

InvoiceItem::InvoiceItem(
    const std::shared_ptr<Product>& product,
    int quantity)
    : product(product),
      quantity(quantity)
{
}

std::shared_ptr<Product> InvoiceItem::getProduct() const
{
    return product;
}

int InvoiceItem::getQuantity() const
{
    return quantity;
}

double InvoiceItem::getTotal() const
{
    return product->getPrice() * quantity;
}

void InvoiceItem::setQuantity(int quantity)
{
    this->quantity = quantity;
}