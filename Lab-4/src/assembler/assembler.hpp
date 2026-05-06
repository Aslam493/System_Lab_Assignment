#ifndef ASSEMBLER_HPP
#define ASSEMBLER_HPP

#include <string>
#include <vector>
#include <map>
#include <cstdint>

using namespace std;

namespace VM {

class Assembler {
private:
    map<string, uint32_t> labels;  // Label ko map krdiya to bytecode address
    vector<uint8_t> bytecode;           // Output bytecode
    
    // Helper functions 
    void emit_byte(uint8_t byte);
    void emit_uint32(uint32_t value);
    string trim(const string& str);
    vector<string> tokenize(const string& line);
    bool is_number(const string& str);
    int32_t parse_number(const string& str);
    
    // Two-pass assembly
    void first_pass(const vector<string>& lines);
    void second_pass(const vector<string>& lines);
    
public:
    Assembler();
    
    // Assemble source code into bytecode
    vector<uint8_t> assemble(const string& source);
    
    // Assemble from file
    vector<uint8_t> assemble_file(const string& filename);
    
    // Save bytecode to file
    void save_bytecode(const string& filename, 
                       const vector<uint8_t>& code);
};

} 

#endif 