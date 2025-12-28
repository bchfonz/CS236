#pragma once
#include "Database.h"
#include "DatalogProgram.h"
#include "Graph.h"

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

        //Doing all the selects
        for(unsigned int i = 0; i < queryParam.size(); i++){
            isConst = queryParam.at(i).isConstant();
            if(isConst == true){
                tempRel = tempRel.select1(i, queryParam.at(i).toString());
                allParam.push_back(queryParam.at(i).toString());
            }
            if(isConst == false){
                if(varIndex.find(queryParam.at(i).toString()) == varIndex.end()){
                    varIndex.insert({queryParam.at(i).toString(), i});
                    allParam.push_back(queryParam.at(i).toString());
                    order.push_back(queryParam.at(i).toString());
                    variables.push_back(i);
                }
                else{
                    allParam.push_back(queryParam.at(i).toString());
                    tempRel = tempRel.select2(varIndex.at(queryParam.at(i).toString()), i);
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

        //Doing all the selects
        for(unsigned int i = 0; i < queryParam.size(); i++){
            isConst = queryParam.at(i).isConstant();
            if(isConst == true){
                tempRel = tempRel.select1(i, queryParam.at(i).toString());
                allParam.push_back(queryParam.at(i).toString());
            }
            if(isConst == false){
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
        Relation datRel = datBase.getRelation(head.getName());
        std::vector<unsigned int> projIndex;
        std::vector<Relation> ruleRel;
        std::vector<Predicate> bodyPred = rule.getBodyPred();
        for(unsigned int i = 0; i < bodyPred.size(); i++){
            ruleRel.push_back(evalPred(bodyPred.at(i)));
        }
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
         mathing values and then pass in the indexes into the project function*/
        
        //I'm passing in a query as a parameter but I might need a vector of strings instead. If something goes wrong it might be here
        std::vector<std::string> tempScheme;
        for(auto& temp : datRel.getScheme()){
            tempScheme.push_back(temp);
        }
        intermediate = intermediate.rename(tempScheme);
        datRel.weThePeople(intermediate);
        datBase.data.at(head.getName()) = datRel;

    }

    void depRules(std::set<unsigned int> SCC){
        // std::cout << "Rule Evaluation" << std::endl;
        passes = 1;
        evalAgain = true;
        std::cout << "SCC: ";
        for(auto& index : SCC){
            std::cout << "R" << index << std::endl;
            evalRule(datProg.rules.at(index));
            std::cout << std::endl << passes << " passes: R" << index << std::endl;
        }
        

        // unsigned int index = datProg.rules.size() - 1;
        // for(unsigned int i = 0; i < datProg.rules.size(); i++){
        //     std::cout << "SCC: R"  << index << std::endl;
        //     evalRule(datProg.rules.at(index));
        //     std::cout << std::endl << passes << " passes: R" << index << std::endl;
        //     index--;
        // }
    }
    void allSCCRules(std::set<unsigned int> SCC){
        passes = 0;
        bool sameSCC = false;
            if(sameSCC == false){
                std::cout << "SCC: ";
                unsigned int i = 0;
                for(auto& index : SCC){
                    if(i == SCC.size() - 1){
                        std::cout << "R" << index;
                    }
                    else{
                        std::cout << "R" << index << ",";
                    }
                    i++;
                }
                sameSCC = true;
            }
            evalAgain = true;
            while(evalAgain == true){
                if(datProg.rules.size() == 0){
                    evalAgain = false;
                    passes = 1;
                }
               
                std::cout << std::endl;
                unsigned int starting = datBase.totalTuples();
                for(auto& index : SCC){
                    // std::cout << "SCC: R" << SCC.at(i) << std::endl;
                    evalRule(datProg.rules.at(index));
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
            if(passes > 0){
                std::cout << std::endl << passes << " passes: ";
                unsigned int i = 0;
                for(auto& index : SCC){
                    if(i == SCC.size() - 1){
                        std::cout << "R" << index;
                    }
                    else{
                        std::cout << "R" << index << ",";
                    }
                    i++;
                }
                std::cout << std::endl;
            }
            
        // }
    }

    // void sccRules(std::vector<std::vector<unsigned int>> allSCC){
    //     std::cout << "Rule Evaluation" << std::endl;

    // }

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

    std::vector<Rule> getRules(){
        return datProg.rules;
    }
    



    //Make a function that evalutates all queries. Probably using the evalQuery function 


};
