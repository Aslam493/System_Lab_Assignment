# Mini-UNIX Shell — Test Suite (10+ Test Cases)

This test suite is designed to validate correctness, robustness, and feature completeness of the Mini-UNIX Shell implemented in `main.cpp`.

---

## 1. Simple External Command
**Command:**
```
ls -la
```
**Expected:**
Directory listing printed.

---

## 2. Quoted Arguments
**Command:**
```
echo "hello world"
```
**Expected:**
```
hello world
```

**Command:**
```
echo 'a b c'
```
**Expected:**
```
a b c
```

---

## 3. Output Redirection
**Command:**
```
echo hi > out.txt
```
**Then:**
```
cat out.txt
```
**Expected:**
```
hi
```

---

## 4. Input Redirection
**Command:**
```
wc -l < out.txt
```
**Expected:**
Outputs number of lines in `out.txt`.

---

## 5. Two-Stage Pipeline
**Command:**
```
ls | grep cpp
```
**Expected:**
Filtered file list containing `.cpp`.

---

## 6. Multi-Stage Pipeline
**Command:**
```
seq 1 10 | grep 5 | wc -l
```
**Expected:**
```
1
```

---

## 7. Background Execution
**Command:**
```
sleep 5 &
```
**Expected:**
Shell prompt returns immediately and process runs in background.

---

## 8. Built-in cd
**Commands:**
```
cd /tmp
pwd
```
**Expected:**
```
/tmp
```

```
cd
pwd
```
**Expected:**
User's HOME directory path.

---

## 9. Ctrl-C Handling
**Command:**
```
sleep 30
```
Press **Ctrl+C**.

**Expected:**
`sleep` terminates, shell remains running.

---

## 10. Malformed Input Handling
**Command:**
```
echo "unterminated string
```
**Expected:**
Shell should NOT crash; may ignore line or show error.

**Command:**
```
cat < 
```
Expected: Should show error but shell must continue.

---

## 11. Invalid Command Handling
**Command:**
```
nonsensecmd123
```
**Expected:**
Error message like:
```
error: command not found
```
Shell continues running.

---

## 12. Background + Pipeline (Optional)
**Command:**
```
ls | grep txt &
```
**Expected:**
Background PID shown; pipeline runs correctly.

---

## 13. History Feature
**Commands:**
```
echo test
history
```
**Expected:**
`history` lists previously executed commands.

---

## End of Test Suite
