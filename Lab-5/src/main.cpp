#include <iostream>
#include <fstream>
#include <vector>
#include "vm/vm.hpp"
#include "assembler/assembler.hpp"
#include <chrono>
using namespace std;

using namespace VM;

// Load bytecode from binary file
vector<uint8_t> load_bytecode_file(const string& filename) {
    ifstream file(filename, ios::binary);
    if (!file) {
        throw runtime_error("Cannot open bytecode file: " + filename);
    }
    
    return vector<uint8_t>(
        (istreambuf_iterator<char>(file)),
        istreambuf_iterator<char>()
    );
}

int main(int argc, char* argv[]) {
    if (argc < 3) {
        cerr << "Usage: " << argv[0] << " <mode> <file>" << endl;
        cerr << "Modes:" << endl;
        cerr << "  asm <file.asm>     - Assemble source to bytecode" << endl;
        cerr << "  run <file.bc>      - Run bytecode file" << endl;
        cerr << "  exec <file.asm>    - Assemble and run in one step" << endl;
        return 1;
    }
    
    string mode = argv[1];
    string filename = argv[2];
    
    try {
        if (mode == "asm") {
            // Assemble mode: Converts asm to byte code
            Assembler assembler;
            auto start1 = chrono::high_resolution_clock::now();
            vector<uint8_t> bytecode = assembler.assemble_file(filename);
            auto end1 = chrono::high_resolution_clock::now();
            auto duration1 = chrono::duration_cast<chrono::microseconds>(end1 - start1);
            cout<<"[Assembler] Execution time:"<<duration1.count()<<"ms"<<endl;
            
            
            string output = filename.substr(0, filename.find_last_of('.')) + ".bc";
            assembler.save_bytecode(output, bytecode);
            
            cout << "Assembly successful: " << output << endl;
            cout << "Bytecode size: " << bytecode.size() << " bytes" << endl;
        }
        else if (mode == "run") {
            // Run mode: execute .bc file
            vector<uint8_t> bytecode = load_bytecode_file(filename);
            
            VirtualMachine vm;
            vm.load_bytecode(bytecode);
            
            auto start2 = chrono::high_resolution_clock::now();
            vm.run();
            auto end2 = chrono::high_resolution_clock::now();
            auto duration2 = chrono::duration_cast<chrono::microseconds>(end2 - start2);
            cout<<"[VM] Execution time:"<<duration2.count()<<"ms"<<endl;
            if (vm.is_halted()) {
                cout << "Execution completed successfully" << endl;
                try {
                    cout << "Result on stack: " << vm.get_top() << endl;
                } catch (...) {
                    cout << "Stack is empty" << endl;
                }
            }
            //vm.gc();
        }
        else if (mode == "exec") {
            // Execute mode: assemble and run immediately
            Assembler assembler;
            auto start3 = chrono::high_resolution_clock::now();
            vector<uint8_t> bytecode = assembler.assemble_file(filename);
            auto end3 = chrono::high_resolution_clock::now();
            auto duration3 = chrono::duration_cast<chrono::microseconds>(end3 - start3);
            cout<<"[Assembler] Execution time:"<<duration3.count()<<"ms"<<endl;
            
            cout << "Assembled " << bytecode.size() << " bytes" << endl;
            
            VirtualMachine vm;
            vm.load_bytecode(bytecode);
            
            auto start4 = chrono::high_resolution_clock::now();
            vm.run();
            auto end4 = chrono::high_resolution_clock::now();
            auto duration4 = chrono::duration_cast<chrono::microseconds>(end4 - start4);
            cout<<"[VM] Execution time:"<<duration4.count()<<"ms"<<endl;
            
            if (vm.is_halted()) {
                cout << "Execution completed" << endl;
                cout << "\n===== VM STATE AFTER EXECUTION =====" << endl;
                vm.dump_stack();
                cout << endl;
                vm.dump_heap();
                cout << "===================================\n";

            }
            //vm.gc();
        }
        else {
            cerr << "Unknown mode: " << mode << endl;
            return 1;
        }
    }
    catch (const exception& e) {
        cerr << "Error: " << e.what() << endl;
        return 1;
    }

    
    
    return 0;
}