#ifndef LOWER_HPP
#define LOWER_HPP

#include <vector>
#include <unordered_map>
#include <string>
#include <cstdint>
#include "ast/ast.hpp"

using namespace std;

struct LoweringContext {
    vector<uint8_t> bytecode;
    unordered_map<string, uint32_t> symbol_table;
    unordered_map<uint32_t, uint32_t> line_map;  // pc -> source_line
    uint32_t next_slot;
    uint32_t current_line;
    
    LoweringContext() : next_slot(0), current_line(0) {}
    
    void emit_byte(uint8_t b);
    void emit_uint32(uint32_t val);
    void emit_opcode(uint8_t opcode);
    void emit_opcode_with_operand(uint8_t opcode, uint32_t operand);
    
    uint32_t current_position() const;
    void patch_uint32(uint32_t pos, uint32_t val);
    
    uint32_t allocate_slot(const string& name);
    uint32_t get_slot(const string& name);
    bool has_symbol(const string& name);
      const vector<uint8_t>& getBytecode() const {
        return bytecode;
    }
};

void lower(Node* ast, LoweringContext& ctx);


#endif