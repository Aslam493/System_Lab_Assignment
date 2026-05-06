; Test 6: Closure Capture
PUSH 0
PUSH 0
NEW_PAIR          ; env

NEW_FUNCTION      ; fn

NEW_CLOSURE       ; cl = closure(fn, env)

GC
HALT
