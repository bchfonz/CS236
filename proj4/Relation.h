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
            for(unsigned int i = 0; i < columns.size(); i++){
                
                newTupleVector.push_back(tuple.at(columns.at(i)));
                
            }
            result.addTuple(Tuple(newTupleVector));
            newTupleVector.clear();
        }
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
        
    }
    std::string getName(){
        return name;
    }
    Scheme getScheme(){
        return scheme;
    }
    std::string toString() const {
        // std::cout << "In relation toString" << std::endl;
        std::stringstream out;
        // std::cout << "Tuples size: " << tuples.size() << std::endl;
        
        for (auto& tuple : tuples){
            // std::cout << "Looping through tuples in toString" << std::endl;
            if(tuple.toString(scheme) == "\n"){
                // std::cout << "Test" << tuple.toString(scheme) << "for whitespace" << std::endl;
            }
            else{
                out << "  " << tuple.toString(scheme);
            }

            
            
        }
        // else{
        //     out << std::endl;
        // }
        
        return out.str();
    }
    unsigned int getTuplesSize(){
        return tuples.size();
    }


    static bool joinable(const Scheme& leftScheme, const Scheme& rightScheme, const Tuple& leftTuple, const Tuple& rightTuple) {
    // add code to test whether the tuples are joinable
    //Check if any of the names of the left scheme are the same as any of the ones in the right scheme
    //If none are the same it is joinable. 
    //If 1 or more are the same, check the tuples to see if any of the values of the tuples are the same.
    //If there are any values in the tuples that are the same then the two relations are joinable
    bool isJoinable = true;
        // std::cout << "In Joinable" << std::endl;
        // std::cout << "Left scheme size: " << leftScheme.size() << std::endl;
        // std::cout << "Right scheme size: " << rightScheme.size() << std::endl;
        // std::cout << "Left tuple size: " << leftTuple.size() << std::endl;
        // std::cout << "Right tuple size: " << rightTuple.size() << std::endl;
        for(unsigned int i = 0; i < leftScheme.size(); i++){
            // std::cout << "Left scheme" << std::endl;
            for(unsigned int j = 0; j < rightScheme.size(); j++){
                // std::cout << "Right scheme" << std::endl;
                if((leftScheme.at(i) == rightScheme.at(j)) && (leftTuple.at(i) != rightTuple.at(j))){
                    isJoinable = false;
                    return isJoinable;
                }
            }
            
        }

        // for (unsigned leftIndex = 0; leftIndex < leftScheme.size(); leftIndex++) {
        //     const std::string& leftName = leftScheme.at(leftIndex);
        //     const std::string& leftValue = leftTuple.at(leftIndex);
        //     std::cout << "left name: " << leftName << " value: " << leftValue << std::endl;
        //     for (unsigned rightIndex = 0; rightIndex < rightScheme.size(); rightIndex++) {
        //         const std::string& rightName = rightScheme.at(rightIndex);
        //         const std::string& rightValue = rightTuple.at(rightIndex);
        //         std::cout << "right name: " << rightName << " value: " << rightValue << std::endl;
        //     }
        
        // }
        // std::cout << "Returning" << std::endl;
        return isJoinable;
    }

    Relation join(const Relation& right) {
        // std::cout << "In Join" << std::endl;
        const Relation& left = *this;
        Scheme newScheme = joinSchemes(left.scheme, right.scheme);
        // std::cout << "newScheme: ";
        // for(auto& test: newScheme){
        //     std::cout << test << ", ";
        // }
        Relation result("result", newScheme);
        for (const Tuple& leftTuple : left.tuples) {
            for (const Tuple& rightTuple : right.tuples) {
                if(joinable(left.scheme, right.scheme, leftTuple, rightTuple)){
                    // std::cout << "Tuples are joinable" << std::endl;
                    Tuple t = joinTuple(left.scheme, right.scheme, leftTuple, rightTuple);
                    result.addTuple(t);
                    // std::cout << t.toString(newScheme);
                    // std::cout << "Here?" << std::endl;
                }
            }
        }
        // for(auto& test : tuples){
        //     test.toString(result.scheme);
        // }
        // std::cout << "Returning result of join" << std::endl;
        return result;
    }

    //Schemes are vectors of strings
    Scheme joinSchemes(Scheme scheme1, Scheme scheme2){
        // std::cout << "In Join schemes" << std::endl;
        std::vector<std::string> schemeVec;
        for(auto& name1 : scheme1){
            schemeVec.push_back(name1);
        }
        for(auto& name2 : scheme2){
            //Might need to switch from != to == I'm not sure exactly what the syntax is doing here
            if(find(schemeVec.begin(), schemeVec.end(), name2) == schemeVec.end()){
                schemeVec.push_back(name2);
            }
        }
        Scheme schemeResult = Scheme(schemeVec);
        return schemeResult;
    }
    //Schemes are vectors of strings
    Tuple joinTuple(const Scheme& leftScheme, const Scheme& rightScheme, const Tuple& leftTuple, const Tuple& rightTuple){
        // std::cout << "In Join tuples" << std::endl;
        std::vector<std::string> tupleVec;
        std::vector<std::string> rt;
        for(auto& val1 : leftTuple){
            tupleVec.push_back(val1);
        }
        for(auto& val2 : rightTuple){
            rt.push_back(val2);
        }
        bool add;
        unsigned int index = 0;
        for(auto& schemeRight : rightScheme){
            
            add = true;
            for(auto& schemeLeft : leftScheme){
                if(schemeLeft == schemeRight){
                    add = false;
                }
            }
            
            if(add == true){
                tupleVec.push_back(rt.at(index));
            }
            index++;
        }
        Tuple tupleResult = Tuple(tupleVec);
        // std::cout << "Returning new tuple" << std::endl;
        return tupleResult;
    }


    //Union function
    /*Union takes the tuples from that are created from the 
    rule evalutaion and addes them to a relation from the database
    */
    Relation weThePeople(Relation ruleEval){
        // std::cout << "In union" << std::endl;
        Relation& dataRel = *this;
        for(auto& ruleTuples : ruleEval.tuples){
            if(tuples.insert(ruleTuples).second == false){;
                // std::cout << "Already added: " << tuples.insert(ruleTuples).second << std::endl;
                
            }
            else{
                //print out new tuple(?)
                std::cout << "  " << ruleTuples.toString(ruleEval.scheme);
                dataRel.addTuple(ruleTuples);
            }   
        }
        // std::cout << "Relation from data base name: " << dataRel.getName() << std::endl;
        // std::cout << "Relation from data base, tuples size: " << dataRel.getTuplesSize() << std::endl;
        return dataRel;
    }
};
/*Project 4 overview
Use code from previous project to evalute/make the right side of the rule into relations
Join the relations on the right side of the rules
Project the left side on the right side
Rename to make it union compatible (the new name should match the one from the Schemes)
Add the tuples to the data base
Run the fixed point algorithm (Loop it until there are no new tuples added
For the fixed point algorithm, count the number of tuples in the data base before evaluating the rules*/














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