#pragma once
#include<vector>
#include<iostream>
#include "Parser.h"
#include "Parameter.h"


class Predicate{
    private:
    std::string name;
    
    public:
    std::vector<Parameter> parameters;
    Predicate(){}
    Predicate(std::string name, std::vector<Parameter> parameters){
        this->name = name;
        this->parameters = parameters;
    }
    

    std::string toString(){
        std::string out;
        out = name + "(";
        for(unsigned int i = 0; i < parameters.size() - 1; i++){
            out += parameters[i].toString();
            out += ",";
        }
        out += parameters.back().toString();
        out += ")";
        return out;
        
    }

    
};
