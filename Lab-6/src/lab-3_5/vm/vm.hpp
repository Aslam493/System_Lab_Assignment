#ifndef VM_HPP
#define VM_HPP

#include <vector>
#include <stack>
#include <cstdint>
#include <string>
#include <stdexcept>
#include "instruction.hpp"
#include "frame.hpp"
#include "object.hpp"

using namespace std;

namespace VM {

enum class ValueType {
    INT,
    OBJ
};

struct Value {
    ValueType type;
    int32_t i;
    Obj* obj;

    static Value make_int(int32_t v) {
        Value val;
        val.type = ValueType::INT;
        val.i = v;
        val.obj = nullptr;
        return val;
    }

    static Value make_obj(Obj* o) {
        Value val;
        val.type = ValueType::OBJ;
        val.obj = o;
        return val;
    }
};

class VirtualMachine {
private:
    vector<uint8_t> bytecode;        
    stack<Value> operand_stack;   
    vector<CallFrame> call_stack;    
    vector<Value> memory;        
    uint32_t pc;                         
    bool halted;    
    Obj* heap_head;   
    
    size_t total_allocated;   
    size_t total_freed;       

    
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

    void execute_new_pair();
    void execute_new_function();
    void execute_new_closure();
    void execute_gc();

    Value pop_value();

    int32_t pop_operand();               
    void push_operand(int32_t value);   
    void push_object(Obj* obj);
    uint32_t read_uint32();              
    void validate_bytecode();          
    
public:
    Obj* alloc_obj(Obj* obj);
    void mark_roots();
    void mark_object(Obj* root);
    void sweep();
    void gc();
    bool has_value() const {
        return !operand_stack.empty();
    }

    Value top_value() const {
        if (operand_stack.empty()) {
            throw runtime_error("Stack empty");
        }
        return operand_stack.top();
    }

    void dump_stack() const;
    void dump_heap() const;
    size_t heap_size() const;

    size_t get_total_allocated() const;
    size_t get_total_freed() const;
    size_t get_live_objects() const;


    VirtualMachine();
    ~VirtualMachine();
    void load_bytecode(const vector<uint8_t>& code);
    void run();
    int32_t get_top() const;
    bool is_halted() const { return halted; }
    void reset();
    const vector<Value>& getMemory() const {
        return memory;
    }
    bool step();
    uint32_t getPC() const {
    return pc;
}

};

} 

#endif 