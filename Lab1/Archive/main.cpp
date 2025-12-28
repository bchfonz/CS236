#include <iostream>
#include <fstream>
#include <string>
#include <cctype>
#include "Token.h"
#include "Scanner.h"


int main(int argc, char *argv[]){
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
    

    //std::cout << inputString << std::endl;
    Scanner s = Scanner(inputString); 
    s.scanToken();
    //std::cout << "Finished scannning" << std::endl;
    s.print();
    
    //Will add input file in place of Scanner("'") later
    //Take input string and pass it into scanToken
    return 0;
}

    //Token t = s.scanToken();

    //cout << t.toString() << endl;