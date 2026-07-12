#pragma once

#include <memory>
#include <vector>

#include "Database.h"
#include "../models/Product.h"

class ProductService
{
private:
    Database& database;

public:
    explicit ProductService(Database& database);

    void addProduct(const std::shared_ptr<Product>& product);

    std::shared_ptr<Product> getProduct(int id) const;

    bool containsProduct(int id) const;

    void removeProduct(int id);

    std::vector<std::shared_ptr<Product>> getAllProducts() const;
};