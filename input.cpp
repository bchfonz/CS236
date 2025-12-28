#include <string>
#include <sstream>

using namespace std;

int main (int argc, char* argv[]){

    //read entire file into string
    string filename = argv[1];
    ifstream in;
    in.open(filename);
    stringstream ss;
    ss << in.rdbuf;
    string input = ss.str();
    in.close();

    //Scanner scanner(input);
    //scanner.input();
}