#include "../../include/services/BillingSystem.h"

#include <iostream>
#include <memory>
#include <limits>

#include "../../include/models/Admin.h"
#include "../../include/models/Cashier.h"
#include "../../include/services/Session.h"
#include "../../include/services/ProductService.h"
#include "../../include/services/ReportService.h"

BillingSystem::BillingSystem()
    :
      fileManager("data"),
      authManager(database),
      customerService(database),
      productService(database),
      billingService(
            customerService,
            productService),
      invoiceService(database),
      reportService(database)
{
}

// void BillingSystem::seedUsers()
// {
//     database.addUser(
//         std::make_shared<Admin>(
//             1,
//             "admin",
//             "admin123"));

//     database.addUser(
//         std::make_shared<Cashier>(
//             2,
//             "cashier",
//             "cash123"));
// }

void BillingSystem::run()
{
    fileManager.loadUsers(database);

    fileManager.loadCustomers(database);

    fileManager.loadProducts(database);

    fileManager.loadInvoices(database);

    fileManager.loadInvoiceItems(database);

    menu.showWelcome();

    std::string username;
    std::string password;

    std::cout << "Username: ";
    std::cin >> username;

    std::cout << "Password: ";
    std::cin >> password;

    auto user = authManager.login(username, password);

    if (!user)
    {
        std::cout << "\nInvalid username or password.\n";
        return;
    }

    Session::getInstance().login(user.value());

    if (user.value()->getRole() == Role::ADMIN)
    {
        adminMenu();
    }
    else
    {
        cashierMenu();
    }

    fileManager.saveUsers(database);

    fileManager.saveCustomers(database);

    fileManager.saveProducts(database);

    fileManager.saveInvoices(database);

    fileManager.saveInvoiceItems(database);
}

void BillingSystem::customerMenu()
{
    int choice;

    do
    {
        menu.showCustomerMenu();

        std::cout << "Enter choice: ";
        std::cin >> choice;

        switch(choice)
        {
        case 1:
            addCustomer();
            break;

        case 2:
            viewCustomer();
            break;

        case 3:
            listCustomers();
            break;

        case 4:
            deleteCustomer();
            break;

        case 5:
            break;

        default:
            std::cout << "Invalid choice\n";
        }

    } while(choice != 5);
}

void BillingSystem::adminMenu()
{
    int choice;

    do
    {
        menu.showAdminMenu();

        std::cout << "Enter choice: ";
        std::cin >> choice;

        switch (choice)
        {
        case 1:
            customerMenu();
            break;

        case 2:
            productMenu();
            break;

        case 3:
            generateInvoice();
            break;

        case 4:
            reportsMenu();
            break;

        case 5:
            Session::getInstance().logout();
            std::cout << "Logged Out Successfully.\n";
            break;

        default:
            std::cout << "Invalid choice\n";
        }

    } while (choice != 5);
}

void BillingSystem::cashierMenu()
{
    int choice;

    do
    {
        menu.showCashierMenu();

        std::cout << "Enter choice: ";
        std::cin >> choice;

        switch (choice)
        {
        case 1:
            customerMenu();
            break;

        case 2:
            productMenu();
            break;

        case 3:
            generateInvoice();
            break;

        case 4:
            Session::getInstance().logout();
            std::cout << "Logged Out Successfully.\n";
            break;

        default:
            std::cout << "Invalid choice\n";
        }

    } while (choice != 4);
}


void BillingSystem::addCustomer()
{
    int id;
    std::string name;
    std::string phone;
    std::string email;
    std::string address;

    std::cout << "\n========== Add Customer ==========\n";

    std::cout << "Customer ID: ";
    std::cin >> id;

    if (customerService.containsCustomer(id))
    {
        std::cout << "Customer with this ID already exists.\n";
        return;
    }

    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

    std::cout << "Name: ";
    std::getline(std::cin, name);

    std::cout << "Phone: ";
    std::getline(std::cin, phone);

    std::cout << "Email: ";
    std::getline(std::cin, email);

    std::cout << "Address: ";
    std::getline(std::cin, address);

    auto customer = std::make_shared<Customer>(
        id,
        name,
        phone,
        email,
        address);

    customerService.addCustomer(customer);
    fileManager.saveCustomers(database);

    std::cout << "\nCustomer added successfully.\n";
}


void BillingSystem::listCustomers()
{
    auto customers = customerService.getAllCustomers();

    if (customers.empty())
    {
        std::cout << "\nNo customers found.\n";
        return;
    }

    std::cout << "\n========== Customer List ==========\n";

    for (const auto& customer : customers)
    {
        std::cout << "ID      : " << customer->getId() << '\n';
        std::cout << "Name    : " << customer->getName() << '\n';
        std::cout << "Phone   : " << customer->getPhone() << '\n';
        std::cout << "Email   : " << customer->getEmail() << '\n';
        std::cout << "Address : " << customer->getAddress() << '\n';
        std::cout << "-----------------------------------\n";
    }
}

void BillingSystem::viewCustomer()
{
    int id;

    std::cout << "\n========== View Customer ==========\n";
    std::cout << "Enter Customer ID: ";
    std::cin >> id;

    if (!customerService.containsCustomer(id))
    {
        std::cout << "\nCustomer not found.\n";
        return;
    }

    auto customer = customerService.getCustomer(id);

    std::cout << "\nCustomer Details\n";
    std::cout << "-------------------------\n";
    std::cout << "ID      : " << customer->getId() << '\n';
    std::cout << "Name    : " << customer->getName() << '\n';
    std::cout << "Phone   : " << customer->getPhone() << '\n';
    std::cout << "Email   : " << customer->getEmail() << '\n';
    std::cout << "Address : " << customer->getAddress() << '\n';
}

void BillingSystem::deleteCustomer()
{
    int id;

    std::cout << "\n========== Delete Customer ==========\n";
    std::cout << "Enter Customer ID: ";
    std::cin >> id;

    if (!customerService.containsCustomer(id))
    {
        std::cout << "\nCustomer not found.\n";
        return;
    }

    customerService.removeCustomer(id);

    fileManager.saveCustomers(database);

    std::cout << "\nCustomer deleted successfully.\n";
}

void BillingSystem::updateCustomer()
{
    int id;

    std::cout << "\n========== Update Customer ==========\n";
    std::cout << "Enter Customer ID: ";
    std::cin >> id;

    if (!customerService.containsCustomer(id))
    {
        std::cout << "\nCustomer not found.\n";
        return;
    }

    auto customer = customerService.getCustomer(id);

    std::string name;
    std::string phone;
    std::string email;
    std::string address;

    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

    std::cout << "New Name    : ";
    std::getline(std::cin, name);

    std::cout << "New Phone   : ";
    std::getline(std::cin, phone);

    std::cout << "New Email   : ";
    std::getline(std::cin, email);

    std::cout << "New Address : ";
    std::getline(std::cin, address);

    customer->setName(name);
    customer->setPhone(phone);
    customer->setEmail(email);
    customer->setAddress(address);

    fileManager.saveCustomers(database);

    std::cout << "\nCustomer updated successfully.\n";
}

void BillingSystem::productMenu()
{
    int choice;

    do
    {
        menu.showProductMenu();

        std::cout << "Enter choice: ";
        std::cin >> choice;

        switch (choice)
        {
        case 1:
            addProduct();
            break;

        case 2:
            viewProduct();
            break;

        case 3:
            listProducts();
            break;

        case 4:
            updateProduct();
            break;

        case 5:
            deleteProduct();
            break;

        case 6:
            break;

        default:
            std::cout << "Invalid choice\n";
        }

    } while (choice != 6);
}

void BillingSystem::addProduct()
{
    int id;
    std::string name;
    double price;
    int quantity;

    std::cout << "\n========== Add Product ==========\n";

    std::cout << "Product ID: ";
    std::cin >> id;

    if (productService.containsProduct(id))
    {
        std::cout << "Product with this ID already exists.\n";
        return;
    }

    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

    std::cout << "Product Name: ";
    std::getline(std::cin, name);

    std::cout << "Price: ";
    std::cin >> price;

    std::cout << "Quantity: ";
    std::cin >> quantity;

    auto product = std::make_shared<Product>(
        id,
        name,
        price,
        quantity);

    productService.addProduct(product);

    fileManager.saveProducts(database);

    std::cout << "\nProduct added successfully.\n";
}

void BillingSystem::viewProduct()
{
    int id;

    std::cout << "\n========== View Product ==========\n";
    std::cout << "Enter Product ID: ";
    std::cin >> id;

    if (!productService.containsProduct(id))
    {
        std::cout << "Product not found.\n";
        return;
    }

    auto product = productService.getProduct(id);

    std::cout << "\nProduct Details\n";
    std::cout << "-------------------------\n";
    std::cout << "ID       : " << product->getId() << '\n';
    std::cout << "Name     : " << product->getName() << '\n';
    std::cout << "Price    : " << product->getPrice() << '\n';
    std::cout << "Quantity : " << product->getQuantity() << '\n';
}

void BillingSystem::listProducts()
{
    auto products = productService.getAllProducts();

    if (products.empty())
    {
        std::cout << "\nNo products available.\n";
        return;
    }

    std::cout << "\n========== Product List ==========\n";

    for (const auto& product : products)
    {
        std::cout << "ID       : " << product->getId() << '\n';
        std::cout << "Name     : " << product->getName() << '\n';
        std::cout << "Price    : " << product->getPrice() << '\n';
        std::cout << "Quantity : " << product->getQuantity() << '\n';
        std::cout << "---------------------------------\n";
    }
}

void BillingSystem::updateProduct()
{
    int id;

    std::cout << "\n========== Update Product ==========\n";
    std::cout << "Enter Product ID: ";
    std::cin >> id;

    if (!productService.containsProduct(id))
    {
        std::cout << "Product not found.\n";
        return;
    }

    auto product = productService.getProduct(id);

    std::string name;
    double price;
    int quantity;

    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

    std::cout << "New Name: ";
    std::getline(std::cin, name);

    std::cout << "New Price: ";
    std::cin >> price;

    std::cout << "New Quantity: ";
    std::cin >> quantity;

    product->setName(name);
    product->setPrice(price);
    product->setQuantity(quantity);

    fileManager.saveProducts(database);

    std::cout << "\nProduct updated successfully.\n";
}

void BillingSystem::deleteProduct()
{
    int id;

    std::cout << "\n========== Delete Product ==========\n";
    std::cout << "Enter Product ID: ";
    std::cin >> id;

    if (!productService.containsProduct(id))
    {
        std::cout << "Product not found.\n";
        return;
    }

    productService.removeProduct(id);

    fileManager.saveProducts(database);

    std::cout << "\nProduct deleted successfully.\n";
}

void BillingSystem::generateInvoice()
{
    int invoiceId;
    int customerId;

    std::cout << "\n========== Generate Invoice ==========\n";

    std::cout << "Invoice ID: ";
    std::cin >> invoiceId;

    if (invoiceService.containsInvoice(invoiceId))
    {
        std::cout << "Invoice already exists.\n";
        return;
    }

    std::cout << "Customer ID: ";
    std::cin >> customerId;

    if (!customerService.containsCustomer(customerId))
    {
        std::cout << "Customer not found.\n";
        return;
    }

    auto invoice =
        billingService.createInvoice(
            invoiceId,
            customerId);

    char choice;

    do
    {
        int productId;
        int quantity;

        std::cout << "\nProduct ID: ";
        std::cin >> productId;

        std::cout << "Quantity: ";
        std::cin >> quantity;

        try
        {
            billingService.addItem(
                *invoice,
                productId,
                quantity);

            std::cout << "Product added successfully.\n";
        }
        catch (const std::exception& ex)
        {
            std::cout << ex.what() << '\n';
        }

        std::cout << "\nAdd another product? (Y/N): ";
        std::cin >> choice;

    } while (choice == 'Y' || choice == 'y');

    invoiceService.addInvoice(invoice);

    fileManager.saveProducts(database);
    fileManager.saveInvoices(database);
    fileManager.saveInvoiceItems(database);

    std::cout << "\n";
    invoice->print();
}

void BillingSystem::reportsMenu()
{
    int choice;

    do
    {
        menu.showReportMenu();

        std::cout << "Enter choice: ";
        std::cin >> choice;

        switch(choice)
        {
        case 1:
            viewInvoice();
            break;

        case 2:
            listInvoices();
            break;

        case 3:
            reportService.inventoryReport();
            break;

        case 4:
            reportService.salesReport();
            break;

        case 5:
            reportService.lowStockReport();
            break;

        case 6:
            break;

        default:
            std::cout << "Invalid choice\n";
        }

    } while(choice != 6);
}

void BillingSystem::viewInvoice()
{
    int id;

    std::cout << "\nInvoice ID: ";
    std::cin >> id;

    if (!invoiceService.containsInvoice(id))
    {
        std::cout << "Invoice not found.\n";
        return;
    }

    auto invoice =
        invoiceService.getInvoice(id);

    invoice->print();
}

void BillingSystem::listInvoices()
{
    auto invoices =
        invoiceService.getAllInvoices();

    if (invoices.empty())
    {
        std::cout << "\nNo invoices found.\n";
        return;
    }

    std::cout
        << "\n========== ALL INVOICES ==========\n";

    for (const auto& invoice : invoices)
    {
        std::cout
            << "Invoice #"
            << invoice->getId()
            << " | Customer: "
            << invoice->getCustomer()->getName()
            << " | Total: ₹"
            << invoice->getTotal()
            << '\n';
    }
}