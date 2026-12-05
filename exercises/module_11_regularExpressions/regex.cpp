#include <iostream>
#include <regex>
#include <fstream>
// #include <ifstream>

using namespace std;

int main(){


    std::regex pattern(R"((\d+)(\s*)([-+*/])(\s*)(\d+)(\s*))");

    std::smatch match;


    fstream file ("textFile.txt");
    // file = new file ("textFile.txt");

    if(file.is_open()){
        std::cout<<"the file was open"<<endl;
    }else{
        std::cout<<"file could not be opened";
    }


    std::string line;

    int c =0;
    while(c !=11 ){

        getline(file,line);

        cout<<line;

        if(std::regex_search(line, match, pattern)){

            cout<<".    this is a match"<<endl;

            cout<<"match array 1 "<< match[0]<<endl;
            cout<<"match array 2 "<< match[1]<<endl;
            cout<<"match array 3: "<< match[2]<<endl;

        }else{
            cout<<"not a match"<<endl;
        }

        c++;
    }

}

// int main() {
//     std::regex pattern("\\d+");
//     std::string text = "12345";

//     if (std::regex_match(text, pattern)) {
//         std::cout << "Valid number";
//     }
// }


// #include <iostream>
// #include <regex>

// int main() {
//     std::regex pattern("\\d+");
//     std::smatch match;

//     std::string text = "Age: 25";

//     if (std::regex_search(text, match, pattern)) {
//         std::cout << match.str();
//     }
// }
