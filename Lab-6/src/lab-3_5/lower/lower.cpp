#include "lower.hpp"
#include "vm/instruction.hpp"
#include <stdexcept>
#include <iostream>

using namespace std;
using namespace VM;

void LoweringContext::emit_byte(uint8_t b) {
    bytecode.push_back(b);
}

void LoweringContext::emit_uint32(uint32_t val) {
    // Little-endian encoding
    bytecode.push_back(val & 0xFF);
    bytecode.push_back((val >> 8) & 0xFF);
    bytecode.push_back((val >> 16) & 0xFF);
    bytecode.push_back((val >> 24) & 0xFF);
}

void LoweringContext::emit_opcode(uint8_t opcode) {
    line_map[current_position()] = current_line;
    emit_byte(opcode);
}

void LoweringContext::emit_opcode_with_operand(uint8_t opcode, uint32_t operand) {
    line_map[current_position()] = current_line;
    emit_byte(opcode);
    emit_uint32(operand);
}

uint32_t LoweringContext::current_position() const {
    return static_cast<uint32_t>(bytecode.size());
}

void LoweringContext::patch_uint32(uint32_t pos, uint32_t val) {
     cout << "[PATCH] at " << pos << " -> " << val << endl;
    if (pos + 4 > bytecode.size()) {
        throw runtime_error("Patch position out of bounds");
    }
    bytecode[pos] = val & 0xFF;
    bytecode[pos + 1] = (val >> 8) & 0xFF;
    bytecode[pos + 2] = (val >> 16) & 0xFF;
    bytecode[pos + 3] = (val >> 24) & 0xFF;
}

uint32_t LoweringContext::allocate_slot(const string& name) {
    if (symbol_table.find(name) != symbol_table.end()) {
        return symbol_table[name];
    }
    uint32_t slot = next_slot++;
    symbol_table[name] = slot;
    return slot;
}

uint32_t LoweringContext::get_slot(const string& name) {

    // Auto-create slot if not present
    if (symbol_table.find(name) == symbol_table.end()) {
        uint32_t slot = next_slot++;
        symbol_table[name] = slot;

        cout << "[AutoDeclare] " << name
             << " -> slot " << slot << endl;
    }

    return symbol_table[name];
}


bool LoweringContext::has_symbol(const string& name) {
    return symbol_table.find(name) != symbol_table.end();
}

void lower(Node* ast, LoweringContext& ctx) {
    if (!ast) {
        return;}
        ctx.current_line = ast->Line;
        
    

    //ctx.current_line = ast->line;
    
    string type = ast->type;
    
    if (type == "INTEGER") {
        ctx.emit_opcode_with_operand(OP_PUSH, (uint32_t)ast->i_val);
        return;
    }

    else if (type == "IDENTIFIER") {
        uint32_t slot = ctx.get_slot(ast->s_val);
        ctx.emit_opcode_with_operand(OP_LOAD, slot);
        return;
    }

    /* ---------------- STATEMENT LIST ---------------- */

    else if (type == "STM_List") {
        lower(ast->left, ctx);
        lower(ast->right, ctx);
        return;
    }
    
    else if (type == "EXPR_STMT") {
        lower(ast->left, ctx);
        ctx.emit_opcode(OP_POP);
        return;
    }

    else if (type == "ASSIGN_STMT") {
        lower(ast->left, ctx);  
        //ctx.emit_opcode(OP_POP); 
        return;
    }

    /* ---------------- VARIABLE DECLARATION ---------------- */

    else if (type == "variable_declaration") {
        // left child is either IDENTIFIER or "=" node
        if (!ast->left) return;

        if (ast->left->type == "IDENTIFIER") {
            // var x;
            ctx.get_slot(ast->left->s_val);
            return;
        }

        if (ast->left->type == "=") {
            Node* id = ast->left->left;
            Node* expr = ast->left->right;

            if (!id || id->type != "IDENTIFIER") {
                throw runtime_error("Invalid variable declaration");
            }

            uint32_t slot = ctx.get_slot(id->s_val);
            cout << "STORE " << id->s_val << " -> " << slot << endl; 
            lower(expr, ctx);
            ctx.emit_opcode_with_operand(OP_STORE, slot);
            return;
        }
    }

    /* ---------------- ASSIGNMENT ---------------- */

    else if (type == "=") {
        if (!ast->left || ast->left->type != "IDENTIFIER") {
            throw runtime_error("Left side of assignment must be identifier");
        }

        lower(ast->right, ctx);
        uint32_t slot = ctx.get_slot(ast->left->s_val);

cout << "STORE" << ast->left->s_val << " -> " << slot << endl;
        ctx.emit_opcode(OP_DUP);
        ctx.emit_opcode_with_operand(OP_STORE, slot);
        return;
    }

    /* ---------------- ARITHMETIC ---------------- */

    else if (type == "PLUS") {
        lower(ast->left, ctx);
        lower(ast->right, ctx);
        ctx.emit_opcode(OP_ADD);
        return;
    }

    else if (type == "MINUS") {
        lower(ast->left, ctx);
        lower(ast->right, ctx);
        ctx.emit_opcode(OP_SUB);
        return;
    }

    else if (type == "*") {
        lower(ast->left, ctx);
        lower(ast->right, ctx);
        ctx.emit_opcode(OP_MUL);
        return;
    }

    else if (type == "/") {
        lower(ast->left, ctx);
        lower(ast->right, ctx);
        ctx.emit_opcode(OP_DIV);
        return;
    }

    /* ---------------- COMPARISON ---------------- */

    else if (type == "LT") {
        lower(ast->left, ctx);
        lower(ast->right, ctx);
        ctx.emit_opcode(OP_CMP);
        return;
    }

    else if (type == "GT") {
    // a > b  ==>  b < a
    lower(ast->right, ctx);
    lower(ast->left, ctx);
    ctx.emit_opcode(OP_CMP);
    return;
}

else if (type == "LE") {
    // a <= b  ==>  !(b < a)
    lower(ast->right, ctx);
    lower(ast->left, ctx);
    ctx.emit_opcode(OP_CMP);          // b < a
    ctx.emit_opcode_with_operand(OP_PUSH, 0);
    ctx.emit_opcode(OP_CMP);          // !(b < a)
    return;
}

else if (type == "GE") {
    // a >= b  ==>  !(a < b)
    lower(ast->left, ctx);
    lower(ast->right, ctx);
    ctx.emit_opcode(OP_CMP);          // a < b
    ctx.emit_opcode_with_operand(OP_PUSH, 0);
    ctx.emit_opcode(OP_CMP);          // !(a < b)
    return;
}

else if (type == "EQ") {
    // a == b  ==>  !(a < b) && !(b < a)

    // !(a < b)
    lower(ast->left, ctx);
    lower(ast->right, ctx);
    ctx.emit_opcode(OP_CMP);
    ctx.emit_opcode_with_operand(OP_PUSH, 0);
    ctx.emit_opcode(OP_CMP);

    // !(b < a)
    lower(ast->right, ctx);
    lower(ast->left, ctx);
    ctx.emit_opcode(OP_CMP);
    ctx.emit_opcode_with_operand(OP_PUSH, 0);
    ctx.emit_opcode(OP_CMP);

    // AND
    ctx.emit_opcode(OP_MUL);
    return;
}

else if (type == "NEQ") {
    // a != b  ==>  (a < b) || (b < a)

    // a < b
    lower(ast->left, ctx);
    lower(ast->right, ctx);
    ctx.emit_opcode(OP_CMP);

    // b < a
    lower(ast->right, ctx);
    lower(ast->left, ctx);
    ctx.emit_opcode(OP_CMP);

    // OR
    ctx.emit_opcode(OP_ADD);
    ctx.emit_opcode_with_operand(OP_PUSH, 0);
    ctx.emit_opcode(OP_CMP);   // normalize to 0/1
    return;
}

    /* ---------------- LOGICAL (NON-SHORT-CIRCUIT) ---------------- */

    else if (type == "AND") {
        lower(ast->left, ctx);
        lower(ast->right, ctx);
        ctx.emit_opcode(OP_MUL);   // 1*1 = 1, else 0
        return;
    }

    else if (type == "OR") {
        lower(ast->left, ctx);
        lower(ast->right, ctx);
        ctx.emit_opcode(OP_ADD);   // >0 means true
        ctx.emit_opcode_with_operand(OP_PUSH, 0);
        ctx.emit_opcode(OP_CMP);   // normalize to 0/1
        return;
    }

    else if (type == "NOT") {
        lower(ast->left, ctx);
        ctx.emit_opcode_with_operand(OP_PUSH, 0);
        ctx.emit_opcode(OP_CMP);
        return;
    }

    /* ---------------- IF / IF-ELSE ---------------- */

    else if (type == "IF") {
        // IF condition
        lower(ast->left, ctx);

        ctx.emit_opcode(OP_JZ);
        uint32_t jz_pos = ctx.current_position();
        ctx.emit_uint32(0);

        if (ast->right && ast->right->type == "BRANCH") {
            // IF-ELSE
            lower(ast->right->left, ctx);

            ctx.emit_opcode(OP_JMP);
            uint32_t jmp_pos = ctx.current_position();
            ctx.emit_uint32(0);

            uint32_t else_pos = ctx.current_position();
            ctx.patch_uint32(jz_pos, else_pos);

            lower(ast->right->right, ctx);

            uint32_t end_pos = ctx.current_position();
            ctx.patch_uint32(jmp_pos, end_pos);
        } else {
            // IF only
            lower(ast->right, ctx);
            uint32_t end_pos = ctx.current_position();
            ctx.patch_uint32(jz_pos, end_pos);
        }
        return;
    }

    

else if (type == "WHILE") {

    // Save start of loop (condition)
    uint32_t loop_start = ctx.current_position();
    cout << "[WHILE] start=" << loop_start << endl;

    // Generate condition
    lower(ast->left, ctx);   // i < 5  → leaves 0/1 on stack

    // Jump if false
    ctx.emit_opcode(OP_JZ);
    uint32_t jz_pos = ctx.current_position();
    ctx.emit_uint32(0);   // placeholder

    // Loop body
    lower(ast->right, ctx);

    // Jump back to condition
    ctx.emit_opcode_with_operand(OP_JMP, loop_start);

    // Patch exit
    uint32_t loop_end = ctx.current_position();
    cout << "[WHILE] end=" << loop_end << endl;

    ctx.patch_uint32(jz_pos, loop_end);

    return;
}


    /* ---------------- BLOCK ---------------- */

    else if (type == "BLOCK") {
        lower(ast->left, ctx);
        return;
    }
    else if (type == "NEW_PAIR") {
        lower(ast->left, ctx);
        lower(ast->right, ctx);
        ctx.emit_opcode(OP_NEW_PAIR);
        return;
    }

    else if (type == "NEW_FUNCTION") {
        ctx.emit_opcode(OP_NEW_FUNCTION);
        return;
    }

    else if (type == "NEW_CLOSURE") {
        lower(ast->left, ctx);   // function
        lower(ast->right, ctx);  // environment
        ctx.emit_opcode(OP_NEW_CLOSURE);
        return;
    }

    /* ---------------- GARBAGE COLLECTION ---------------- */

    else if (type == "GC") {
        ctx.emit_opcode(OP_GC);
        return;
    }
    else {
        throw runtime_error("Unknown AST node type: " + type);
    }
}