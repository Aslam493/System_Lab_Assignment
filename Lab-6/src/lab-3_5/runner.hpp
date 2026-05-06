#ifndef RUNNER_HPP
#define RUNNER_HPP
#include "../lab-3_5/vm/vm.hpp"
#include <string>

void executeProgram(const std::string& file,VM::VirtualMachine& vm);

void debugExecute(const std::string& file,VM::VirtualMachine& vm);

#endif
