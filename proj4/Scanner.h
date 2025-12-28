#pragma once
#include <string>
#include <sstream>
#include <iostream>
#include <cctype>
#include <vector>
#include "Token.h"


class Scanner{
    private:
    std::string input;
    unsigned int lineNumber = 1;
    std::vector<Token> tokens;
    public:
    unsigned int totalTokens;
    //What other variables do I need as input for my scanner?
    Scanner (){};
    Scanner(const std::string& input){
        this->input = input;
    }

    std::vector<Token> scanToken(){
        totalTokens = 0;
        while(input.size() > 0){
            // if(input.at(0) == '\n'){
            //     lineNumber++;
            // }
            // else if(input.at(0) == '\t' || input.at(0) == ' '){
            //     input = input.substr(1);
            // }
            while(input.size() > 1 && isspace(input.at(0))){
                if(input.at(0) == '\n'){
                    lineNumber++;
                }
                input.erase(0,1);
                if(input.size() == 1 && input.at(0) == '\n'){
                    lineNumber++;
                }
            }
            
            //Scans for "," Token
            if(input.at(0) == ','){
                //std::cout << "Adding COMMA token" << std::endl;
                Token t = Token(COMMA, ",", lineNumber);
                tokens.push_back(t);
                input.erase(0,1);
                totalTokens += 1;
            }
            //Scans for a period
            else if(input.at(0) == '.'){
                //std::cout << "Adding PERIOD" << std::endl;
                Token t = Token(PERIOD, ".", lineNumber);
                tokens.push_back(t);
                input.erase(0,1);
                totalTokens += 1;
            }
            else if(input.at(0) == '?'){
                Token t = Token(Q_MARK, "?", lineNumber);
                tokens.push_back(t);
                input.erase(0,1);
                totalTokens += 1;
            }
            else if(input.at(0) == '('){
                Token t = Token(LEFT_PAREN, "(", lineNumber);
                tokens.push_back(t);
                input.erase(0,1);
                totalTokens += 1;
            }
            else if(input.at(0) == ')'){
                Token t = Token(RIGHT_PAREN, ")", lineNumber);
                tokens.push_back(t);
                input.erase(0,1);
                totalTokens += 1;
            }
            else if(input.substr(0,2) == ":-"){
                //std::cout << "Adding COLON_DASH" << std::endl;
                Token t = Token(COLON_DASH, ":-", lineNumber);
                tokens.push_back(t);
                input.erase(0,2);
                totalTokens += 1;
            }
            else if(input.at(0) == ':'){
                Token t = Token(COLON, ":", lineNumber);
                tokens.push_back(t);
                input.erase(0,1);
                totalTokens += 1;
            }
            else if(input.at(0) == '*'){
                Token t = Token(MULTIPLY, "*", lineNumber);
                tokens.push_back(t);
                input.erase(0,1);
                totalTokens += 1;
            }
            else if(input.at(0) == '+'){
                Token t = Token(ADD, "+", lineNumber);
                tokens.push_back(t);
                input.erase(0,1);
                totalTokens += 1;
            }
            else if(std::isalpha(input.at(0))){
                std::string id;
                id += input.at(0);
                input.erase(0,1);
                //std::cout << id << std::endl;
                while(isalpha(input.at(0)) || isdigit(input.at(0))){
                    id += input.at(0);
                    input.erase(0,1);
                    //std::cout << input << std::endl;
                    //std::cout << id << std::endl;
                }
                //std::cout << id << std::endl;
                if(id == "Schemes"){
                    Token t = Token(SCHEMES, "Schemes", lineNumber);
                    tokens.push_back(t);
                    totalTokens += 1;
                }
                else if(id == "Facts"){
                    Token t = Token(FACTS, "Facts", lineNumber);
                    tokens.push_back(t);
                    totalTokens += 1;
                }
                else if(id == "Rules"){
                    Token t = Token(RULES, "Rules", lineNumber);
                    tokens.push_back(t);
                    totalTokens += 1;
                }
                else if(id == "Queries"){
                    Token t = Token(QUERIES, "Queries", lineNumber);
                    tokens.push_back(t);
                    totalTokens += 1;
                }
                else{
                    Token t = Token(ID, id, lineNumber);
                    tokens.push_back(t);
                    totalTokens += 1;
                }
            }
            else if(input.at(0) == '\''){
                int startLine = lineNumber;
                //std::cout << "Adding string" << std::endl;
                std::string writtenString;
                writtenString += input.at(0);
                input.erase(0,1);
                //std::cout << input << std::endl;
                while(input.size() >= 1 && input.at(0) != '\''){
                    //std::cout << input << std::endl;
                    //std::cout << "Inifinite loop in here?" << std::endl;
                    if(input.at(0) == '\n'){
                        lineNumber++;
                    }
                    writtenString += input.at(0);
                    input.erase(0,1);
                }
                // writtenString += input.at(0);
                // input.erase(0,1);
                if(input.size() == 0 && writtenString.back() != '\''){
                        //std::cout << "No single quote" << std::endl;
                        Token t = Token(UNDEFINED, writtenString, startLine);
                        tokens.push_back(t);
                        totalTokens += 1;
                    }
                else{
                    //std::cout << "Accepted string" << std::endl;
                    writtenString += input.at(0);
                    input.erase(0,1);
                    Token t = Token(STRING, writtenString, startLine);
                    tokens.push_back(t);
                    totalTokens += 1;
                }
            }
            else if(input.at(0) == '#'){
                std::string comment;
                while(input.at(0) != '\n'){
                    comment += input.at(0);
                    input.erase(0,1);
                }
                // Token t = Token(COMMENT, comment, lineNumber);
                // tokens.push_back(t);
                // totalTokens += 1;
            }
            else{
                if(isspace(input.at(0))){
                    input = input.substr(1);
                }
                else{
                    //std::cout << "Adding undefined" << std::endl;
                    std::string undef = input.substr(0,1);
                    Token t = Token(UNDEFINED, undef, lineNumber);
                    input.erase(0,1);
                    tokens.push_back(t);
                    totalTokens += 1;
                }
            }

        }
        Token t = Token(END, "", lineNumber);
        tokens.push_back(t);
        totalTokens += 1;
        return tokens;
    }
    void print(){
        //Take each element in the vector, call toString for each element to print out all the tokens
        for(unsigned int i = 0; i < tokens.size(); i++){
            std::string output = tokens[i].toString();
            std::cout << output << std::endl;
        }
        std::cout << "Total Tokens = " << totalTokens << std::endl;
    }
    

};