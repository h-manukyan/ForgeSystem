#ifndef FORGE_CORE_ERROR_H
#define FORGE_CORE_ERROR_H

#include <string>
#include <utility>

namespace forge::core {
    enum class ErrorType {
        InvalidArgument,
        InsufficientResource,
        Overflow,
        InternalError
    };

    class Error {
        private:
            ErrorType type_;
            std::string message_;

        public:
            Error(ErrorType type, std::string message) : type_(type), message_(std::move(message)) {}

            ErrorType getType() const {return type_;}
            const std::string& getMessage() const {return message_;}
    };

}

#endif