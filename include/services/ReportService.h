#pragma once

#include "Database.h"

class ReportService
{
private:
    Database& database;

public:
    explicit ReportService(Database& database);

    void inventoryReport() const;

    void salesReport() const;

    void lowStockReport(int threshold = 5) const;
};