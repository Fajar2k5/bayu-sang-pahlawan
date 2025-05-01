#ifndef __EFFECTEXCEPTIONS__HPP__
#define __EFFECTEXCEPTIONS__HPP__

#include <exception>
#include <stdexcept>
#include <string>

class EffectException : public std::runtime_error {
public:
    explicit EffectException(const std::string& message)
        : std::runtime_error(message) {}
};
class EffectNotFoundException : public EffectException {
public:
    explicit EffectNotFoundException(const std::string& effectId)
        : EffectException("Effect not found: " + effectId) {}
};
class EffectAlreadyExistsException : public EffectException {
public:
    explicit EffectAlreadyExistsException(const std::string& effectId)
        : EffectException("Effect already exists: " + effectId) {}
};

#endif