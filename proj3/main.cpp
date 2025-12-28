#include<iostream>
#include <fstream>
#include <vector>
#include "Token.h"
#include "Scanner.h"
#include "Parser.h"
#include "Interpreter.h"


int main(int argc, const char *argv[]) {
  std::vector<Token> tokens;
  std::string inputString;
  std::string inputFile;
  //std::string fileName;
  if(argc < 2){
    std::cout << "Not enough parameters" << std::endl;
  }
  else{
    //fileName = argv[1];
    std::ifstream file(argv[1]);
    if(file.is_open()){
      while(std::getline(file, inputFile)){
      
        inputString += inputFile;
        inputString += '\n';
      
      }
    file.close();
    } 
    else {
      std::cerr << "Error opening file " << std::endl;
    }
  }

  try{
    Scanner s = Scanner(inputString); 
    tokens = s.scanToken();
    Parser p = Parser(tokens);
    //p.scheme();
    p.parse();
    // DatalogProgram test = p.getDatalog();
    // test.toString();
    // std::cout << "Success!" << std::endl;
    // p.print();
    Interpreter i = Interpreter(p.getDatalog());
    // std::cout << "Calling makedDatabase" << std::endl;
    i.makeDatabase();
    i.allQueries();
    



    /*Before saying that it is a success I'll need to check
    the vecotr to make sure that it's just the EOF left in
    the vector */
    
  }
  catch(Token t){
    std::cout << "Failure!" << std::endl;
    std::cout << "  " << t.toString() << std::endl;
  }
  return 0; 
}






  //Testing select 1
  // std::vector<std::string> names = { "ID", "Name", "Major" };

  // Scheme scheme(names);

  // Relation relation("student", scheme);

  // std::vector<std::string> values[] = {
  //   {"'42'", "'Ann'", "'CS'"},
  //   {"'32'", "'Bob'", "'CS'"},
  //   {"'64'", "'Ned'", "'EE'"},
  //   {"'16'", "'Jim'", "'EE'"},
  // };

  // for (auto& value : values) {
  //   Tuple tuple(value);
  //   std::cout << tuple.toString(scheme) << std::endl;
  //   relation.addTuple(tuple);
  // }

  // std::cout << "relation:" << std::endl;
  // std::cout << relation.toString();

  // Relation result = relation.select1(2, "'CS'");

  // std::cout << "select Major='CS' result:" << std::endl;
  // std::cout << result.toString();

  // std::vector<std::string> moreNames = { "S", "N", "A", "P" };

  // Scheme scheme2(moreNames);

  // Relation relation2("SNAP", scheme2);

  // std::vector<std::string> values2[] = {
  //   {"'42'", "'Ann'", "'CS'"},
  //   {"'32'", "'Bob'", "'CS'"},
  //   {"'64'", "'Ned'", "'EE'"},
  //   {"'16'", "'Jim'", "'EE'"},
  // };

  // for (auto& value : values2) {
  //   Tuple tuple2(value);
  //   std::cout << tuple2.toString(scheme) << std::endl;
  //   relation.addTuple(tuple2);
  // }

  // std::cout << "relation:" << std::endl;
  // std::cout << relation2.toString();

  // Relation result = relation.select1(2, "'CS'");

  // std::cout << "select Major='CS' result:" << std::endl;
  // std::cout << result.toString();