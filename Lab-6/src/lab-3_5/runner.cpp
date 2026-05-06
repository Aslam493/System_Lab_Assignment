#include "runner.hpp"
#include "parser.hpp"
#include "lower/lower.hpp"
#include "vm/vm.hpp"
#include "vm/instruction.hpp" 
#include <set>
set<int> breakpoints;
set<int>pc_breakpoints;
extern FILE* yyin;
extern Node* root;
extern int yyparse();
int last_break=-1;
void debugExecute(const std::string& file,VM::VirtualMachine& vm){

    yyin = fopen(file.c_str(), "r");
    if(!yyin){
        perror("File open failed");
        return;
    }

    root = nullptr;

    if(yyparse()!=0 || !root){
        cout<<"Parse failed\n";
        return;
    }

    LoweringContext ctx;
    lower(root, ctx);
    ctx.emit_opcode(VM::OP_HALT);

    vm.reset();
    vm.load_bytecode(ctx.bytecode);
    cout << "Debugger started (step/next/quit)\n";
    string cmd;

    while(true){

        cout << "(debug)> ";
        cin >> cmd;

       
   if(cmd == "step"){

    int pc_now=vm.getPC();
    if(pc_breakpoints.count(pc_now)&&pc_now!=last_break){
        cout << "Stopped at PC " << pc_now << endl;
        vm.dump_stack();
        last_break=pc_now;
        continue;
    }
    if(!vm.step()){
        cout << "Program finished.\n";
        break;
    }
    last_break=-1;
    vm.dump_stack();
}

    else if(cmd == "next"){
        int start_pc = vm.getPC();
    if(pc_breakpoints.count(start_pc)&&start_pc!=last_break){
          cout << "Stopped at PC " << start_pc << endl;
          vm.dump_stack();
          last_break=start_pc;
           continue;
    }
    if(!vm.step()){
        cout << "Program finished.\n";
        break;
    }

     last_break=-1;
    vm.dump_stack();
    
}


        else if(cmd.find("memstat",0)==0){
        cout << "[GC] Heap objects: "
         << vm.get_live_objects()
         << endl;

    cout << "[GC] Used memory: "
         << vm.heap_size()
         << " bytes" << endl;
        }
    else if(cmd=="breakpc"){
        int addr;
        cin>>addr;
        pc_breakpoints.insert(addr);
        cout<<"Breakpoint set at Pc"<<addr <<endl;

    }
    else if(cmd == "cont"){

    while(true){

        int pc_now = vm.getPC();

        
        if(pc_breakpoints.count(pc_now) && pc_now != last_break){

            cout << "Stopped at PC " << pc_now << endl;
            vm.dump_stack();

            last_break = pc_now;
            break;
        }

        // Execute instruction
        if(!vm.step()){
            cout << "Program finished.\n";
            break;
        }

        // Allow future breaks
        last_break = -1;
    }
}

        else if(cmd == "quit"){
            break;
        }

        else{
            cout << "Commands: step | next | quit\n| break<line>";
        }
    }
}


void executeProgram(const std::string& file,VM::VirtualMachine& vm){

    yyin = fopen(file.c_str(), "r");
    if(!yyin){
        perror("File open failed");
        return;
    }

    root = nullptr;

    if(yyparse()!=0){
        cout<<"Parse failed\n";
        return;
    }

    if(!root){
        cout<<"Empty AST\n";
        return;
    }               

    LoweringContext ctx;
    lower(root, ctx);
    ctx.emit_opcode(VM::OP_HALT);
    vm.reset();
    vm.load_bytecode(ctx.bytecode);
    


    vm.run();
    auto& mem = vm.getMemory();

cout << "\n--- Variables ---\n";

for (auto& it : ctx.symbol_table) {

    string name = it.first;
    int slot = it.second;

    if (mem[slot].type == VM::ValueType::INT) {
        cout << name << " = " << mem[slot].i << endl;
    }
}



cout << "----------------\n";
}