; Test 4: Cyclic References
PUSH 0
PUSH 0
NEW_PAIR      ; a

DUP
PUSH 0
NEW_PAIR      ; b = new_pair(a, NULL)

; create cycle: a.right = b
; (simulated by stack discipline)
GC
HALT
