#include <vector>
#include "Predicate.h"


class Rule{
    private:
    Predicate headPred;
    std::vector<Predicate> bodyPred;
    public:
    Rule(){};
    Rule(Predicate headPred){
        this->headPred = headPred;
    }
    Rule(Predicate headPred, std::vector<Predicate> bodyPred){
        this->headPred = headPred;
        this->bodyPred = bodyPred;
    }
    //implement Rule class to store a head predicate and a list of body predicates

    unsigned int size(){
        return bodyPred.size();
    }

    Predicate getBodyPredicate(unsigned int index){
        return bodyPred.at(index);
    }
    Predicate getHeadPredicate(){
        return headPred;
    }
    void addBodyPredicate(Predicate newPred){
        bodyPred.push_back(newPred);
    }

    std::string toString(){
        std::string rls = headPred.toString();
        rls += " :- ";
        for(unsigned int i = 0; i < bodyPred.size() - 1; i++){
            rls += bodyPred[i].toString();
            rls += ",";
        }
        rls += bodyPred.back().toString();
        rls += ".";
        return rls;
    }
    Predicate getHeadPred(){
        return headPred;
    }
    std::vector<Predicate> getBodyPred(){
        return bodyPred;
    }
};