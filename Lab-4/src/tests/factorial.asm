        PUSH 5          
        STORE 0         
        PUSH 1          
        STORE 1         

loop:   
        LOAD 0          
        PUSH 1         
        CMP             ; Check if TOS < 1
        JZ done        ; If TOS >= 1, continue

        ; n <= 0, we're done
        LOAD 1          ; Load result
        HALT

done:
        ; result = result * n
        LOAD 1           
        LOAD 0          
        MUL            
        STORE 1        

        ; n = n - 1
        LOAD 0          
        PUSH 1          
        SUB             
        STORE 0         

        JMP loop        

; Expected result: 120