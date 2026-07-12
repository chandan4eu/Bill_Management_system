#include "../../include/services/ProductService.h"

ProductService::ProductService(Database& database)
    : database(database)
{
}

void ProductService::addProduct(const std::shared_ptr<Product>& product)
{
    database.addProduct(product);
}

std::shared_ptr<Product> ProductService::getProduct(int id) const
{
    return database.getProduct(id);
}

bool ProductService::containsProduct(int id) const
{
    return database.containsProduct(id);
}

void ProductService::removeProduct(int id)
{
    database.removeProduct(id);
}

std::vector<std::shared_ptr<Product>> ProductService::getAllProducts() const
{
    return database.getAllProducts();
}