#include<iostream>
#include <fstream>
#include <vector>
#include <stack>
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
    Interpreter i = Interpreter(p.getDatalog());
    i.makeDatabase();
    Graph graph = i.makeGraph(i.getRules());
    std::cout << "Dependency Graph" << std::endl;
    std::cout << graph.toString() << std::endl;
    Graph reverse = graph.reverseGraph(graph);
    std::stack<unsigned int> test = reverse.dfsForest();
    // std::cout << "Stack size: " << test.size() << std::endl;
    std::vector<std::set<unsigned int>> allSCC = graph.PostOrderForest(test);
    // std::cout << "SCC Vector size: " << allSCC.size() << std::endl;
    std::cout << "Rule Evaluation" << std::endl;
    for(unsigned int j = 0; j < allSCC.size(); j++) {
      // std::cout << "SCC size: " << allSCC.at(j).size() << std::endl;
      bool dependant = true;
      
      if(allSCC.at(j).size() == 1){
        for(auto& check : allSCC.at(j)){
          dependant = graph.selfDep(check);
        }
        // dependant = graph.selfDep(allSCC.at(j).at(0));
        
      }
      if(dependant == false){
        i.depRules(allSCC.at(j));
      }
      else{

        i.allSCCRules(allSCC.at(j));
      }

      
      // for(unsigned int k = 0; k < allSCC.at(j).size(); j++){
      //   std::cout << "Contents of vector " << k << " " << allSCC.at(j).at(k) << std::endl;;
      // }
      // i.allSCCRules(allSCC.at(j));
    }
    // if(allSCC.size() > 0){
 
    // }
    // else{
    //   i.allRules();
    // }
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

// int main() {

//   // predicate names for fake rules
//   // first is name for head predicate
//   // second is names for body predicates
//   std::pair<std::string,std::vector<std::string>> ruleNames[] = {
//     { "A", { "B", "C" } },
//     { "B", { "A", "D" } },
//     { "B", { "B" } },
//     { "E", { "F", "G" } },
//     { "E", { "E", "F" } },
//   };

//   std::vector<Rule> rules;

//   for (auto& rulePair : ruleNames) {
//     std::string headName = rulePair.first;
//     Rule rule = Rule(Predicate(headName));
//     std::vector<std::string> bodyNames = rulePair.second;
//     for (auto& bodyName : bodyNames)
//       rule.addBodyPredicate(Predicate(bodyName));
//     rules.push_back(rule);
//   }

//   Graph graph = Interpreter::makeGraph(rules);
//   Graph reverse = graph.reverseGraph(graph);
//   std::stack<unsigned int> test = reverse.dfsForest();
//    std::vector<std::vector<unsigned int>> allSCC = graph.PostOrderForest(test);
  //  for(unsigned int i = 0; i < allSCC.size(); i++){
  //    Interpreter::allRules(allSCC.at(i));
  //  }
  // std::cout << graph.toString();

// }




// int main(int argc, const char *argv[]) {
//   std::vector<Token> tokens;
//   std::string inputString;
//   std::string inputFile;
//   //std::string fileName;
//   if(argc < 2){
//     std::cout << "Not enough parameters" << std::endl;
//   }
//   else{
//     //fileName = argv[1];
//     std::ifstream file(argv[1]);
//     if(file.is_open()){
//       while(std::getline(file, inputFile)){
      
//         inputString += inputFile;
//         inputString += '\n';
      
//       }
//     file.close();
//     } 
//     else {
//       std::cerr << "Error opening file " << std::endl;
//     }
//   }

//   try{
//     Scanner s = Scanner(inputString); 
//     tokens = s.scanToken();
//     Parser p = Parser(tokens);
//     //p.scheme();
//     p.parse();
//     // DatalogProgram test = p.getDatalog();
//     // test.toString();
//     // std::cout << "Success!" << std::endl;
//     // p.print();
//     Interpreter i = Interpreter(p.getDatalog());
//     // std::cout << "Calling makedDatabase" << std::endl;
//     i.makeDatabase();
//     i.allRules();
//     i.allQueries();
    



//     /*Before saying that it is a success I'll need to check
//     the vecotr to make sure that it's just the EOF left in
//     the vector */
    
//   }
//   catch(Token t){
//     std::cout << "Failure!" << std::endl;
//     std::cout << "  " << t.toString() << std::endl;
//   }
//   return 0; 
// }





























// int main() {



//   Relation studentRelation("students", Scheme( {"ID", "Name", "Major"} ));

//   std::vector<std::string> studentValues[] = {
//     {"'42'", "'Ann'", "'CS'"},
//     {"'64'", "'Ned'", "'EE'"},
//   };

//   for (auto& value : studentValues)
//     studentRelation.addTuple(Tuple(value));

//   //studentRelation.join(studentRelation);

//   Relation courseRelation("courses", Scheme( {"ID", "Course" , "Major"} ));

//   std::vector<std::string> courseValues[] = {
//     {"'42'", "'CS 100'", "'CS'"},
//     {"'64'", "'CS 232'", "'EE'"},
//     {"'64'", "'CS 100'", "'CS'"},
//     {"'42'", "'CS 232'", "'EE'"},
//   };

//   for (auto& value : courseValues)
//     courseRelation.addTuple(Tuple(value));

//   studentRelation.join(courseRelation);

//   Relation randomRelation("random", Scheme( {"number", "letter", "other"} ));

//   std::vector<std::string> randomValues[] = {
//     {"'1'", "'A'", "'!'"},
//     {"'2'", "'B'", "'@'"},
//   };

//   for (auto& value : randomValues)
//     randomRelation.addTuple(Tuple(value));

//   randomRelation.join(studentRelation);

  // Scheme scheme1( { "A", "B" } );
  // Scheme scheme2( { "B", "C" } );

  // Tuple tuple1( {"'1'", "'2'"} );
  // Tuple tuple2( {"'3'", "'4'"} );

  // Scheme scheme3( { "X", "Y" } );
  // Scheme scheme4( { "X", "Y", "Z" } );

  // Tuple tuple3( {"'1'", "'4'"} );
  // Tuple tuple4( {"'1'", "'2'", "'4'"} );

  // std::cout << Relation::joinable(scheme1, scheme2, tuple1, tuple2) << std::endl;
  // std::cout << Relation::joinable(scheme2, scheme3, tuple1, tuple2) << std::endl;
  // std::cout << Relation::joinable(scheme3, scheme4, tuple1, tuple4) << std::endl;
  // std::cout << Relation::joinable(scheme3, scheme4, tuple3, tuple4) << std::endl;

  // Relation::joinable(scheme1, scheme2, tuple1, tuple2);

// }










//   std::vector<Token> tokens;
//   std::string inputString;
//   std::string inputFile;
//   //std::string fileName;
//   if(argc < 2){
//     std::cout << "Not enough parameters" << std::endl;
//   }
//   else{
//     //fileName = argv[1];
//     std::ifstream file(argv[1]);
//     if(file.is_open()){
//       while(std::getline(file, inputFile)){
      
//         inputString += inputFile;
//         inputString += '\n';
      
//       }
//     file.close();
//     } 
//     else {
//       std::cerr << "Error opening file " << std::endl;
//     }
//   }

//   try{
//     Scanner s = Scanner(inputString); 
//     tokens = s.scanToken();
//     Parser p = Parser(tokens);
//     //p.scheme();
//     p.parse();
//     // DatalogProgram test = p.getDatalog();
//     // test.toString();
//     // std::cout << "Success!" << std::endl;
//     // p.print();
//     Interpreter i = Interpreter(p.getDatalog());
//     // std::cout << "Calling makedDatabase" << std::endl;
//     i.makeDatabase();
//     i.allQueries();
    



//     /*Before saying that it is a success I'll need to check
//     the vecotr to make sure that it's just the EOF left in
//     the vector */
    
//   }
//   catch(Token t){
//     std::cout << "Failure!" << std::endl;
//     std::cout << "  " << t.toString() << std::endl;
//   }
//   return 0; 
// }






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