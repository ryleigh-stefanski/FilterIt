#include "Param.h"
#include <stdexcept>

Param::Param(std::string name, std::string valuePair){
    this->name = name;
    this->valuePair =  valuePair;
}

Param::Param(){
    name = "";
    valuePair = "";
}

Param::~Param(){
    
}

std::string Param::getName() const{
    return name;
}

void Param::setName(std::string newName){
    name = newName;
}

std::string Param::getValue() const{
    return valuePair;
}

void Param::setValue(std::string newValuePair){
    valuePair = newValuePair;
}

int Param::toInt(){
    try {
        return std::stoi(valuePair);
    }
    catch(std::invalid_argument){
        throw std::runtime_error("Value cannot be converted");
    }
}

double Param::toDouble(){
    try {
        return std::stoi(valuePair);
    }
    catch(std::invalid_argument){
        throw std::runtime_error("Value cannot be converted");
    }
}

bool Param::toBool(){
    if (valuePair == "true"||valuePair == "1")
    {
        return true;
    }
    else if (valuePair == "false"||valuePair == "0")
    {
        return false;
    }
    else{
        throw std::runtime_error("Value cannot be converted");
    }
    
}