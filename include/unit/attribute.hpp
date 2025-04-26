#include <iostream>
#include <vector>
#include <string>
using namespace std;

#ifndef ATTRIBUTE_H
#define ATTRIBUTE_H

template<class T>
class Attribute
{
private:
    T base;
    vector<pair<string, T>> bonus;
    vector<pair<string, double>> multiplier;
public:
    Attribute();
    Attribute(T baseValue);
    ~Attribute();
    Attribute(const Attribute& other);
    Attribute& operator=(const Attribute& other);
    T getBase();
    void setBase(T value);
    void addBase(T value);
    void addBonus(string key, T value);
    void removeBonus(string key);
    void addMultiplier(string key, double value);
    void removeMultiplier(string key);
    T calculateValue();
};

#endif