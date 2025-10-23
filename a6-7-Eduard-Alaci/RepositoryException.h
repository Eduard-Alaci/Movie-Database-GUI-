#pragma once
#include <stdexcept>

class RepositoryException : public std::exception {
private:
    std::string message;
public:
    RepositoryException(const std::string& msg) : message(msg) {}
    const char* what() const noexcept override { return message.c_str(); }
};
