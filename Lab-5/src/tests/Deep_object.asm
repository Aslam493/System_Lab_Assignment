; Test 5: Deep Object Graph (iterative marking)
PUSH 0
PUSH 0
NEW_PAIR      ; root

DUP
PUSH 0
NEW_PAIR      ; chain 1

DUP
PUSH 0
NEW_PAIR      ; chain 2

DUP
PUSH 0
NEW_PAIR      ; chain 3

GC
HALT
