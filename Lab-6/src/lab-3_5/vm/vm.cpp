#include "vm.hpp"
#include <iostream>
#include <stdexcept>
#include <cstring>

using namespace std;

namespace VM {

// Initializes VM with empty state and 1024 memory cells
VirtualMachine::VirtualMachine() 
    : pc(0), halted(false), memory(1024, Value::make_int(0)), heap_head(nullptr), total_allocated(0), total_freed(0) {
}

VirtualMachine::~VirtualMachine(){
    Obj* curr = heap_head;
    while (curr) {
        Obj* next = curr->next;
        delete curr;
        curr = next;
    }
}

Obj* VirtualMachine::alloc_obj(Obj* obj) {
    obj->next = heap_head;
    heap_head = obj;
    total_allocated++;
    return obj;
}

void VirtualMachine::mark_roots() {
    stack<Value> temp = operand_stack;
    while (!temp.empty()) {
        Value v = temp.top();
        temp.pop();
        if (v.type == ValueType::OBJ && v.obj) {
            mark_object(v.obj);
        }
    }
    for(const Value& v : memory) {
        if(v.type == ValueType::OBJ && v.obj) {
            mark_object(v.obj);
        }
    }
}

void VirtualMachine::mark_object(Obj* root) {
    vector<Obj*> worklist;
    worklist.push_back(root);

    while (!worklist.empty()) {
        Obj* obj = worklist.back();
        worklist.pop_back();

        if (!obj || obj->marked) continue;

        obj->marked = true;

        switch (obj->type) {
        case ObjType::PAIR: {
            auto* p = static_cast<ObjPair*>(obj);
            worklist.push_back(p->left);
            worklist.push_back(p->right);
            break;
        }
        case ObjType::CLOSURE: {
            auto* c = static_cast<ObjClosure*>(obj);
            worklist.push_back(c->fn);
            worklist.push_back(c->env);
            break;
        }
        case ObjType::FUNCTION:
            break;
        }
    }
}

void VirtualMachine::sweep() {
    Obj** obj = &heap_head;

    while (*obj) {
        if (!(*obj)->marked) {
            Obj* unreached = *obj;
            *obj = unreached->next;
            delete unreached;
            total_freed++;
        } else {
            (*obj)->marked = false;
            obj = &(*obj)->next;
        }
    }
}

void VirtualMachine::dump_stack() const {
    cout << "Operand Stack (top -> bottom):" << endl;

    if (operand_stack.empty()) {
        cout << "  <empty>" << endl;
        return;
    }

    stack<Value> temp = operand_stack;
    int idx = 0;

    while (!temp.empty()) {
        const Value& v = temp.top();
        cout << "  [" << idx << "] ";

        if (v.type == ValueType::INT) {
            cout << "INT " << v.i << endl;
        } else {
            cout << "OBJ " << v.obj << endl;
        }

        temp.pop();
        idx++;
    }
}

size_t VirtualMachine::heap_size() const {
    size_t count = 0;
    Obj* curr = heap_head;

    while (curr) {
        count++;
        curr = curr->next;
    }
    return count;
}

void VirtualMachine::dump_heap() const {
    cout << "Heap Objects:" << endl;

    if (!heap_head) {
        cout << "  <empty>" << endl;
        return;
    }

    Obj* curr = heap_head;
    int idx = 0;

    while (curr) {
        cout << "  [" << idx << "] ";

        switch (curr->type) {
        case ObjType::PAIR: {
            auto* p = static_cast<ObjPair*>(curr);
            cout << "PAIR @ " << curr
                 << " (left=" << p->left
                 << ", right=" << p->right << ")";
            break;
        }
        case ObjType::FUNCTION:
            cout << "FUNCTION @ " << curr;
            break;

        case ObjType::CLOSURE: {
            auto* c = static_cast<ObjClosure*>(curr);
            cout << "CLOSURE @ " << curr
                 << " (fn=" << c->fn
                 << ", env=" << c->env << ")";
            break;
        }
        }

        cout << endl;
        curr = curr->next;
        idx++;
    }

    cout << "Heap size: " << heap_size() << " object(s)" << endl;
}

size_t VirtualMachine::get_total_allocated() const {
    return total_allocated;
}

size_t VirtualMachine::get_total_freed() const {
    return total_freed;
}

size_t VirtualMachine::get_live_objects() const {
    return total_allocated - total_freed;
}



void VirtualMachine::gc() {
    size_t before = get_live_objects();

    mark_roots();
    sweep();
    size_t after = get_live_objects();

    cout<<"[GC] Freed: "<<(before-after)<<"\n[GC] Live: "<<after<<endl;
}


void VirtualMachine::reset() {
    pc = 0;
    halted = false;
    while(!operand_stack.empty()){
        operand_stack.pop();
    }
    call_stack.clear();
    //fill(memory.begin(), memory.end(), 0);
    for(auto& v : memory) {
        v = Value::make_int(0);
    }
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
            opcode != OP_HALT && opcode != OP_NEW_PAIR && opcode != OP_NEW_FUNCTION && opcode != OP_NEW_CLOSURE && opcode != OP_GC) {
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

Value VirtualMachine::pop_value() {
    if (operand_stack.empty()) {
        throw runtime_error("Stack underflow");
    }

    Value v = operand_stack.top();
    operand_stack.pop();
    return v;
}

int32_t VirtualMachine::pop_operand() {
    if (operand_stack.empty()) {
        throw runtime_error("Stack underflow");
    }
    Value v = operand_stack.top();
    operand_stack.pop();

    if (v.type != ValueType::INT) {
        throw runtime_error("Expected INT on operand stack");
    }

    return v.i;
}

void VirtualMachine::push_operand(int32_t value) {
    operand_stack.push(Value::make_int(value));
}

int32_t VirtualMachine::get_top() const {
    if (operand_stack.empty()) {
        throw runtime_error("Stack is empty");
    }
    Value v = operand_stack.top();
    if (v.type != ValueType::INT) {
        throw runtime_error("Top of stack is not INT");
    }
    return v.i;

}

// Decode done. Now Execution start
void VirtualMachine::execute_push() {
    uint32_t value = read_uint32();
    push_operand(static_cast<int32_t>(value));
}

void VirtualMachine::execute_pop() {
    
    pop_value();
}

void VirtualMachine::execute_dup() {
    if (operand_stack.empty()) {
        throw runtime_error("Cannot DUP: stack is empty");
    }
    Value v = operand_stack.top();
    operand_stack.push(v);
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
    Value value = pop_value();
    memory[idx] = value;
}

void VirtualMachine::execute_load() {
    uint32_t idx = read_uint32();
    if (idx >= memory.size()) {
        throw runtime_error("Memory index out of bounds");
    }
    operand_stack.push(memory[idx]);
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
    
    while (operand_stack.size() > frame.stack_base) {
        operand_stack.pop();
    }
    
    // Return to saved address
    pc = frame.return_address;
}

void VirtualMachine::execute_new_pair() {
    Value right = pop_value();
    Value left  = pop_value();

    Obj* l = (left.type == ValueType::OBJ) ? left.obj : nullptr;
    Obj* r = (right.type == ValueType::OBJ) ? right.obj : nullptr;

    Obj* pair = alloc_obj(new ObjPair(l, r));
    push_object(pair);
}

void VirtualMachine::execute_new_function() {
    Obj* fn = alloc_obj(new ObjFunction());
    push_object(fn);
}

void VirtualMachine::execute_new_closure() {
    Value env = pop_value();
    Value fn  = pop_value();

    if (fn.type != ValueType::OBJ) {
        throw runtime_error("Closure requires function object");
    }

    Obj* closure = alloc_obj(
        new ObjClosure(static_cast<ObjFunction*>(fn.obj),
                       env.type == ValueType::OBJ ? env.obj : nullptr)
    );

    push_object(closure);
}

void VirtualMachine::push_object(Obj* obj) {
    operand_stack.push(Value::make_obj(obj));
}


void VirtualMachine::execute_gc() {
    gc();
}


// The fetch-decode-execute cycle
void VirtualMachine::run() {
    halted = false;
    
    while (step()) {
        
    }
}
bool VirtualMachine::step() {

    if (halted || pc >= bytecode.size())
        return false;

    // FETCH
    uint8_t opcode = bytecode[pc];
    pc++;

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

            case OP_NEW_PAIR:     execute_new_pair(); break;
            case OP_NEW_FUNCTION: execute_new_function(); break;
            case OP_NEW_CLOSURE:  execute_new_closure(); break;

            case OP_GC: execute_gc(); break;

            case OP_HALT:
                halted = true;
                return false;

            default:
                throw runtime_error("Unknown opcode");
        }
    }
    catch(const exception& e){
        cerr << "Debug error: " << e.what() << endl;
        return false;
    }

    return true;
}

}