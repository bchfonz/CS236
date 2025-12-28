#include <vector>
#include <iostream>
#include <fstream>
#include "Token.h"
#include "Parser.h"
#include "Scanner.h"


int main(int argc, const char *argv[]) {
  std::vector<Token> tokens;
  std::string inputString;
  std::string inputFile;
  std::string fileName;
  if(argc < 2){
    std::cout << "Not enough parameters" << std::endl;
  }
  else{
    fileName = argv[1];
    std::ifstream file(fileName);
    if(file.is_open()){
      while(getline(file, inputFile)){
      
        inputString += inputFile;
        inputString += '\n';
      
      }
    file.close();
    } 
    else {
      std::cerr << "Error opening file " << std::endl;
    }
  }

  // std::vector<Token> tokens = {
  //   Token(ID,"Ned",2),
  //   Token(LEFT_PAREN,"(",2),
  //   Token(ID,"Ted",2),
  //   Token(COMMA,",",2),
  //   Token(ID,"Zed",2),
  //   Token(RIGHT_PAREN,")",2),
  // };

  try{
    Scanner s = Scanner(inputString); 
    tokens = s.scanToken();
    Parser p = Parser(tokens);
    //p.scheme();
    p.parse();
    std::cout << "Success!" << std::endl;
    p.print();

    // Parser p = Parser(tokens);
    // p.match(ID);
    // p.match(LEFT_PAREN);
    // p.match(ID);         // intentional error
    // p.match(RIGHT_PAREN);

    // Parser p = Parser(tokens);
    // std::cout << p.tokenType() << std::endl;
    // p.advanceToken();
    // std::cout << p.tokenType() << std::endl;
    // p.advanceToken();
    // std::cout << p.tokenType() << std::endl;
    // p.throwError();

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