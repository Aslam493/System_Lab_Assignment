#include "assembler.hpp"
#include "../vm/instruction.hpp"
#include <fstream>
#include <sstream>
#include <stdexcept>
#include <cctype>
#include <algorithm>

using namespace std;

namespace VM {

Assembler::Assembler() {}

// TRIM(space remove krre h)
string Assembler::trim(const string& str) {
    size_t start = 0;
    size_t end = str.length();
    
    while (start < end && isspace(str[start])) start++;
    while (end > start && isspace(str[end-1])) end--;
    
    return str.substr(start, end - start);
}

vector<string> Assembler::tokenize(const string& line) {
    vector<string> tokens;
    istringstream iss(line);
    string token;
    
    while (iss >> token) {
        tokens.push_back(token);
    }
    
    return tokens;
}

// Checks if string represents a number (decimal or hex)
bool Assembler::is_number(const string& str) {
    if (str.empty()) return false;
    
    size_t start = 0;
    if (str[0] == '-' || str[0] == '+') start = 1;
    
    // Hex number
    if (str.length() > start + 2 && str[start] == '0' && 
        (str[start+1] == 'x' || str[start+1] == 'X')) {
        for (size_t i = start + 2; i < str.length(); i++) {
            if (!isxdigit(str[i])) return false;
        }
        return true;
    }
    
    // Decimal number
    for (size_t i = start; i < str.length(); i++) {
        if (!isdigit(str[i])) return false;
    }
    return str.length() > start;
}

// String to integer convert krre h
int32_t Assembler::parse_number(const string& str) {
    return static_cast<int32_t>(stoi(str, nullptr, 0));
}

// Writes a single byte to bytecode output
void Assembler::emit_byte(uint8_t byte) {
    bytecode.push_back(byte);
}

// Writes a 4-byte integer in little-endian format
void Assembler::emit_uint32(uint32_t value) {
    bytecode.push_back(value & 0xFF);
    bytecode.push_back((value >> 8) & 0xFF);
    bytecode.push_back((value >> 16) & 0xFF);
    bytecode.push_back((value >> 24) & 0xFF);
}

// FIRST PASS (Labels idetify krne ke liye)
void Assembler::first_pass(const vector<string>& lines) {
    uint32_t address = 0;
    
    for (const string& line : lines) {
        string trimmed = trim(line);
        
        if (trimmed.empty() || trimmed[0] == ';') continue;
        
        // Comments hatane ke liye
        size_t comment_pos = trimmed.find(';');
        if (comment_pos != string::npos) {
            trimmed = trim(trimmed.substr(0, comment_pos));
        }
        
        if (trimmed.empty()) continue;
        
        // Check for label (ends with ':')
        if (trimmed.back() == ':') {
            string label = trimmed.substr(0, trimmed.length() - 1);
            labels[label] = address;
            continue;
        }
        
        // Parse instruction to calculate size
        vector<string> tokens = tokenize(trimmed);
        if (tokens.empty()) continue;
        
        string mnemonic = tokens[0];
        
        // Convert to uppercase for comparison
        transform(mnemonic.begin(), mnemonic.end(), 
                      mnemonic.begin(), ::toupper);
        
        address += 1;
        
        // Instructions with operands add 4 bytes
        if (mnemonic == "PUSH" || mnemonic == "JMP" || 
            mnemonic == "JZ" || mnemonic == "JNZ" ||
            mnemonic == "STORE" || mnemonic == "LOAD" ||
            mnemonic == "CALL") {
            address += 4;
        }
    }
}

// SECOND PASS(Isme bytecode me convert ho rha h)
void Assembler::second_pass(const vector<string>& lines) {
    for (const string& line : lines) {
        string trimmed = trim(line);
        
        // Skip empty lines, comments, and labels
        if (trimmed.empty() || trimmed[0] == ';' || trimmed.back() == ':') {
            continue;
        }
        
        // Remove comments
        size_t comment_pos = trimmed.find(';');
        if (comment_pos != string::npos) {
            trimmed = trim(trimmed.substr(0, comment_pos));
        }
        
        if (trimmed.empty()) continue;
        
        vector<string> tokens = tokenize(trimmed);
        if (tokens.empty()) continue;
        
        string mnemonic = tokens[0];
        transform(mnemonic.begin(), mnemonic.end(), 
                      mnemonic.begin(), ::toupper);
        
        // Emit opcode and operands
        if (mnemonic == "PUSH") {
            if (tokens.size() < 2) {
                throw runtime_error("PUSH requires operand");
            }
            emit_byte(OP_PUSH);
            
            if (is_number(tokens[1])) {
                int32_t value = parse_number(tokens[1]);
                emit_uint32(static_cast<uint32_t>(value));
            } else {
                throw runtime_error("PUSH operand must be a number");
            }
        }
        else if (mnemonic == "POP") {
            emit_byte(OP_POP);
        }
        else if (mnemonic == "DUP") {
            emit_byte(OP_DUP);
        }
        else if (mnemonic == "ADD") {
            emit_byte(OP_ADD);
        }
        else if (mnemonic == "SUB") {
            emit_byte(OP_SUB);
        }
        else if (mnemonic == "MUL") {
            emit_byte(OP_MUL);
        }
        else if (mnemonic == "DIV") {
            emit_byte(OP_DIV);
        }
        else if (mnemonic == "CMP") {
            emit_byte(OP_CMP);
        }
        else if (mnemonic == "JMP" || mnemonic == "JZ" || mnemonic == "JNZ") {
            if (tokens.size() < 2) {
                throw runtime_error(mnemonic + " requires operand");
            }
            
            uint8_t opcode = (mnemonic == "JMP") ? OP_JMP :
                           (mnemonic == "JZ") ? OP_JZ : OP_JNZ;
            emit_byte(opcode);
            
            // Operand can be label or address
            if (is_number(tokens[1])) {
                uint32_t addr = static_cast<uint32_t>(parse_number(tokens[1]));
                emit_uint32(addr);
            } else if (labels.find(tokens[1]) != labels.end()) {
                emit_uint32(labels[tokens[1]]);
            } else {
                throw runtime_error("Undefined label: " + tokens[1]);
            }
        }
        else if (mnemonic == "STORE" || mnemonic == "LOAD") {
            if (tokens.size() < 2) {
                throw runtime_error(mnemonic + " requires operand");
            }
            
            uint8_t opcode = (mnemonic == "STORE") ? OP_STORE : OP_LOAD;
            emit_byte(opcode);
            
            if (is_number(tokens[1])) {
                uint32_t idx = static_cast<uint32_t>(parse_number(tokens[1]));
                emit_uint32(idx);
            } else {
                throw runtime_error(mnemonic + " operand must be a number");
            }
        }
        else if (mnemonic == "CALL") {
            if (tokens.size() < 2) {
                throw runtime_error("CALL requires operand");
            }
            
            emit_byte(OP_CALL);
            
            if (is_number(tokens[1])) {
                uint32_t addr = static_cast<uint32_t>(parse_number(tokens[1]));
                emit_uint32(addr);
            } else if (labels.find(tokens[1]) != labels.end()) {
                emit_uint32(labels[tokens[1]]);
            } else {
                throw runtime_error("Undefined label: " + tokens[1]);
            }
        }
        else if (mnemonic == "RET") {
            emit_byte(OP_RET);
        }
        else if (mnemonic == "NEW_PAIR") {
            emit_byte(OP_NEW_PAIR);
        }
        else if (mnemonic == "NEW_FUNCTION") {
            emit_byte(OP_NEW_FUNCTION);
        }
        else if (mnemonic == "NEW_CLOSURE") {
            emit_byte(OP_NEW_CLOSURE);
        }
        else if (mnemonic == "GC") {
            emit_byte(OP_GC);
        }

        else if (mnemonic == "HALT") {
            emit_byte(OP_HALT);
        }
        else {
            throw runtime_error("Unknown instruction: " + mnemonic);
        }
    }
}
// Main assembly function: Source text ko bytecode convert krre h
vector<uint8_t> Assembler::assemble(const string& source) {
    labels.clear();
    bytecode.clear();
    
    // Split source into lines
    vector<string> lines;
    istringstream stream(source);
    string line;
    
    while (getline(stream, line)) {
        lines.push_back(line);
    }
    
    // Two-pass assembly
    first_pass(lines);   // Find labels
    second_pass(lines);  // Generate bytecode
    
    return bytecode;
}

// Reads assembly source from file and assembles it
vector<uint8_t> Assembler::assemble_file(const string& filename) {
    ifstream file(filename);
    if (!file) {
        throw runtime_error("Cannot open file: " + filename);
    }
    
    stringstream buffer;
    buffer << file.rdbuf();
    
    return assemble(buffer.str());
}

// .bc file making
void Assembler::save_bytecode(const string& filename, 
                               const vector<uint8_t>& code) {
    ofstream file(filename, ios::binary);
    if (!file) {
        throw runtime_error("Cannot create file: " + filename);
    }
    
    file.write(reinterpret_cast<const char*>(code.data()), code.size());
}

}