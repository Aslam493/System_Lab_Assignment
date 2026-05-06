; Test 3: Transitive Reachability
PUSH 0
PUSH 0
NEW_PAIR      ; a

DUP           ; duplicate a
PUSH 0
NEW_PAIR      ; b = new_pair(a, NULL)

GC
HALT
