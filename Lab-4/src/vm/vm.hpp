#ifndef VM_HPP
#define VM_HPP

#include <vector>
#include <stack>
#include <cstdint>
#include <string>
#include "instruction.hpp"
#include "frame.hpp"

using namespace std;

namespace VM {

class VirtualMachine {
private:
    vector<uint8_t> bytecode;        
    vector<int32_t> operand_stack;   
    vector<CallFrame> call_stack;    
    vector<int32_t> memory;        
    uint32_t pc;                         
    bool halted;                         
    
    void execute_push();
    void execute_pop();
    void execute_dup();
    void execute_add();
    void execute_sub();
    void execute_mul();
    void execute_div();
    void execute_cmp();
    void execute_jmp();
    void execute_jz();
    void execute_jnz();
    void execute_store();
    void execute_load();
    void execute_call();
    void execute_ret();
    
    int32_t pop_operand();               
    void push_operand(int32_t value);   
    uint32_t read_uint32();              
    void validate_bytecode();          
    
public:
    VirtualMachine();
    void load_bytecode(const vector<uint8_t>& code);
    void run();
    int32_t get_top() const;
    void stack_elemnt();
    bool is_halted() const { return halted; }
    void reset();
};

} 

#endif 