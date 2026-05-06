        PUSH 7          
        CALL square     
        HALT            ; Result should be 49

square:
        DUP             ; Duplicate argument
        MUL             
        RET             ; Return with result on stack