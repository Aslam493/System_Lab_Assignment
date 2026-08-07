        PUSH 10000         ; Initial value
        CALL compute_sum
        HALT            ; Result: ((10+1)+1) = 12

increment:
        PUSH 1
        ADD
        RET

add_two:
        CALL increment  ; Add 1
        CALL increment  ; Add 1 again
        RET

compute_sum:
        CALL add_two
        RET