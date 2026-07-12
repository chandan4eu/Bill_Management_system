# Billing Management System

A **Modern C++ (C++20)** console-based Billing Management System that simulates a real-world retail billing application. The project is built with a strong emphasis on clean software architecture, Object-Oriented Programming, Modern C++ practices, and modular design.

The application supports secure multi-user authentication, customer and inventory management, invoice generation, sales reporting, and persistent storage. It is designed as a portfolio project to demonstrate software engineering best practices rather than simply implementing CRUD operations.

---

# Overview

The Billing Management System allows retail stores or small businesses to efficiently manage customers, products, inventory, billing, and sales through a command-line interface.

The project follows a layered architecture with clear separation of responsibilities between authentication, business logic, persistence, and user interface. Modern C++ features such as STL containers, smart pointers, templates, exception handling, and RAII are used throughout the project.

---

---

# Architecture

The Billing Management System follows a modular and object-oriented architecture where each class is responsible for a single well-defined task. This separation of concerns improves maintainability, scalability, testability, and code readability.

The application is divided into two major layers:

- **Domain Layer** – Represents the real-world entities such as users, customers, products, and invoices.
- **Service Layer** – Handles authentication, billing operations, data management, sessions, and persistent storage.

---

## Core Components

### User

An abstract base class representing an authenticated user of the system. It stores common information such as user ID, username, and password hash, while defining a common interface for all user roles.

**Responsibilities**
- Store common user information
- Provide a common authentication interface
- Serve as the base class for all user types

---

### Admin

A specialized user with complete access to the system.

**Responsibilities**
- Manage users
- Manage products and inventory
- Manage customers
- Generate invoices
- View reports
- Access system configuration

---

### Cashier

A specialized user responsible for day-to-day billing operations.

**Responsibilities**
- Login to the system
- Create invoices
- Search customers
- View products
- Update customer information
- Print invoices

---

### Customer

Represents a customer registered in the billing system.

**Responsibilities**
- Store customer information
- Maintain customer records
- Support invoice generation
- Enable customer search and management

---

### Product

Represents an item available for sale.

**Responsibilities**
- Store product information
- Track inventory
- Maintain pricing
- Support stock updates after billing

---

### InvoiceItem

Represents a single product entry within an invoice.

**Responsibilities**
- Store product information
- Store purchased quantity
- Calculate subtotal for each item

---

### Invoice

Represents a complete customer invoice.

**Responsibilities**
- Store customer details
- Maintain purchased items
- Calculate subtotal
- Apply taxes and discounts
- Calculate final bill amount
- Maintain invoice history

---

### BillingSystem

Acts as the central controller of the application.

**Responsibilities**
- Coordinate all application modules
- Handle billing workflow
- Validate business rules
- Manage customer, product, and invoice operations

---

### Database

Acts as the application's in-memory data repository.

**Responsibilities**
- Store users
- Store customers
- Store products
- Store invoices
- Provide efficient data lookup using STL containers

---

### AuthManager

Responsible for authentication and authorization.

**Responsibilities**
- Validate user credentials
- Verify passwords
- Authenticate users
- Enforce role-based access control

---

### Session

Maintains the currently authenticated user during program execution.

**Responsibilities**
- Store active user session
- Provide access to the logged-in user
- Support login and logout operations

---

### FileManager

Handles persistent storage of application data.

**Responsibilities**
- Load data during application startup
- Save data before application exit
- Read and write users
- Read and write customers
- Read and write products
- Read and write invoices
- Maintain audit logs

---

## High-Level Architecture

```text
                           +----------------+
                           |      User      |
                           +----------------+
                             ▲           ▲
                             │           │
                      +-------------+ +-------------+
                      |    Admin    | |   Cashier   |
                      +-------------+ +-------------+
                              │
                              ▼
                       +---------------+
                       | AuthManager   |
                       +---------------+
                              │
                              ▼
                         +-----------+
                         |  Session  |
                         +-----------+

Customer ─────┐
Product ──────┼────────────► BillingSystem ◄──────────── Database
Invoice ──────┘                    │
                                   ▼
                             FileManager
```

### Design Principles

The architecture is designed around the following software engineering principles:

- Separation of Concerns (SoC)
- Single Responsibility Principle (SRP)
- Encapsulation
- Abstraction
- Inheritance
- Polymorphism
- Modular Design
- Reusability
- Scalability
- Maintainability

---

# Features

## Authentication & Authorization

- Secure multi-user login system
- Role-based access control (Admin and Cashier)
- Password hashing
- Session management
- Audit logging

## Customer Management

- Add new customers
- Update customer details
- Delete customers
- Search customers by ID
- View all registered customers

## Product & Inventory Management

- Add new products
- Update product details
- Delete products
- Search products
- Inventory tracking
- Automatic stock updates after billing
- Low stock alerts

## Billing

- Create invoices
- Select existing customers
- Add multiple products to an invoice
- Quantity validation
- Automatic subtotal calculation
- GST calculation
- Discount support
- Invoice history
- Printable bills

## Reports

- Daily sales report
- Monthly sales report
- Revenue summary
- Product-wise sales statistics
- Top-selling products
- Customer purchase history

## Data Persistence

- Automatic loading of data at startup
- Automatic saving before application exit
- Persistent file-based storage
- Separate storage for users, customers, products, invoices, and logs

---

# Tech Stack

| Category | Technology |
|----------|------------|
| Language | C++20 |
| Build System | CMake |
| IDE | Visual Studio Code |
| Compiler | GCC / G++ |
| Data Structures | STL (`vector`, `unordered_map`, `map`, `set`) |
| Memory Management | Smart Pointers (`std::unique_ptr`, `std::shared_ptr`) |
| Persistence | File I/O |
| Version Control | Git & GitHub |

---

# Object-Oriented Concepts

### Encapsulation

- Private data members
- Public interfaces
- Controlled access through getters and setters

### Inheritance

- Shared functionality through base classes
- Specialized behavior using derived classes

### Polymorphism

- Runtime polymorphism using virtual functions
- Role-based functionality
- Abstract interfaces

### Abstraction

- Clear separation of interface and implementation
- Modular class design

---

# Design Patterns

### Singleton

Ensures a single instance of shared components such as the database manager or session manager.

### Factory

Creates user objects (Admin, Cashier) without exposing object creation logic.

### Strategy

Supports interchangeable billing or discount policies without modifying invoice generation logic.

---

# Project Structure

```text
BillingManagementSystem/
│
├── build/                 # Generated build files
├── data/                  # Persistent storage
│   ├── users.dat
│   ├── customers.dat
│   ├── products.dat
│   ├── invoices.dat
│   └── logs.txt
│
├── docs/                  # Design documents
├── include/               # Header files
├── src/                   # Source files
├── tests/                 # Unit tests
│
├── .gitignore
├── CMakeLists.txt
└── README.md
```

---

# Build

Configure the project:

```bash
cmake -S . -B build
```

Build the project:

```bash
cmake --build build
```

---

# Run

Run the executable:

```bash
./build/BillingSystem
```

---

# Learning Objectives

This project demonstrates practical software engineering concepts using Modern C++, including:

- Modern C++ (C++20)
- Object-Oriented Programming (OOP)
- SOLID design principles
- Modular software architecture
- STL containers and algorithms
- Smart pointers and RAII
- Exception handling
- File handling and persistent storage
- Templates and generic programming
- Role-based authentication and authorization
- Design patterns (Singleton, Factory, Strategy)
- CMake-based project management
- Git and GitHub workflow