; Test 2: Unreachable Object
PUSH 0
PUSH 0
NEW_PAIR      ; a created but NOT rooted
POP           ; remove reference
GC
HALT
