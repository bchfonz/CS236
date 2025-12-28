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
    Predicate(std::string name){
        this->name = name;
    }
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

    std::string getName(){
        return name;
    }
    std::vector<std::string> getParameter(){
        std::vector<std::string> paramString;
        for(unsigned int i = 0; i < parameters.size(); i++){
            paramString.push_back(parameters.at(i).toString());
        }
        return paramString;
    }

    std::vector<Parameter> getParameter2(){
        return parameters;
    }
};
