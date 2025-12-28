#pragma once
#include<vector>
#include<set>
#include<iostream>
#include<iterator>
#include<algorithm>
#include "Predicate.h"
#include "Rule.h"
#include "Parameter.h"


class DatalogProgram{
private:
public:
    DatalogProgram(){};
    std::vector<Rule> rules;
    std::vector<Predicate> schemes;
    std::vector<Predicate> facts;
    std::vector<Predicate> queries;
    std::set<std::string> domain;
    

    void toString(){
        std::cout << "Schemes(" << schemes.size() << "):" << std::endl;
        for(unsigned int i = 0; i < schemes.size(); i++){
            std::cout << "  " << schemes[i].toString() << std::endl;
        }
        std::cout << "Facts(" << facts.size() << "):" << std::endl;
        for(unsigned int i = 0; i < facts.size(); i++){
            std::cout << "  " << facts[i].toString() << "." << std::endl;
        }
        std::cout << "Rules(" << rules.size() << "):" << std::endl;
        for(unsigned int i = 0; i < rules.size(); i++){
            std::cout << "  " << rules[i].toString() << std::endl;
        }
        std::cout << "Queries(" << queries.size() << "):" << std::endl;
        for(unsigned int i = 0; i < queries.size(); i++){
            std::cout << "  " << queries[i].toString() << "?" << std::endl;
        }
        std::cout << "Domain(" << domain.size() << "):" << std::endl;
        for(auto it = domain.begin(); it != domain.end(); it++){
            std::cout << "  " << *it << std::endl;
        }
        
    }


    

};
