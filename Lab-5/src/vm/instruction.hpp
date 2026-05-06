#ifndef INSTRUCTION_HPP
#define INSTRUCTION_HPP

#include <cstdint>
#include <string>

using namespace std;

// Instruction opcodes

namespace VM {


const uint8_t OP_PUSH = 0x01;  // Push 32-bit value onto stack
const uint8_t OP_POP  = 0x02;  // Remove top element
const uint8_t OP_DUP  = 0x03;  // Duplicate top element
const uint8_t OP_HALT = 0xFF;  // Terminate execution

const uint8_t OP_ADD = 0x10;   // Addition: pop b, pop a, push a+b
const uint8_t OP_SUB = 0x11;   // Subtraction: pop b, pop a, push a-b
const uint8_t OP_MUL = 0x12;   // Multiplication: pop b, pop a, push a*b
const uint8_t OP_DIV = 0x13;   // Division: pop b, pop a, push a/b
const uint8_t OP_CMP = 0x14;   // Compare: push 1 if a<b, else 0

const uint8_t OP_JMP = 0x20;   // Unconditional jump to address
const uint8_t OP_JZ  = 0x21;   // Jump if top of stack is 0
const uint8_t OP_JNZ = 0x22;   // Jump if top of stack is NOT 0

const uint8_t OP_STORE = 0x30; // Store top to memory[idx]
const uint8_t OP_LOAD  = 0x31; // Load memory[idx] to stack
const uint8_t OP_CALL  = 0x40; // Call subroutine at address
const uint8_t OP_RET   = 0x41; // Return from subroutine

const uint8_t OP_NEW_PAIR     = 0x50;
const uint8_t OP_NEW_FUNCTION = 0x51;
const uint8_t OP_NEW_CLOSURE  = 0x52;
const uint8_t OP_GC           = 0x53;

 
inline string getOpcodeName(uint8_t opcode) {
    switch(opcode) {
        case OP_PUSH: return "PUSH";
        case OP_POP:  return "POP";
        case OP_DUP:  return "DUP";
        case OP_HALT: return "HALT";
        case OP_ADD:  return "ADD";
        case OP_SUB:  return "SUB";
        case OP_MUL:  return "MUL";
        case OP_DIV:  return "DIV";
        case OP_CMP:  return "CMP";
        case OP_JMP:  return "JMP";
        case OP_JZ:   return "JZ";
        case OP_JNZ:  return "JNZ";
        case OP_STORE: return "STORE";
        case OP_LOAD:  return "LOAD";
        case OP_CALL:  return "CALL";
        case OP_RET:   return "RET";
        case OP_NEW_PAIR:     return "NEW_PAIR";
        case OP_NEW_FUNCTION: return "NEW_FUNCTION";
        case OP_NEW_CLOSURE:  return "NEW_CLOSURE";
        case OP_GC:           return "GC";
        default:       return "UNKNOWN";
    }
}

} 

#endif 