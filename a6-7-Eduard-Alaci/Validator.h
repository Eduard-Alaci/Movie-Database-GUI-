#pragma once
#include "Movie.h"
#include <stdexcept>

class ValidatorException : public std::exception {
private:
    std::string message;
public:
    ValidatorException(const std::string& msg) : message(msg) {}
    const char* what() const noexcept override { return message.c_str(); }
};

class MovieValidator {
public:
    static void validate(const Movie& m);
};
