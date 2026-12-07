#include <iostream>

#include "forge/core/Forge.h"

int main()
{
    forge::Forge forge("ForgeOne", 10);
    std::cout << "Initial balance: " << forge.GetResourceValue() << '\n';

    const auto addition = forge.AddResource(5);
    if (addition.hasValue())
    {
        std::cout << "After adding 5: " << addition.value() << '\n';
    }
    else
    {
        std::cout << "Could not add 5: " << addition.error().getMessage() << '\n';
    }

    const auto negativeAddition = forge.AddResource(-3);
    if (negativeAddition.hasValue())
    {
        std::cout << "After adding -3: " << negativeAddition.value() << '\n';
    }
    else
    {
        std::cout << "Could not add -3: " << negativeAddition.error().getMessage() << '\n';
    }

    std::cout << "Final balance: " << forge.GetResourceValue() << '\n';
}
