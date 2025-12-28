#pragma once
#include "Database.h"
#include "DatalogProgram.h"
#include <iostream>

//Take as input the DatalogProgram
class Interpreter{
    public:
        DatalogProgram datProg;
        Database datBase;
        Interpreter(DatalogProgram datProg){
            this->datProg = datProg;
        }


    //Cant make map and then go back through and edit. So double loop and make the relation and then push the tuples
    //from the facts into the relation and then push the finished relation into the the map
    void makeDatabase(){
        // std::cout << "Entered makeDatabase" << datProg.schemes.size() << " " << datProg.facts.size() << std::endl;
        for(unsigned int i = 0; i < datProg.schemes.size(); i++){

            //Makes a new relation for each scheme predicate
            Relation tempRel(datProg.schemes.at(i).getName(), Scheme(datProg.schemes.at(i).getParameter()));
            for(unsigned int j = 0; j < datProg.facts.size(); j++){
                // std::cout << "In for" << std::endl;
                if(datProg.facts.at(j).getName() == tempRel.getName()){
                    // std::cout << "In if" << std::endl;
                    //Adds tuple for each fact predicate
                    tempRel.addTuple(Tuple(datProg.facts.at(j).getParameter()));
                }
            }   
            // std::cout << "Relationship being added to database: " << tempRel.toString() << std::endl;
            

            // std::vector<std::string> tempVec = {"Scheme"};
            // Tuple tempTuple = std::vector<std::string> {"tuple"};
            // Relation newRel("hi", tempVec);
            // newRel.addTuple(tempTuple);
            // std::cout << newRel.toString();
            // //Adds the realtion to the dataBase map
            datBase.addMap(datProg.schemes.at(i).getName(), tempRel);
        }
    }

    //Function that evaluates one query predicate and returns a relation
    Relation evalQuery(Predicate query){
        bool isConst;
        std::map<std::string, unsigned int> varIndex;
        std::vector<std::string> allParam;
        std::vector<std::string> order;
        std::vector<unsigned int> variables;
        Relation selRel;

        std::vector<Parameter> queryParam = query.getParameter2();
        Relation tempRel = datBase.getRelation(query.getName());
        // std::cout << "Current reationship: " << tempRel.toString() << std::endl;
        // std::cout << "Getting here?" << std::endl;

        //Doing all the selects
        for(unsigned int i = 0; i < queryParam.size(); i++){
            // std::cout << "Loop to check for constants" << std::endl;
            // std::string testConst = "'Constant'";
            // std::string testVar = "Variable";
            // bool testConst = false;
            isConst = queryParam.at(i).isConstant();
            if(isConst == true){
                // std::cout << "Starting select 1" << std::endl;
                tempRel = tempRel.select1(i, queryParam.at(i).toString());
                // std::cout << "Finished select 1" << std::endl;
                allParam.push_back(queryParam.at(i).toString());
            }
            if(isConst == false){
                // std::cout << "VAR" << std::endl;
                if(varIndex.find(queryParam.at(i).toString()) == varIndex.end()){
                    varIndex.insert({queryParam.at(i).toString(), i});
                    allParam.push_back(queryParam.at(i).toString());
                    order.push_back(queryParam.at(i).toString());
                    variables.push_back(i);
                }
                else{
                    // std::cout << "Starting select 2" << std::endl;
                    allParam.push_back(queryParam.at(i).toString());
                    tempRel = tempRel.select2(varIndex.at(queryParam.at(i).toString()), i);
                    // std::cout << "Finished select 2" << std::endl;
                }
               
                
            }
        }
        //Do the projects
        // std::cout << "Starting project. Variables size: " << variables.size() << std::endl;
        Relation projRel = tempRel.project(variables);

        //Do the rename
        // std::cout << "Starting rename" << std::endl;
        Relation renameRel = projRel.rename(order);

        // std::cout << "# of tuples: " << renameRel.getTuplesSize() << std::endl;
        std::cout << renameRel.getName() << "(";
        for(unsigned int k = 0; k < allParam.size() - 1; k++){
            std::cout << allParam.at(k) << ",";
        }
        std::cout << allParam.at(allParam.size() - 1);
        std::cout << ")? ";
        if(renameRel.getTuplesSize() == 0){
            std::cout << "No" << std::endl;
        }
        else{
            std::cout << "Yes (" << renameRel.getTuplesSize() << ")" << std::endl;
        }

        std::cout << renameRel.toString();
        // std::cout << "Finsished realtion toString" << std::endl;

        //Use predicate to pull Relation from the map
        //Use select operation to select the tuples from the relation that matcht the query
        /*Iterate over parameters in query. If param is const, select the tuples from the 
        relation that have the same value as the constant in the same positiion as the constant.*/
        /*If param is variable and the var appears later in the query, select the tuples from the 
        relation that have the same value in both positions where the variable name appears.*/
        varIndex.clear();
        variables.clear();
        order.clear();
        return renameRel;
    }

    void allQueries(){
        // std::cout << "1" << std::endl;
        for(unsigned int i = 0; i < datProg.queries.size(); i++){
            // std::cout << "Looping through queries" << std::endl;
            evalQuery(datProg.queries.at(i));
        }
        // std::cout << "3" << std::endl;
    }




    //Make a function that evalutates all queries. Probably using the evalQuery function 


};
