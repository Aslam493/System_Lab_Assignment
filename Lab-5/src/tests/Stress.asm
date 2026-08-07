; Stress Test 2: 10,000 Pair Allocations and GC
; This test creates 10,000 pairs, pops them to make them garbage,
; and then triggers GC to verify it can handle a large number of objects.

PUSH 10000
STORE 0

LOOP:
    LOAD 0
    JZ END
    
    PUSH 0
    PUSH 0
    NEW_PAIR
    POP ; Make it garbage
    
    LOAD 0
    PUSH 1
    SUB
    STORE 0
    JMP LOOP
   
END:
    GC
    HALT
