#include "forge/core/Forge.h"

#include <iostream>

namespace forge
{
    Forge::Forge(const std::string& input, int initialValue) : name(input), resource(initialValue) {std::cout << "Forge constructed: " << name << "\n";}
    Forge::~Forge(){std::cout << "Forge destroyed: " << name << "\n";}
    Forge::Forge(const Forge& other):name(other.name), resource(other.resource){}


    void Forge::SetResourceValue(int value){resource.SetValue(value);}
    int Forge::GetResourceValue() const{return resource.GetValue();}
    core::Result<int> Forge::AddResource(int amount)
    {
        switch (resource.Add(amount))
        {
            case ConsumeResult::Success:
                return core::Result<int>::success(resource.GetValue());
            case ConsumeResult::InvalidAmount:
                return core::Result<int>::failure(
                    {core::ErrorType::InvalidArgument, "Resource addition requires a nonnegative amount"});
            case ConsumeResult::Overflow:
                return core::Result<int>::failure(
                    {core::ErrorType::Overflow, "Resource addition exceeds the maximum balance"});
            case ConsumeResult::InsufficientResource:
                break;
        }

        return core::Result<int>::failure(
            {core::ErrorType::InternalError, "Unexpected result from resource addition"});
    }
    core::Result<int> Forge::ConsumeResource(int amount)
    {
        switch (resource.Consume(amount))
        {
            case ConsumeResult::Success:
                return core::Result<int>::success(resource.GetValue());
            case ConsumeResult::InvalidAmount:
                return core::Result<int>::failure(
                    {core::ErrorType::InvalidArgument, "Resource consumption requires a nonnegative amount"});
            case ConsumeResult::InsufficientResource:
                return core::Result<int>::failure(
                    {core::ErrorType::InsufficientResource, "Requested amount exceeds the resource balance"});
            case ConsumeResult::Overflow:
                break;
        }

        return core::Result<int>::failure(
            {core::ErrorType::InternalError, "Unexpected result from resource consumption"});
    }

    const std::string& Forge::GetName() const {return this->name;}
    void Forge::SetName(const std::string& newName){ if (!newName.empty()){this->name = newName;}}
}