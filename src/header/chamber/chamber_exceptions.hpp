#ifndef _H_CHAMBER_EXCEPTIONS_HPP_
#define _H_CHAMBER_EXCEPTIONS_HPP_

#include <stdexcept>
#include <string>

class ChamberException : public std::runtime_error {
public:
    explicit ChamberException(const std::string& message = "Unknown chamber exception")
        : std::runtime_error("ChamberException: " + message) {}
};

class ChamberNullPointerException : public ChamberException {
public:
    explicit ChamberNullPointerException(const std::string& message = "Null pointer encountered")
        : ChamberException("NullPointerException: " + message) {}
};

class ChamberLogicException : public ChamberException {
public:
    explicit ChamberLogicException(const std::string& message = "Game logic error")
        : ChamberException("LogicException: " + message) {}
};

#endif