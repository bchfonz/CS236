#pragma once
#include<vector>
#include<iostream>
#include "Parser.h"

class Parameter{
    private:
        std::string param;
    public:
    Parameter(std::string param){
        this->param = param;
    }
    Parameter(){}

    std::string toString(){
        return param;
    }

    bool isConstant(){
        // std::cout << "In isConstant. Parameter = " << param << std::endl;
        if(param.find("'") == 0){
            return true;
        }
        else{
            return false;
        }
    }

    
    
    //Will store  a list of Schemes, Facts, and Queries.
    //Schemes, facts, and queries can and should be stored in predicate objects

};