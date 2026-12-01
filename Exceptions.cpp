/**
* @file Exceptions.cpp
 * @brief Implements the custom exception classes.
 */

#include "Exceptions.h"

const char* FileOpenException::what() const noexcept {
    return msg.c_str();
}

const char* ParseException::what() const noexcept {
    return msg.c_str();
}