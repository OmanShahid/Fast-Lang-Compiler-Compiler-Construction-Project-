#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include "fast_lang.tab.h"
#include "ast.h"

using namespace std;

// External declarations
extern FILE* yyin;
extern int yyparse();
extern std::vector<std::string> threeAddressCode;

// Function to write three-address code to output file
void writeThreeAddressCodeToFile(const string& filename) {
    ofstream outFile(filename);
    if (!outFile) {
        cerr << "Error: Could not open output file " << filename << endl;
        return;
    }
    
    for (const auto& line : threeAddressCode) {
        outFile << line << endl;
    }
    
    outFile.close();
    cout << "Three-address code has been written to " << filename << endl;
}

int main() {
    string inputFilename;
    cout << "Enter the name of the input file: ";
    cin >> inputFilename;
    
    FILE* inputFile = nullptr;
    errno_t err = fopen_s(&inputFile, inputFilename.c_str(), "r");
    if (err != 0 || !inputFile) {
        cerr << "Error: Could not open input file " << inputFilename << endl;
        return 1;
    }

    // Set the input file for Flex
    yyin = inputFile;
    
    // Parse the input
    int parseResult = yyparse();
  
    
    // Close the input file
    fclose(inputFile);
    
    if (parseResult == 0) {
        cout << "Parsing completed successfully." << endl;

        // Output filename is always "output.tac"
        string outputFilename = "output.tac";
        
        // Write the three-address code to the output file
        writeThreeAddressCodeToFile(outputFilename);
        return 0;
    } else {
        cerr << "Parsing failed." << endl;
        return 1;
    }
}
