#pragma once
#include <vector>
#include <iostream>
#include "Token.h"
#include "Predicate.h"
#include "DatalogProgram.h"

class Parser {
    private:
    DatalogProgram DatProg;
    std::vector<Token> tokens;
    std::string predName;
    Parameter tempParam;
    std::vector<Parameter> param;
    std::vector<Predicate> pred;
    Predicate currentPred;
    Predicate headPred;
    public:
    Parser(){};
    Parser(const std::vector<Token>& tokens){
        this->tokens = tokens;
    }

    
    TokenType tokenType() const {
        //Returns enum TokenType
        return tokens.at(0).getType();
    }
    void advanceToken() {
        //Advances through vector of Tokens
        tokens.erase(tokens.begin());
    }
    void throwError() {
        // std::cout << "error" << std::endl;
        throw(tokens.at(0));
    }
    void match(TokenType t){
        //In the vector of tokens, each token has a token type.
        //This function tests to see if the TokenType of the current token fromm the vector matches t
        //std::cout << "match: " << t << std::endl;
        if(tokenType() == t){
            advanceToken();
        }
        else{
            throwError();
        }
    }

    void setName(){
        predName = tokens.at(0).getInput();
    }
    void makeParam(){
        tempParam = Parameter(tokens.at(0).getInput());
        param.push_back(tempParam);
    }


    void parse(){
        // Predicate tempPred;
        // Parameter tempParam;
        // Rule tempRule;
        match(SCHEMES);
        match(COLON);
        scheme();
        schemeList();
        match(FACTS);
        match(COLON);
        factList();
        match(RULES);
        match(COLON);
        ruleList();
        match(QUERIES);
        match(COLON);
        query();
        queryList();
        match(END);
        addDomain();
    }


    void schemeList(){
        if(tokenType() == ID){
            scheme();
            schemeList();
        }
        else{
        }
    }
    void factList(){
        if(tokenType() == ID){
            fact();
            factList();
        }
        else{}
    }
    void ruleList(){
        if(tokenType() == ID){
            rule();
            ruleList();
        }
        else{}
    }
    void queryList(){
        if(tokenType() == ID){
            query();
            queryList();
        }
        else{} 
    }

    void scheme(){
        setName();
        match(ID);
        match(LEFT_PAREN);
        makeParam();
        match(ID);
        idList();
        match(RIGHT_PAREN);
        currentPred = Predicate(predName, param);
        DatProg.schemes.push_back(currentPred);
        param.clear();
    }
    void fact(){
        // std::cout << "calling fact" << std::endl;
        setName();
        match(ID);
        match(LEFT_PAREN);
        makeParam();
        match(STRING);
        stringList();
        match(RIGHT_PAREN);
        match(PERIOD);
        currentPred = Predicate(predName, param);
        DatProg.facts.push_back(currentPred);
        param.clear();
    }
    void rule(){
        pred.clear();
        headPredicate();
        match(COLON_DASH);
        predicate();
        predicateList();
        match(PERIOD);
        Rule rls = Rule(headPred, pred);
        DatProg.rules.push_back(rls);

    }
    void query(){
        predicate();
        match(Q_MARK);
        DatProg.queries.push_back(currentPred);
    }

    void headPredicate(){
        setName();
        match(ID);
        match(LEFT_PAREN);
        makeParam();
        match(ID);
        idList();
        match(RIGHT_PAREN);
        headPred = Predicate(predName, param);
        param.clear();
    }
    void predicate(){
        setName();
        match(ID);
        match(LEFT_PAREN);
        parameter();
        parameterList();
        match(RIGHT_PAREN);
        currentPred = Predicate(predName, param);
        pred.push_back(currentPred);
        param.clear();
    }

    void predicateList(){
        if(tokenType() == COMMA){
            match(COMMA);
            predicate();
            predicateList();
        }
        else{}
    }
    void parameterList(){
        if(tokenType() == COMMA){
            match(COMMA);
            parameter();
            parameterList();
        }
        else{}
    }
    void stringList(){
        if(tokenType() == COMMA){
            match(COMMA);
            makeParam();
            match(STRING);
            stringList();
        }
        else{}
    }
    void idList() {
        if (tokenType() == COMMA) {
            match(COMMA);
            makeParam();
            match(ID);
            idList();
        } 
        else {}
    }
    void parameter(){
        makeParam();
        if(tokenType() == ID){
            match(ID);
        }
        else if(tokenType() == STRING){
            match(STRING);
        }
        

    }
    void addDomain(){
        for(unsigned int i = 0; i <  DatProg.facts.size(); i++){
            for(unsigned int j = 0; j < DatProg.facts[i].parameters.size(); j++){
                DatProg.domain.insert(DatProg.facts[i].parameters[j].toString());
            }
        }

            






        //DatProg.domainToString();
        //std::cout << tempParam.toString() << std::endl;
        // Parameter dom = Parameter(tokens.at(0).getInput());
        // bool add;
        // if(DatProg.domain.size() == 0){
        //     DatProg.domain.push_back(dom);
        //     // std::cout << "pushing " << dom.toString() << "into domain vector" << std::endl;
        //     // std::cout << "domain vector size: " << DatProg.domain.size() << std::endl;
        // }
        // else if(DatProg.domain.size() > 0){
        //     for(int i = 0; i < DatProg.domain.size(); i++){
        //         if(DatProg.domain[i].toString() == dom.toString()){
        //             add = false;
        //             break;
        //         }
        //         else{
        //             add = true;
        //         }
        //     }
        //     if(add == true){
        //         DatProg.domain.push_back(dom);
        //         // std::cout << "pushing " << dom.toString() << "into domain vector" << std::endl;
        //         // std::cout << "domain vector size: " << DatProg.domain.size() << std::endl;
        //     }
        //     else{}
        // }
        
    }

    DatalogProgram getDatalog(){
        return DatProg;
    }

    void print(){
        DatProg.toString();
    }

  
};