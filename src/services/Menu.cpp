#include "../../include/services/Menu.h"

#include <iostream>


void Menu::showWelcome() const
{
    std::cout << "\n";
    std::cout << "=====================================\n";
    std::cout << "     BILLING MANAGEMENT SYSTEM\n";
    std::cout << "=====================================\n";
}

void Menu::showAdminMenu() const
{
    std::cout << "\n";
    std::cout << "=====================================\n";
    std::cout << "            ADMIN MENU\n";
    std::cout << "=====================================\n";
    std::cout << "1. Customer Management\n";
    std::cout << "2. Product Management\n";
    std::cout << "3. Generate Invoice\n";
    std::cout << "4. Reports\n";
    std::cout << "5. Logout\n";
    std::cout << "=====================================\n";
}

void Menu::showCashierMenu() const
{
    std::cout << "\n";
    std::cout << "=====================================\n";
    std::cout << "           CASHIER MENU\n";
    std::cout << "=====================================\n";
    std::cout << "1. Customer Management\n";
    std::cout << "2. Product Management\n";
    std::cout << "3. Generate Invoice\n";
    std::cout << "4. Logout\n";
    std::cout << "=====================================\n";
}

void Menu::showCustomerMenu() const
{
    std::cout << "\n";
    std::cout << "=====================================\n";
    std::cout << "      CUSTOMER MANAGEMENT MENU\n";
    std::cout << "=====================================\n";
    std::cout << "1. Add Customer\n";
    std::cout << "2. View Customer\n";
    std::cout << "3. List Customers\n";
    std::cout << "4. Delete Customer\n";
    std::cout << "5. Back\n";
    std::cout << "=====================================\n";
}

void Menu::showProductMenu() const
{
    std::cout << "\n";
    std::cout << "========== PRODUCT MANAGEMENT ==========\n";
    std::cout << "1. Add Product\n";
    std::cout << "2. View Product\n";
    std::cout << "3. List Products\n";
    std::cout << "4. Update Product\n";
    std::cout << "5. Delete Product\n";
    std::cout << "6. Back\n";
}

void Menu::showReportMenu() const
{
    std::cout << "\n";
    std::cout << "========== REPORTS ==========\n";
    std::cout << "1. View Invoice\n";
    std::cout << "2. List All Invoices\n";
    std::cout << "3. Inventory Report\n";
    std::cout << "4. Sales Report\n";
    std::cout << "5. Low Stock Report\n";
    std::cout << "6. Back\n";
}