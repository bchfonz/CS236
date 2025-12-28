#pragma once
#include<vector>
#include<iostream>
#include "Parser.h"

class Parameter{
    private:
        Token param;
    public:
    Parameter(){}
    Parameter(Token  param){
        this->param = param;
    }

    std::string toString(){
        return param.getInput();
    }

    bool isConstant(){
        //I jsut have to check if the string starts with a ' or not to tell if it is a string or an ID 
        if(param.getType() == STRING){
            return true;
        }
        else{
            return false;
        }
    }

    
    
    //Will store  a list of Schemes, Facts, and Queries.
    //Schemes, facts, and queries can and should be stored in predicate objects

};