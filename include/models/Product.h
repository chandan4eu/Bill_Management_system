#pragma once

#include <string>

#include "../interfaces/IEntity.h"

class Product : public IEntity
{
private:
    int id;
    std::string name;
    double price;
    int quantity;

public:
    Product(
        int id,
        const std::string& name,
        double price,
        int quantity);

    int getId() const override;

    std::string getName() const;

    double getPrice() const;

    int getQuantity() const;

    void setName(const std::string& name);

    void setPrice(double price);

    void setQuantity(int quantity);
};