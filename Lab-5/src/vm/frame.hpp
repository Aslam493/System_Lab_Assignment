#ifndef FRAME_HPP
#define FRAME_HPP

#include <cstdint>

namespace VM {

// CallFrame represents the state of a function call
// Function call ke baad pc ko return address mil jaaye
struct CallFrame {
    uint32_t return_address;  
    uint32_t stack_base;      // Base pointer for this frame's stack
    
    CallFrame(uint32_t ret_addr, uint32_t base) 
        : return_address(ret_addr), stack_base(base) {}
};


} 

#endif 