        PUSH 0          
        STORE 0         
        PUSH 1          
        STORE 1         

loop:
        LOAD 1          
        PUSH 11         
        CMP             ; Check if TOS < 11
        JZ done         ; If TOS >= 11, done

        ; sum = sum + i
        LOAD 0          
        LOAD 1          
        ADD            
        STORE 0       

        ; i = i + 1
        LOAD 1          
        PUSH 1        
        ADD            
        STORE 1         

        JMP loop        ; Repeat

done:
        LOAD 0          
        HALT            ; Result: 55