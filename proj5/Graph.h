#pragma once
#include<map>
#include <stack>
#include"Node.h"

class Graph {

    private:
    std::map<unsigned int, Node> nodes;
    std::stack<unsigned int> postOrder;
    std::set<unsigned int> SCC;
    std::vector<std::set<unsigned int>> allSCC;
    public:
    Graph(std::map<unsigned int, Node> nodes){
        this->nodes = nodes;
    }
    Graph(unsigned int size) {
        for (unsigned int nodeID = 0; nodeID < size; nodeID++)
            nodes[nodeID] = Node();
    }

    void addEdge(unsigned int fromNodeID, unsigned int toNodeID) {
        //This addEdge function called here is for the Node class
        nodes[fromNodeID].addEdge(toNodeID);
    }

    Graph reverseGraph(Graph currentGraph){
        // std::cout << "Graph size: " << currentGraph.mapSize() << std::endl;
        std::map<unsigned int, Node> rGraph;
        // for(auto& i : graph){
        for(auto& i : nodes){
            std::set<unsigned int> adjancies = i.second.getAdjacencies();
            if(adjancies.size() == 0){
                rGraph[i.first] = Node();
            }
            for(auto& j : adjancies){
                
                if(rGraph[j].getSetSize() == 0){
                    // std::cout << "In here?" << std::endl;
                    rGraph[j] = Node();
                    rGraph[j].addEdge(i.first);
                }
                else{
                    rGraph[j].addEdge(i.first);
                }
                
            }

        }
        if(rGraph.size() == 0){
            return currentGraph;
        }
        Graph newGraph = Graph(rGraph);
        // std::cout << "New graph size: " << newGraph.mapSize() << std::endl;
        return newGraph;
    }

    void dfs(unsigned int nodeID){
        // std::cout << "In dfs" << std::endl;
        Node& tempNode =  nodes[nodeID];
        tempNode.markVisited();
        std::set<unsigned int> adjacencies = tempNode.getAdjacencies();
        // std::cout << "Adjancies size: " << adjacencies.size() << std::endl; 
        // std::cout << "Adjancy Order" << std::endl; 
        if(adjacencies.size() > 0){
            for(auto& edge : adjacencies){
                // std::cout << edge << " " << std::endl;
                if(nodes[edge].check() == false){
                    // std::cout << "Edge that is going to be pushed back: " << nodeID << std::endl;
                    dfs(edge);
                }
            
            }
        }
        
        postOrder.push(nodeID);
        SCC.insert(nodeID);
    }

    std::stack<unsigned int> dfsForest(){
        // std::cout << "In dfsForest" << std::endl;
        // std::cout << "Clearing marked nodes" << std::endl;
        for(unsigned int i = 0; i < nodes.size(); i++){
            Node tempNode = nodes[i];
            tempNode.clear();
            // std::cout << "Node at index" << i << ": " << tempNode.check() << std::endl;
        }
        while(!postOrder.empty()){
            postOrder.pop();
        }
        for(unsigned int i = 0; i < nodes.size(); i++){
            // std::cout << "In loop that calls dfs" << std::endl;
            Node tempNode = nodes[i];
            if(tempNode.check() == false){
                dfs(i);
            }
        }
        return postOrder;
    }

     std::vector<std::set<unsigned int>> PostOrderForest(std::stack<unsigned int> newOrder){
        for(unsigned int i = 0; i < nodes.size(); i++){
            Node tempNode = nodes[i];
            tempNode.clear();
        }
        // std::cout << "Nodes size: " << nodes.size() << std::endl;
        for(unsigned int i = 0; i < nodes.size(); i++){
            // std::cout << "Looping in dfs in newOrder" << std::endl;
            SCC.clear();
            // std::cout << "newOrder size: " << newOrder.size() << std::endl;
            // std::cout << "On node " << newOrder.top() << std::endl;
            if(newOrder.size() > 0){
                Node tempNode = nodes[newOrder.top()];
                if(tempNode.check() == false){
                    dfs(newOrder.top());
                }
                // std::cout << "SCC contains: " << std::endl;
                // for(unsigned int i = 0; i < SCC.size(); i++){
                //     std::cout << SCC.at(i) << std::endl;
                // }
                
                
                newOrder.pop();
            }
            // std::cout << "SCC size: " << SCC.size() << std::endl;
            if(SCC.size() != 0){
                allSCC.push_back(SCC);
            }
            
            // if(SCC.size() > 0){
            //         allSCC.push_back(SCC);
            // }
        }
        // for(unsigned int i = 0; i < allSCC.size(); i++){
        //     std::cout << "SCC #" << i << ": " << std::endl;
        //     if(allSCC.at(i).size() > 0){
        //         for(unsigned int j = 0; j < allSCC.at(i).size(); j++){
        //             std::cout << allSCC.at(i).at(j) << std::endl;
        //         }
        //     }
        // }
        return allSCC;
    }

    bool selfDep(unsigned int nodeID){
        bool dependant = false;
        std::set<unsigned int> tempSet = nodes[nodeID].getAdjacencies();
        //if(tempSet.size() == 1){
            //std::cout << "--------" << std::endl;
            for(auto& check : tempSet){

                // std::cout << nodeID << " ===== " << check << std::endl;
                if(nodeID == check){
                    dependant = true;
                    // std::cout << "DEPENDANT IS TRUE!!!" << std::endl;
                }
            }
        //}
        return dependant;
        
    }
    
    // std::map<unsigned int, Node> reverseGraph(std::map<unsigned int, Node> graph){
    

    std::string toString(){
        std::stringstream out;
        for(auto& pair : nodes){
            unsigned int nodeID = pair.first;
            Node node = pair.second;
            out << "R";
            out << nodeID;
            out << ":";
            out << node.toString();
            out << std::endl;
        }

        return out.str();
    }

    unsigned int mapSize(){
        return nodes.size();
    }

};