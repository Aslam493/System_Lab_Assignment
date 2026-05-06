# Mini UNIX Shell — README (Improved Version)

A complete user‑facing documentation for the Mini UNIX Shell implemented in **main.cpp**.

---

# 📌 Table of Contents
1. Introduction  
2. Features  
3. Installation & Compilation  
4. Usage Guide  
5. Built‑in Commands  
6. Redirection  
7. Pipelines  
8. Background Execution  
9. Command History  
10. Signal Handling  
11. Examples  
12. Testing Guide  
13. Project Structure  
14. Contributors  

---

# 1. Introduction
The Mini UNIX Shell is a lightweight shell implemented in C++ as part of the **Cornerstone Project**.  
It mimics core UNIX shell functionalities such as executing commands, pipelines, redirections, and job management.

---

# 2. Features
### ✔ Mandatory Features
- Execute external commands using `execvp()`
- Argument parsing including correct handling of quotes (`" "` and `' '`)
- I/O redirection (`<`, `>`)
- Single pipeline support (`cmd1 | cmd2`)
- Background execution using `&`
- Built‑ins: `cd`, `exit`
- Prevents shell termination on **Ctrl + C**
- Zombie process cleanup using `waitpid(WNOHANG)`

### ✔ Advanced Features (Implemented)
- Multi‑stage pipelines (`cmd1 | cmd2 | cmd3 | ...`)
- Command history (`history` command)
- Flexible quoted argument parsing

---

# 3. Installation & Compilation
Ensure you have **g++ (C++17 or later)** installed.

### Compile:
```bash
g++ -std=c++17 -Wall -Wextra -o myshell main.cpp
```

### Run:
```bash
./myshell
```

---

# 4. Usage Guide
When the shell runs, you will see:
```
myshell >
```

You can enter commands just like in any UNIX terminal.

To exit the shell:
```
exit
```
Or press **Ctrl + D**.

---

# 5. Built‑in Commands
### `cd`
Change directory.

Examples:
```bash
cd /tmp
cd                # Goes to $HOME
```

### `exit`
Terminates the shell.

### `history`
Displays previously executed commands.

---

# 6. Input & Output Redirection
### Output (`>`)
```
echo hello > file.txt
```

### Input (`<`)
```
wc -l < file.txt
```

---

# 7. Pipelines
### Two‑stage pipeline:
```
ls | grep cpp
```

### Multi‑stage pipeline:
```
seq 1 10 | grep 5 | wc -l
```

---

# 8. Background Execution
Append `&`:
```
sleep 10 &
```
The shell immediately returns to prompt while the command runs in background.

---

# 9. Command History
Show all previously executed commands:
```
history
```

---

# 10. Signal Handling
- Pressing **Ctrl + C** does **not** close the shell.
- Instead, it only terminates the running foreground command.
- Background jobs unaffected.

---

# 11. Examples
### Run `ls`, filter result, count lines:
```
ls | grep txt | wc -l
```

### Quoted strings:
```
echo "hello world"
echo 'this is a test'
```

### Redirection + pipeline:
```
cat < input.txt | grep hi > out.txt
```

---

# 12. Testing Guide
Suggested tests:
1. Simple commands (`ls`, `pwd`, `whoami`)
2. Quotes handling
3. `<`, `>` redirections
4. Pipelines
5. Multi‑stage pipelines
6. Background jobs
7. Ctrl‑C behavior
8. Redirection error handling
9. Invalid commands
10. Combined features

See full test suite in the `Test_Suite_Mini_UNIX_Shell.md` file.

---

# 13. Project Structure
```
/project
│── main.cpp
│── README.md
│── Test_Suite_Mini_UNIX_Shell.md
│── Technical_Report_Mini_UNIX_Shell.pdf
│── Makefile (optional)
│── screenshots/ (optional)
```

---

# 14. Contributors
- **Nishant Deep**
- **Aslam**

---

If you need additional documentation (Makefile, screenshots, tar.gz packaging), feel free to request!
