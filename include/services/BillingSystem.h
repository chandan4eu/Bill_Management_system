#pragma once

#include "AuthManager.h"
#include "Database.h"
#include "FileManager.h"
#include "Menu.h"
#include "CustomerService.h"
#include "ProductService.h"
#include "BillingService.h"
#include "InvoiceService.h"
#include "ReportService.h"

class BillingSystem
{
private:
    Database database;
    FileManager fileManager;
    AuthManager authManager;
    Menu menu;
    CustomerService customerService;
    ProductService productService;
    BillingService billingService;
    InvoiceService invoiceService;
    ReportService reportService;


    void adminMenu();
    void cashierMenu();
    void customerMenu();
    void addCustomer();
    void viewCustomer();
    void listCustomers();
    void deleteCustomer();
    void updateCustomer();
    void productMenu();

    void addProduct();
    void viewProduct();
    void listProducts();
    void updateProduct();
    void deleteProduct();

    void generateInvoice();

    void reportsMenu();

    void viewInvoice();

    void listInvoices();
   
public:
    BillingSystem();

    void run();
};