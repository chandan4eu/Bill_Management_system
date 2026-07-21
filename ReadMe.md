# 🏪 Billing Management System

A **console-based Billing Management System** built in **Modern C++** following **Layered Architecture**, **Object-Oriented Design Principles**, and **Design Patterns**. The project demonstrates how a real-world billing application can be structured with proper separation of concerns instead of placing all logic inside `main()`.

---

# 📖 Architecture Overview

The project follows a **4-Layer Architecture**.

```
                          Billing Management System

                                 Presentation Layer
┌─────────────────────────────────────────────────────────────────────────────┐
│                             BillingSystem                                  │
│                               Menu System                                  │
└─────────────────────────────────────────────────────────────────────────────┘
                                        │
                                        ▼
                                Service Layer
┌─────────────────────────────────────────────────────────────────────────────┐
│  AuthManager                                                               │
│  CustomerService                                                           │
│  ProductService                                                            │
│  BillingService                                                            │
│  InvoiceService                                                            │
│  ReportService                                                             │
└─────────────────────────────────────────────────────────────────────────────┘
                                        │
                                        ▼
                                 Data Layer
┌─────────────────────────────────────────────────────────────────────────────┐
│                              Database                                      │
│                                                                            │
│ Repository<User>                                                           │
│ Repository<Customer>                                                       │
│ Repository<Product>                                                        │
│ Repository<Invoice>                                                        │
└─────────────────────────────────────────────────────────────────────────────┘
                                        │
                                        ▼
                              Persistence Layer
┌─────────────────────────────────────────────────────────────────────────────┐
│                            FileManager                                     │
│                                                                            │
│ users.dat                                                                  │
│ customers.dat                                                              │
│ products.dat                                                               │
│ invoices.dat                                                               │
│ invoice_items.dat                                                          │
└─────────────────────────────────────────────────────────────────────────────┘
```

---

# 📂 Project Structure

```
BillingManagementSystem/

│
├── include/
│
│   ├── interfaces/
│   │     └── IEntity.h
│   │
│   ├── models/
│   │     ├── User.h
│   │     ├── Admin.h
│   │     ├── Cashier.h
│   │     ├── Customer.h
│   │     ├── Product.h
│   │     ├── Invoice.h
│   │     ├── InvoiceItem.h
│   │     └── Role.h
│   │
│   ├── repositories/
│   │     └── Repository.h
│   │
│   ├── services/
│   │     ├── AuthManager.h
│   │     ├── Session.h
│   │     ├── Database.h
│   │     ├── FileManager.h
│   │     ├── CustomerService.h
│   │     ├── ProductService.h
│   │     ├── BillingService.h
│   │     ├── InvoiceService.h
│   │     ├── ReportService.h
│   │     ├── BillingSystem.h
│   │     └── Menu.h
│
├── src/
│
├── data/
│
├── CMakeLists.txt
│
└── README.md
```

---

# 🏗 Overall Architecture

```
                               main()
                                  │
                                  ▼
                         BillingSystem (UI)
                                  │
        ┌─────────────────────────┼──────────────────────────┐
        │                         │                          │
        ▼                         ▼                          ▼
 CustomerService          ProductService             BillingService
        │                         │                          │
        └──────────────┬──────────┴──────────────┬──────────┘
                       ▼                         ▼
                 InvoiceService          ReportService
                              │
                              ▼
                           Database
                              │
        ┌───────────────┬──────────────┬──────────────┐
        ▼               ▼              ▼              ▼
 Repository<User> Repository<Customer> Repository<Product> Repository<Invoice>
                              │
                              ▼
                         FileManager
                              │
      ┌─────────────┬──────────────┬──────────────┬─────────────┐
      ▼             ▼              ▼              ▼
 users.dat   customers.dat   products.dat   invoices.dat
```

---

# 🎯 Layer Responsibilities

---

## 1. Presentation Layer

Responsible for interacting with the user.

Classes

- BillingSystem
- Menu

Responsibilities

- Display menus
- Take user input
- Call appropriate services
- Show output

This layer **never directly accesses files or repositories**.

---

## 2. Service Layer

Contains all business logic.

### AuthManager

Responsible for

- Login
- Authentication
- Password validation

---

### CustomerService

Responsible for

- Add Customer
- View Customer
- Delete Customer
- List Customers

---

### ProductService

Responsible for

- Add Product
- Update Product
- Delete Product
- Inventory Management

---

### BillingService

Core business module.

Responsible for

- Customer Validation
- Product Validation
- Stock Checking
- Invoice Generation
- Inventory Update

---

### InvoiceService

Responsible for

- Store Invoice
- Retrieve Invoice
- List Invoices

---

### ReportService

Responsible for

- Inventory Report
- Sales Report
- Low Stock Report

---

## 3. Data Layer

Implemented using a generic repository.

```
Repository<T>
```

Instead of writing

```
CustomerRepository

ProductRepository

InvoiceRepository

UserRepository
```

only one generic repository is implemented.

Example

```
Repository<User>

Repository<Customer>

Repository<Product>

Repository<Invoice>
```

This avoids duplicate CRUD logic.

---

## 4. Persistence Layer

Only this layer knows how to store objects.

```
saveUsers()

loadUsers()

saveCustomers()

loadCustomers()

saveProducts()

loadProducts()

saveInvoices()

loadInvoices()
```

Everything is stored inside

```
users.dat

customers.dat

products.dat

invoices.dat

invoice_items.dat
```

---

# 👤 Authentication Flow

```
User

│

▼

Enter Username & Password

│

▼

AuthManager

│

▼

Repository<User>

│

▼

Valid User ?

│

├────── No ───────────► Login Failed

│

└────── Yes

        │

        ▼

Session

        │

        ▼

Admin / Cashier Menu
```

---

# 🛒 Product Management Flow

```
User

│

▼

Product Menu

│

▼

ProductService

│

▼

Database

│

▼

Repository<Product>

│

▼

FileManager

│

▼

products.dat
```

---

# 👥 Customer Management Flow

```
User

│

▼

Customer Menu

│

▼

CustomerService

│

▼

Database

│

▼

Repository<Customer>

│

▼

FileManager

│

▼

customers.dat
```

---

# 🧾 Invoice Generation Flow

```
Generate Invoice

│

▼

Validate Customer

│

▼

Validate Product

│

▼

Check Stock

│

▼

Create InvoiceItem

│

▼

Reduce Inventory

│

▼

Create Invoice

│

▼

InvoiceService

│

▼

Repository<Invoice>

│

▼

FileManager

│

▼

invoices.dat

│

▼

Print Receipt
```

---

# 📊 Report Flow

```
Reports Menu

│

▼

ReportService

│

├─────────────► Inventory Report

│

├─────────────► Sales Report

│

└─────────────► Low Stock Report

        │

        ▼

Database

        │

        ▼

Repositories
```

---

# 📦 Database Design

```
Database

│

├── Repository<User>

├── Repository<Customer>

├── Repository<Product>

└── Repository<Invoice>
```

Database acts as the central access point for all repositories.

---

# 🧩 Class Relationship

```
                    IEntity
                       ▲
                       │
                  User
                  ▲   ▲
                  │   │
             Admin Cashier

Customer

Product

Invoice
│
└───────────────┐
                ▼
          InvoiceItem
                │
                ▼
             Product
```

---

# 💡 Design Patterns Used

## Singleton

```
Session
```

Only one logged-in user exists during application execution.

---

## Repository Pattern

```
Repository<T>
```

Reusable generic CRUD implementation.

---

## Layered Architecture

```
Presentation

↓

Service

↓

Database

↓

Repository

↓

Persistence
```

---

## Dependency Injection

Services receive dependencies instead of creating them.

Example

```cpp
BillingService(CustomerService&, ProductService&);
```

This reduces coupling and improves testability.

---

## Composition

```
Invoice

↓

InvoiceItem
```

An Invoice owns multiple InvoiceItems.

---

## Inheritance

```
User

├── Admin

└── Cashier
```

---

# 🚀 Modern C++ Features Used

- Templates
- Smart Pointers (`std::shared_ptr`)
- STL Containers
- Optional
- RAII
- Polymorphism
- Inheritance
- Encapsulation
- Abstraction
- File Handling
- CMake Build System

---

# 🔄 Data Flow

```
User

↓

Menu

↓

BillingSystem

↓

Service Layer

↓

Database

↓

Repository

↓

FileManager

↓

.dat Files
```

---

# ✅ Features

- User Authentication
- Admin & Cashier Roles
- Customer Management
- Product Management
- Inventory Tracking
- Invoice Generation
- Sales Report
- Inventory Report
- Low Stock Report
- Persistent File Storage

---

# 🔮 Future Improvements

- SQLite / MySQL Integration
- GUI (Qt)
- PDF Invoice Generation
- GST & Discount Module
- Barcode Scanner Support
- Logging System
- Unit Testing
- Better Input Validation
- Search & Filtering
- Dashboard Analytics

---

# 📚 Learning Outcomes

This project helped in understanding

- Object-Oriented Programming
- Layered Software Architecture
- Repository Pattern
- Singleton Pattern
- Generic Programming with Templates
- Smart Pointer Memory Management
- Separation of Concerns
- File Handling in C++
- CMake Project Structure
- Real-world Software Design
