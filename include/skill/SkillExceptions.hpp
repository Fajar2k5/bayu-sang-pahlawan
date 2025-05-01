#ifndef __SKILLEXCEPTIONS__HPP__
#define __SKILLEXCEPTIONS__HPP__

#include <exception>
#include <stdexcept>
#include <string>

class SkillException : public std::runtime_error {
public:
    explicit SkillException(const std::string& message)
        : std::runtime_error(message) {}
};
class SkillNotFoundException : public SkillException {
public:
    explicit SkillNotFoundException(const std::string& skillId)
        : SkillException("Skill not found: " + skillId) {}
};
class SkillAlreadyExistsException : public SkillException {
public:
    explicit SkillAlreadyExistsException(const std::string& skillId)
        : SkillException("Skill already exists: " + skillId) {}
};

#endif