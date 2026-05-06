#include <iostream>
#include <string>
#include <map>
#include <sstream>
#include <vector>
#include <cstdint>


#include "../lab-3_5/runner.hpp"
#include "../lab-3_5/vm/vm.hpp"


using namespace std;

struct Program {
    int pid;
    string filename;
    string state; // submitted, running, paused, terminated
};

map<int, Program> programs;
int next_pid = 1;

struct ExecContext {
    VM:: VirtualMachine vm;
   
    bool running = false;
};

map<int, ExecContext> contexts;



int getHeapCount(int pid){

    if(!contexts.count(pid)) return 0;

    return contexts[pid].vm.get_live_objects();
}


int getUsedMemory(int pid){

    if(!contexts.count(pid)) return 0;

    return contexts[pid].vm.heap_size();
}


void stopVM(int pid){

    if(!contexts.count(pid)) return;

    contexts[pid].vm.reset();
}


void clearMemory(int pid){

    if(!contexts.count(pid)) return;

    contexts[pid].vm.gc();
}


void runProgram(const string& file, int pid){

    ExecContext &ctx = contexts[pid];

    ctx.running = true;
   
    executeProgram(file,ctx.vm);   // Full pipeline

    ctx.running = false;
}





void debugProgram(int pid){

    if(!programs.count(pid)){
        cout << "Invalid PID\n";
        return;
    }
    ExecContext &ctx=contexts[pid];
    debugExecute(programs[pid].filename,ctx.vm);
}


void memStatProgram(int pid){

    if(!programs.count(pid)){
        cout << "Invalid PID\n";
        return;
    }

    int objects = getHeapCount(pid);
    int memory  = getUsedMemory(pid);

    cout << "[GC] Heap objects: " << objects << endl;
    cout << "[GC] Used memory: " << memory << " bytes\n";
}



void killProgram(int pid){

    if(!programs.count(pid)){
        cout << "Invalid PID\n";
        return;
    }

    stopVM(pid);        // Stop VM
    clearMemory(pid);   // Free heap

    contexts.erase(pid); // Remove context

    programs[pid].state = "terminated";

    cout << "Killed PID " << pid << endl;
}


int main(){

    string input;

    cout << "Integrated Shell Started\n";

    while(true){

        cout << "myshell > ";
        getline(cin, input);

        if(cin.eof()) break;
        if(input.empty()) continue;

        string cmd, arg;
        stringstream ss(input);

        ss >> cmd >> arg;


        /* ---------- EXIT ---------- */

        if(cmd == "exit"){
            break;
        }


        /* ---------- SUBMIT ---------- */

        else if(cmd == "submit"){

            if(arg.empty()){
                cout << "Usage: submit <file>\n";
                continue;
            }

            int pid = next_pid++;

            programs[pid] = { pid, arg, "submitted" };

            cout << "PID = " << pid << endl;
        }


        /* ---------- RUN ---------- */

        else if(cmd == "run"){

            if(arg.empty()){
                cout << "Usage: run <pid>\n";
                continue;
            }

            int pid = stoi(arg);

            if(!programs.count(pid)){
                cout << "Invalid PID\n";
                continue;
            }

            if(programs[pid].state != "submitted"){
                cout << "Cannot run in current state\n";
                continue;
            }

            programs[pid].state = "running";

            runProgram(programs[pid].filename, pid);
        }


        /* ---------- DEBUG ---------- */

        else if(cmd == "debug"){

            if(arg.empty()){
                cout << "Usage: debug <pid>\n";
                continue;
            }

            int pid = stoi(arg);

            if(!programs.count(pid)){
                cout << "Invalid PID\n";
                continue;
            }

            programs[pid].state = "paused";

            debugProgram(pid);
        }


        /* ---------- KILL ---------- */

        else if(cmd == "kill"){

            if(arg.empty()){
                cout << "Usage: kill <pid>\n";
                continue;
            }

            int pid = stoi(arg);

            killProgram(pid);
        }


        /* ---------- MEMSTAT ---------- */

        else if(cmd == "memstat"){

            if(arg.empty()){
                cout << "Usage: memstat <pid>\n";
                continue;
            }

            int pid = stoi(arg);

            memStatProgram(pid);
        }


        /* ---------- UNKNOWN ---------- */

        else{
            cout << "Unknown command\n";
        }
    }

    return 0;
}
