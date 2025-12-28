#pragma once
#include<string>
#include<sstream>


//enum creates a list with a number value associated with it
enum TokenType{
    COMMA, PERIOD, Q_MARK, LEFT_PAREN, RIGHT_PAREN, COLON, COLON_DASH, MULTIPLY, ADD, SCHEMES, FACTS, RULES, QUERIES, ID, STRING, COMMENT, END, UNDEFINED, 
};

class Token{
    private:
        TokenType type;
        std::string input;
        unsigned int line;
    public:
        Token(){};
        Token(TokenType type, std::string input, unsigned int line){
            this->type = type;
            this->input = input;
            this->line = line;
        }


    TokenType getType() const{
        return type;
    }

    std::string getInput(){
        return input;
    }    

    std::string toString() const{
        std::stringstream out;
        std::string typeString = typeName(type);
        out << "(" << typeString << "," << "\"" << input << "\"" << "," << line << ")";
        return out.str();
    }

    std::string typeName(TokenType type) const{
        std::string enumToString;
        switch(type){
            case COMMA:
                enumToString = "COMMA";
                break;
            case COLON:
                enumToString = "COLON";
                break;
            case PERIOD:
                enumToString = "PERIOD";
                break;
            case Q_MARK:
                enumToString = "Q_MARK";
                break;   
            case LEFT_PAREN:
                enumToString = "LEFT_PAREN";
                break;
            case RIGHT_PAREN:
                enumToString = "RIGHT_PAREN";
                break;
            case COLON_DASH:
                enumToString = "COLON_DASH";
                break;
            case MULTIPLY:
                enumToString = "MULTIPLY";
                break;
            case ADD:
                enumToString = "ADD";
                break;
            case SCHEMES:
                enumToString = "SCHEMES";
                break;
            case FACTS:
                enumToString = "FACTS";
                break;
            case RULES:
                enumToString = "RULES";
                break;
            case QUERIES:
                enumToString = "QUERIES";
                break;
            case ID:
                enumToString = "ID";
                break;
            case STRING:
                enumToString = "STRING";
                break;
            case COMMENT:
                enumToString = "COMMENT";
                break;
            case END:
                enumToString = "EOF";
                break;
            default:
                enumToString = "UNDEFINED";
        }
        return enumToString;
    }

    
};
