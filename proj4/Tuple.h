#pragma once
#include<vector>
#include<iostream>
#include<sstream>
#include"Scheme.h"

class Tuple : public std::vector<std::string> {

 public:
  // std::vector<std::string> values;
  Tuple();
  Tuple(std::vector<std::string> values) : std::vector<std::string>(values) { }
  // Tuple(std::vector<std::string> values) {
  //   this->values = values;
  // }
  

  std::string toString(const Scheme& scheme) const {
    const Tuple& tuple = *this;
    std::stringstream out;
    for(unsigned int i = 0; i < scheme.size(); i++){
      if(i < scheme.size() - 1){
        out << scheme.at(i);
        out << "=";
        out << tuple.at(i);
        out << ", ";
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
  // std::vector<std::string> getValues(){
  //   std::vector<std::string> valVec = values;
  //   return valVec;
  // }

};