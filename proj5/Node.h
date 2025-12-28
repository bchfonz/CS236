#pragma once
#include<set>
#include<iostream>
#include<sstream>



class Node{
    private:
    bool visited;
    std::set<unsigned int> adjacentNodeIDs;
    public:
    Node(){}
    Node(std::set<unsigned int> adjacentNodeIDs){
        this->adjacentNodeIDs = adjacentNodeIDs;
    }

    void addEdge(unsigned int adjacentNodeID){
        adjacentNodeIDs.insert(adjacentNodeID);
    }

    void markVisited(){
        visited = true;
    }
    void clear(){
        visited = false;
    }

    bool check(){
        return visited;
    }

    std::set<unsigned int> getAdjacencies(){
        return adjacentNodeIDs;
    }
    unsigned int getSetSize(){
        return adjacentNodeIDs.size();
    }

    std::string toString(){
        std::stringstream out;
        unsigned int index = 0; 
        for(auto& nodeID : adjacentNodeIDs){
            out << "R" ;
            out << nodeID;
            
            if(index < adjacentNodeIDs.size() -1){
                out << ",";
            }
            index++;
        }
        return out.str();
    }
};