#include "../include/services/BillingSystem.h"

#include <exception>
#include <iostream>

int main()
{
    try
    {
        BillingSystem billingSystem;
        billingSystem.run();
    }
    catch (const std::exception& ex)
    {
        std::cerr << "Application Error: "
                  << ex.what()
                  << '\n';
        return 1;
    }
    catch (...)
    {
        std::cerr << "Unknown error occurred.\n";
        return 1;
    }

    return 0;
}