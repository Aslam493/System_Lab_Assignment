#include "vm.hpp"
#include <iostream>
#include <stdexcept>
#include <cstring>

using namespace std;

namespace VM {

// Initializes VM with empty state and 1024 memory cells
VirtualMachine::VirtualMachine() 
    : pc(0), halted(false), memory(1024, 0) {
}

void VirtualMachine::reset() {
    pc = 0;
    halted = false;
    operand_stack.clear();
    call_stack.clear();
    fill(memory.begin(), memory.end(), 0);
}

void VirtualMachine::load_bytecode(const vector<uint8_t>& code) {
    bytecode = code;
    validate_bytecode();
    reset();
}

void VirtualMachine::validate_bytecode() {
    uint32_t i = 0;
    while (i < bytecode.size()) {
        uint8_t opcode = bytecode[i];
        
        // Check if opcode is valid
        if (opcode != OP_PUSH && opcode != OP_POP && opcode != OP_DUP &&
            opcode != OP_ADD && opcode != OP_SUB && opcode != OP_MUL &&
            opcode != OP_DIV && opcode != OP_CMP && opcode != OP_JMP &&
            opcode != OP_JZ && opcode != OP_JNZ && opcode != OP_STORE &&
            opcode != OP_LOAD && opcode != OP_CALL && opcode != OP_RET &&
            opcode != OP_HALT) {
            throw runtime_error("Invalid opcode: " + 
                to_string((int)opcode) + " at position " + to_string(i));
        }
        
        i++;
        
        // Instructions with operands need 4 more bytes
        if (opcode == OP_PUSH || opcode == OP_JMP || opcode == OP_JZ ||
            opcode == OP_JNZ || opcode == OP_STORE || opcode == OP_LOAD ||
            opcode == OP_CALL) {
            if (i + 4 > bytecode.size()) {
                throw runtime_error("Incomplete operand at position " + 
                    to_string(i-1));
            }
            i += 4;
        }
    }
}

uint32_t VirtualMachine::read_uint32() {
    if (pc + 4 > bytecode.size()) {
        throw runtime_error("Attempted to read beyond bytecode");
    }
    
    // Little-endian encoding
    uint32_t value = 
        bytecode[pc] |
        (bytecode[pc+1] << 8) |
        (bytecode[pc+2] << 16) |
        (bytecode[pc+3] << 24);
    
    pc += 4;
    return value;
}

int32_t VirtualMachine::pop_operand() {
    if (operand_stack.empty()) {
        throw runtime_error("Stack underflow");
    }
    int32_t value = operand_stack.back();
    operand_stack.pop_back();
    return value;
}

void VirtualMachine::push_operand(int32_t value) {
    operand_stack.push_back(value);
}

int32_t VirtualMachine::get_top() const {
    if (operand_stack.empty()) {
        throw runtime_error("Stack is empty");
    }
    return operand_stack.back();
}
void VirtualMachine::stack_elemnt(){
    if(operand_stack.empty()) {
        throw runtime_error("Stack is empty");
    }
    while(!operand_stack.empty()){
    int32_t x=operand_stack.back();
    operand_stack.pop_back();
    cout<< x<<" ,";
   
}
    cout<<endl; 
}

// Decode done. Now Execution start
void VirtualMachine::execute_push() {
    uint32_t value = read_uint32();
    push_operand(static_cast<int32_t>(value));
}

void VirtualMachine::execute_pop() {
    pop_operand();
}

void VirtualMachine::execute_dup() {
    if (operand_stack.empty()) {
        throw runtime_error("Cannot DUP: stack is empty");
    }
    int32_t top = operand_stack.back();
    push_operand(top);
}

void VirtualMachine::execute_add() {
    int32_t b = pop_operand();
    int32_t a = pop_operand();
    push_operand(a + b);
}

void VirtualMachine::execute_sub() {
    int32_t b = pop_operand();
    int32_t a = pop_operand();
    push_operand(a - b);
}

void VirtualMachine::execute_mul() {
    int32_t b = pop_operand();
    int32_t a = pop_operand();
    push_operand(a * b);
}

void VirtualMachine::execute_div() {
    int32_t b = pop_operand();
    int32_t a = pop_operand();
    if (b == 0) {
        throw runtime_error("Division by zero");
    }
    push_operand(a / b);
}

void VirtualMachine::execute_cmp() {
    int32_t b = pop_operand();
    int32_t a = pop_operand();
    push_operand(a < b ? 1 : 0);
}

void VirtualMachine::execute_jmp() {
    uint32_t addr = read_uint32();
    if (addr >= bytecode.size()) {
        throw runtime_error("Jump target out of bounds");
    }
    pc = addr;
}

void VirtualMachine::execute_jz() {
    uint32_t addr = read_uint32();
    int32_t condition = pop_operand();
    if (condition == 0) {
        if (addr >= bytecode.size()) {
            throw runtime_error("Jump target out of bounds");
        }
        pc = addr;
    }
}

void VirtualMachine::execute_jnz() {
    uint32_t addr = read_uint32();
    int32_t condition = pop_operand();
    if (condition != 0) {
        if (addr >= bytecode.size()) {
            throw runtime_error("Jump target out of bounds");
        }
        pc = addr;
    }
}

void VirtualMachine::execute_store() {
    uint32_t idx = read_uint32();
    if (idx >= memory.size()) {
        throw runtime_error("Memory index out of bounds");
    }
    int32_t value = pop_operand();
    memory[idx] = value;
}

void VirtualMachine::execute_load() {
    uint32_t idx = read_uint32();
    if (idx >= memory.size()) {
        throw runtime_error("Memory index out of bounds");
    }
    push_operand(memory[idx]);
}

void VirtualMachine::execute_call() {
    uint32_t addr = read_uint32();
    if (addr >= bytecode.size()) {
        throw runtime_error("Call target out of bounds");
    }
    call_stack.push_back(CallFrame(pc, operand_stack.size()));
    
    // Jump to function
    pc = addr;
}

void VirtualMachine::execute_ret() {
    if (call_stack.empty()) {
        throw runtime_error("Return with empty call stack");
    }
    
    // Restore state from call stack
    CallFrame frame = call_stack.back();
    call_stack.pop_back();
    //resize stack
  
    // Return to saved address

    pc = frame.return_address;
}

// The fetch-decode-execute cycle
void VirtualMachine::run() {
    halted = false;
    
    while (!halted && pc < bytecode.size()) {
        // FETCH
        uint8_t opcode = bytecode[pc];
        pc++;  
        
        // DECODE & EXECUTE
        try {
            switch(opcode) {
                case OP_PUSH:  execute_push();  break;
                case OP_POP:   execute_pop();   break;
                case OP_DUP:   execute_dup();   break;
                case OP_ADD:   execute_add();   break;
                case OP_SUB:   execute_sub();   break;
                case OP_MUL:   execute_mul();   break;
                case OP_DIV:   execute_div();   break;
                case OP_CMP:   execute_cmp();   break;
                case OP_JMP:   execute_jmp();   break;
                case OP_JZ:    execute_jz();    break;
                case OP_JNZ:   execute_jnz();   break;
                case OP_STORE: execute_store(); break;
                case OP_LOAD:  execute_load();  break;
                case OP_CALL:  execute_call();  break;
                case OP_RET:   execute_ret();   break;
                case OP_HALT:  
                    halted = true; 
                    break;
                default:
                    throw runtime_error("Unknown opcode: " + 
                        to_string((int)opcode));
            }
        } catch (const exception& e) {
            cerr << "Runtime error at PC=" << (pc-1) 
                      << ": " << e.what() << endl;
            throw;
        }
    }
}

}