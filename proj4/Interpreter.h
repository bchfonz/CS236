#pragma once
#include "Database.h"
#include "DatalogProgram.h"
#include <iostream>

//Take as input the DatalogProgram
class Interpreter{
    public:
        unsigned int passes;
        bool evalAgain = true;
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
                if(datProg.facts.at(j).getName() == tempRel.getName()){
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
        Relation projRel = tempRel.project(variables);

        //Do the rename
        Relation renameRel = projRel.rename(order);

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
            std::cout << "Yes(" << renameRel.getTuplesSize() << ")" << std::endl;
            // if(renameRel.getTuplesSize() >= 1){
                
            // }
            // else{
            //     std::cout << "Yes(" << renameRel.getTuplesSize() << ")" << std::endl;
            // }
        }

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
        std::cout << std::endl << "Query Evaluation" << std::endl;
        for(unsigned int i = 0; i < datProg.queries.size(); i++){
            // std::cout << "Looping through queries" << std::endl;
            Relation temp = evalQuery(datProg.queries.at(i));
            std::cout << temp.toString();
        }
        // std::cout << "3" << std::endl;
    }

    Relation evalPred(Predicate query){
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
        Relation projRel = tempRel.project(variables);

        //Do the rename
        Relation renameRel = projRel.rename(order);

        varIndex.clear();
        variables.clear();
        order.clear();
        return renameRel;

    }

    void evalRule(Rule rule){
        std::cout << rule.toString() << std::endl;
        //Evaluates the right side of the rule
        Relation head = Relation(rule.getHeadPred().getName(), Scheme(rule.getHeadPred().getParameter()));
        // std::cout << "Head Predicate name: " << head.getName() << std::endl;
        Relation datRel = datBase.getRelation(head.getName());
        // std::cout << "Relation from database name: " << datRel.getName() << std::endl;

        // unsigned int starting = datBase.totalTuples();
        // unsigned int ending;
        std::vector<unsigned int> projIndex;
        std::vector<Relation> ruleRel;
        std::vector<Predicate> bodyPred = rule.getBodyPred();
        for(unsigned int i = 0; i < bodyPred.size(); i++){
            ruleRel.push_back(evalPred(bodyPred.at(i)));
        }
        // std::cout << "body predicate size = " << ruleRel.size() << std::endl;
        Relation intermediate;
        if(ruleRel.size() == 1){
            intermediate = ruleRel.at(0).join(ruleRel.at(0));
        }
        else if(ruleRel.size() == 2){
            intermediate = ruleRel.at(0).join(ruleRel.at(1));
        }
        else if(ruleRel.size() > 2){
            intermediate = ruleRel.at(0).join(ruleRel.at(1));
            for(unsigned int i = 2; i < ruleRel.size(); i++){
                intermediate = intermediate.join(ruleRel.at(i));
            }
        }
        // std::cout << "Intermediate name before rename: " << intermediate.getName() << std::endl;
        
        for(auto& headScheme : head.getScheme()){
            unsigned int index = 0;
            for(auto& bodyScheme : intermediate.getScheme()){
                if(headScheme == bodyScheme){
                    projIndex.push_back(index);
                }
                index++;
            }
        }
        intermediate = intermediate.project(projIndex);
        /*Somehow get the schemes from head and intermediate and then find the the index of the
         matching values and then pass in the indexes into the project function*/
        
        //I'm passing in a query as a parameter but I might need a vector of strings instead. If something goes wrong it might be here
        std::vector<std::string> tempScheme;
        for(auto& temp : datRel.getScheme()){
            tempScheme.push_back(temp);
            // std::cout << "Head scheme: " << temp << std::endl;
        }
        intermediate = intermediate.rename(tempScheme);
        // std::cout << "Name of intermediate relation after rename: " << intermediate.getName() << std::endl;
        datRel.weThePeople(intermediate);

        // ending = datBase.totalTuples();
        // if(starting != ending){
        //     evalAgain = true;
        // }
        // else{
        //     evalAgain = false;
        // }
        
        datBase.data.at(head.getName()) = datRel;

    }
    void allRules(){
        std::cout << "Rule Evaluation" << std::endl;
        passes = 0;
        if(datProg.rules.size() == 0){
            evalAgain = false;
            passes = 1;
        }
        while(evalAgain == true){
            unsigned int starting = datBase.totalTuples();
            for(unsigned int i = 0; i < datProg.rules.size(); i++){
                evalRule(datProg.rules.at(i));
            }
            passes++;
            unsigned int ending = datBase.totalTuples();
            if(starting != ending){
                evalAgain = true;
            }
            else{
                evalAgain = false;
            }
        }
        std::cout << std::endl << "Schemes populated after " << passes << " passes through the Rules." << std::endl;
    }

    static Graph makeGraph(const std::vector<Rule>& rules){
        Graph graph(rules.size());
        for (unsigned fromID = 0; fromID < rules.size(); fromID++) {
            Rule fromRule = rules.at(fromID);
            for (unsigned pred = 0; pred < fromRule.size(); pred++) {
                Predicate bodyPred = fromRule.getBodyPredicate(pred);
                // std::cout << "from body predicate: " << bodyPred.toString() << std::endl;
                for (unsigned toID = 0; toID < rules.size(); toID++) {
                    Rule toRule = rules.at(toID);
                    // std::cout << "to rule R" << toID << ": " << toRule.toString() << std::endl;
                    if(bodyPred.getName() == toRule.getHeadPredicate().getName()){
                        graph.addEdge(fromID, toID);
                        // std::cout << "dependency found: (R" << fromID << ",R" << toID << ")" << std::endl;
                    }

                }
            }
        }

        return graph;
    }
    



    //Make a function that evalutates all queries. Probably using the evalQuery function 


};
