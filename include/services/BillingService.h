#pragma once

#include <memory>

#include "CustomerService.h"
#include "ProductService.h"

#include "../models/Invoice.h"

class BillingService
{
private:
    CustomerService& customerService;
    ProductService& productService;

public:
    BillingService(
        CustomerService& customerService,
        ProductService& productService);

    std::shared_ptr<Invoice> createInvoice(
        int invoiceId,
        int customerId);
    
    void addItem(
    Invoice& invoice,
    int productId,
    int quantity);
};

