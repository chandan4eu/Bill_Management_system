#include "../../include/services/BillingService.h"

BillingService::BillingService(
    CustomerService& customerService,
    ProductService& productService)
    : customerService(customerService),
      productService(productService)
{
}

std::shared_ptr<Invoice>
BillingService::createInvoice(
    int invoiceId,
    int customerId)
{
    auto customer =
        customerService.getCustomer(customerId);

    return std::make_shared<Invoice>(
        invoiceId,
        customer);
}

void BillingService::addItem(
    Invoice& invoice,
    int productId,
    int quantity)
{
    if (!productService.containsProduct(productId))
    {
        throw std::runtime_error("Product not found.");
    }

    auto product = productService.getProduct(productId);

    if (quantity <= 0)
    {
        throw std::runtime_error("Invalid quantity.");
    }

    if (product->getQuantity() < quantity)
    {
        throw std::runtime_error("Insufficient stock.");
    }

    InvoiceItem item(product, quantity);

    invoice.addItem(item);

    product->setQuantity(
        product->getQuantity() - quantity);
}