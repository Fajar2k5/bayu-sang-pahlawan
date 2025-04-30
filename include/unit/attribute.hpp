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

template<class T>
Attribute<T>::Attribute() : base(T()) {

}

template<class T>
Attribute<T>::Attribute(T baseValue) {
    this->base = baseValue;
    this->bonus = vector<pair<string, T> > ();
    this->multiplier = vector<pair<string, double> >();
}

template<class T>
Attribute<T>::~Attribute() {

}

template<class T>
Attribute<T>::Attribute(const Attribute& other) {
    this->base = other.base;
    this->bonus = other.bonus;
    this->multiplier = other.multiplier;
}

template<class T>
Attribute<T>& Attribute<T>::operator=(const Attribute& other) {
    this->base = other.base;
    this->bonus = other.bonus;
    this->multiplier = other.multiplier;
    return *this;
}

template<class T>
T Attribute<T>::getBase() {
    return base;
}

template<class T>
void Attribute<T>::setBase(T value) {
    this->base = value;
}

template<class T>
void Attribute<T>::addBase(T value) {
    this->base += value;
}

template<class T>
void Attribute<T>::addBonus(string key, T value) {
    for (auto it = this->bonus.begin(); it != this->bonus.end(); ++it)
    {
        if (it->first == key) {
            it->second = value;
            return;
        }
    }
    this->bonus.push_back(make_pair(key, value));
}

template<class T>
void Attribute<T>::removeBonus(string key) {
    for (auto it = this->bonus.begin(); it != this->bonus.end(); ++it)
    {
        if (it->first == key) {
            bonus.erase(it);
            return;
        }
    }
}

template<class T>
void Attribute<T>::addMultiplier(string key, double value) {
    this->multiplier.push_back(make_pair(key, value));
}

template<class T>
void Attribute<T>::removeMultiplier(string key) {
    for (auto it = this->multiplier.begin(); it != this->multiplier.end(); ++it)
    {
        if (it->first == key) {
            multiplier.erase(it);
            return;
        }
    }
}

template<class T>
T Attribute<T>::calculateValue() {
    T retVal = T();
    retVal += this->base;
    for (auto it = this->bonus.begin(); it != this->bonus.end(); ++it)
    {
        retVal += it->second;
    }
    for (auto it = this->multiplier.begin(); it != this->multiplier.end(); ++it)
    {
        retVal *= it->second;
    }
    return retVal;
}

#endif