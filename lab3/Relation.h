#pragma once
#include<vector>
#include<set>
#include<iostream>
#include "Scheme.h"
#include "Tuple.h"


class Relation {

    private:

    std::string name;
    Scheme scheme;
    std::set<Tuple> tuples;

    public:

    Relation(const std::string& name, const Scheme& scheme) : name(name), scheme(scheme) { }

    Relation select(int index, const std::string& value) const {
        Relation result(name, scheme);
        // add tuples to the result if they meet the condition
        for(auto& tuple: tuples){
            if(tuple.at(index) == value){
                result.addTuple(tuple);
            }
        }

        // std::set<Tuple>:: iterator it;
        // for(it = tuples.begin(); it != tuples.end(); it++){
        //     if(it.at(index) == &value){

        //     }
        // }
        return result;
    }


    void addTuple(const Tuple& tuple) {
    tuples.insert(tuple);
    }

    std::string toString() const {
    std::stringstream out;
    for (auto& tuple : tuples)
        out << tuple.toString(scheme) << std::endl;
    return out.str();
    }

};
