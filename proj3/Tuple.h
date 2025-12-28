#pragma once
#include<vector>
#include<iostream>
#include<sstream>
#include"Scheme.h"

class Tuple : public std::vector<std::string> {

 public:

  Tuple(std::vector<std::string> values) : std::vector<std::string>(values) { }

  std::string toString(const Scheme& scheme) const {
    const Tuple& tuple = *this;
    std::stringstream out;
    // fix the code to print "name=value" pairs
    for(unsigned int j = 0; j < scheme.size(); j++){

      // std::cout << scheme.at(j) << std::endl;
      // std::cout << tuple.at(j) << std::endl;
    }
    for(unsigned int i = 0; i < scheme.size(); i++){
      if(i < scheme.size() - 1){
        out << scheme.at(i);
        out << "=";
        out << tuple.at(i);
        out << ",";
      }
      else{
        out << scheme.at(i);
        out << "=";
        out << tuple.at(i);
      }
    }
    out << std::endl;
    
    return out.str();
  }

};