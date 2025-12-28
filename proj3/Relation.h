#pragma once
#include<vector>
#include<set>
#include<map>
#include<iostream>
#include "Scheme.h"
#include "Tuple.h"


class Relation {

    private:

    std::string name;
    Scheme scheme;
    std::set<Tuple> tuples;

    public:
    Relation(){}
    Relation(const std::string& name, const Scheme& scheme) : name(name), scheme(scheme) { }

    Relation select1(unsigned int index, const std::string& value) const {
        Relation result(name, scheme);
        // add tuples to the result if they meet the condition
        for(auto& tuple: tuples){
            if(tuple.at(index) == value){
                result.addTuple(tuple);
            }
        }
        return result;
    }

    Relation select2(unsigned int index1, unsigned int index2) const{
        Relation result(name, scheme);
        for(auto& tuple : tuples){
            if(tuple.at(index1) == tuple.at(index2)){
                result.addTuple(tuple);
            }
        }
        return result;
    }

    //Take in as a parameter a list (maybe a vector will work) of the columns that are being projected
    Relation project(std::vector<unsigned int> columns){
        //Create new scheme
        // std::cout << "In project" << std::endl;
        Scheme newScheme;
        std::vector<std::string> newSchemeVector;
        for(unsigned int j = 0; j < columns.size(); j++){
            newSchemeVector.push_back(scheme.at(columns.at(j)));
            newScheme = Scheme(newSchemeVector);
        }
        //creat new relation w/ the new scheme
        Relation result(name, newScheme);
        newScheme.clear();
        //Insert the tuples from the same columns as the schemes
        
        for(auto& tuple : tuples){
            // std::cout << "Adding tuples" << std::endl;
            std::vector<std::string> newTupleVector;
            // newTupleVector.push_back(tuples.at(columns.at(i)));
            for(unsigned int i = 0; i < columns.size(); i++){
                
                newTupleVector.push_back(tuple.at(columns.at(i)));
                // std::cout << "Tuples being added: " << newTupleVector.at(i);
                
            }
            result.addTuple(Tuple(newTupleVector));
            newTupleVector.clear();
        }


        // input std::vector<std::string> vars, std::map<std::string, unsigned int> index
        // Relation result(name, scheme);
        // std::vector<std::string> newTuple;
        // for(auto& tuple : tuples){
        //     newTuple.clear();
        //     for(unsigned int i = 0; i < tuple.size(); i++){
        //         for(auto& variable : vars){
        //             if(i == index.at(variable)){
        //                 newTuple.push_back(tuple.at(i));
        //             }
        //         }
        //     }
        //     result.addTuple(newTuple);
        // }
        return result;
    }

    Relation rename(std::vector<std::string> vars){
        Relation result(name, vars);
        for(auto& tuple : tuples){
            result.addTuple(tuple);
        }
        return result;

    }


    void addTuple(const Tuple& tuple) {
        tuples.insert(tuple);
        // for(auto& tupled : tuples) {
        //     std::cout << "Inserting: " << tupled.toString(scheme) << std::endl;
        // }
        
    }

    std::string getName(){
        return name;
    }




    std::string toString() const {
        // std::cout << "In relation toString" << std::endl;
        std::stringstream out;
        for (auto& tuple : tuples){
            // std::cout << "Looping through tuples in toString" << std::endl;
            out << tuple.toString(scheme) << std::endl;
            
        }
        return out.str();
    }

    unsigned int getTuplesSize(){
        return tuples.size();
    }

};



        // std::set<Tuple>:: iterator it;
        // for(it = tuples.begin(); it != tuples.end(); it++){
        //     if(it.at(index) == &value){

        //     }
        // } 





                // //Create new scheme
        // std::vector<std::string> newSchemeVector;
        // for(unsigned int j = 0; j < columns.size(); j++){
        //     newSchemeVector.push_back(scheme.at(columns.at(j)));
        // }
        // //creat new relation w/ the new scheme
        // Relation result(name, Scheme(newSchemeVector));

        // //Insert the tuples from the same columns as the schemes
        // std::vector<std::string> newTupleVector;
        // for(unsigned int i = 0; i < columns.size(); i++){
        //     for(auto& tuple: tuples){
        //         newTupleVector.push_back(tuple.at(columns.at(i)));
        //         result.addTuple(Tuple(newTupleVector));
        //     }
        // }