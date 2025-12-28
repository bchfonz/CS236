#pragma once
#include <map>
#include <iostream>
#include "Relation.h"
#include "Scheme.h"
#include "Tuple.h"


class Database{

    public:
        std::map<std::string, Relation> data;
        Database(){}
        Database(std::map<std::string, Relation> data){
            this->data = data;
        }

    void addMap(std::string name, Relation rel){
        data.insert({name, rel});
    } 

    Relation getRelation(std::string relName){
        return data.at(relName);
    }

    unsigned int totalTuples(){
        unsigned int total = 0;
        for(auto& relation : data){
            total += relation.second.getTuplesSize();
        }
        return total;
    }

    // Scheme makeScheme(std::vector<std::string> names){
    //     Scheme myScheme(names);
    //     return myScheme;
    // }
    // Tuple makeTuple(std::vector<std::string> values){
    //     Tuple myTuple(values);
    //     return myTuple;
    // }



};


// class Database : public std::map<std::string, Relation> {

//     public:
    

//     Database(std::map<std::string, Relation> data) : std::map<std::string, Relation>(data) { }



// };