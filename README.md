# 🐚 MINISHELL

A functional Unix shell implementation in C, developed as part of the Epitech curriculum.

![C](https://img.shields.io/badge/language-C-blue)
![Lines](https://img.shields.io/badge/lines-~4000-green)
![Functions](https://img.shields.io/badge/functions-60+-orange)
![Coding Style](https://img.shields.io/badge/coding%20style-Epitech-success)

## 📋 Table of Contents

- [About](#about)
- [Features](#features)
- [Project Structure](#project-structure)
- [Installation](#installation)
- [Usage](#usage)
- [Technical Implementation](#technical-implementation)
- [Examples](#examples)
- [Limitations](#limitations)
- [Learning Outcomes](#learning-outcomes)

## 🎯 About

MINISHELL is a simplified Unix shell that interprets and executes commands. This project demonstrates fundamental Unix concepts including process management, inter-process communication (IPC), and file descriptor manipulation.

**Project Phases:**
- **MINISHELL1:** Basic shell functionality (command execution, built-ins, environment management)
- **MINISHELL2:** Advanced features (semicolons, pipes, redirections)

## ✨ Features

### Core Functionality
- ✅ Command execution with PATH resolution
- ✅ Built-in commands: `exit`, `env`, `cd`, `setenv`, `unsetenv`
- ✅ Environment variable management
- ✅ Signal handling
- ✅ Error handling and reporting

### Advanced Features (MINISHELL2)
- ✅ **Semicolons (`;`)** - Sequential command execution
- ✅ **Pipes (`|`)** - Connect command output to input (simple and multiple)
- ✅ **Output Redirection (`>`)** - Save command output to file

### Built-in Commands

| Command | Description |
|---------|-------------|
| `exit` | Terminate the shell |
| `env` | Display environment variables |
| `cd [directory]` | Change working directory (supports `cd -`) |
| `setenv VAR value` | Set environment variable |
| `unsetenv VAR` | Remove environment variable |

## 📁 Project Structure

```
minishell/
├── include/
│   └── minishell.h          # Header file with declarations
├── src/
│   ├── main.c               # REPL loop and dispatcher
│   ├── prompt.c             # User interface (prompt display, input reading)
│   ├── utils.c              # Command parsing utilities
│   ├── my_utils.c           # Custom string functions
│   ├── execute.c            # Command execution (fork/execve)
│   ├── builtins.c           # Built-in command implementations
│   ├── env_list.c           # Environment management (linked list)
│   ├── parser.c             # Advanced parsing (semicolons, pipes)
│   ├── pipes.c              # Pipeline execution
│   └── redirections.c       # I/O redirection handling
├── Makefile
└── README.md
```

## 🔧 Installation

### Prerequisites
- GCC or Clang compiler
- Make
- Linux/Unix system

### Build

```bash
# Clone the repository
git clone https://github.com/yourusername/minishell.git
cd minishell

# Compile
make

# Clean object files
make clean

# Full recompilation
make re
```

### Binary
The compiled binary will be named `mysh`.

## 🚀 Usage

### Starting the shell

```bash
./mysh
```

### Basic Commands

```bash
$> ls -l
$> pwd
$> echo "Hello World"
$> cd /tmp
$> cd -
```

### Semicolons (Sequential Execution)

```bash
$> ls ; pwd ; echo "Done"
```

### Pipes

```bash
# Simple pipe
$> ls | wc -l

# Multiple pipes
$> cat file.txt | grep "pattern" | wc -l
```

### Redirections

```bash
# Output to file
$> ls > output.txt

# View file
$> cat output.txt
```

### Environment Variables

```bash
# Set variable
$> setenv MY_VAR "hello"

# Display all variables
$> env

# Remove variable
$> unsetenv MY_VAR
```

### Exit

```bash
$> exit
```

## 🔬 Technical Implementation

### Key Unix Concepts

#### Process Management
- **`fork()`** - Creates child process
- **`execve()`** - Replaces process with new program
- **`waitpid()`** - Parent waits for child completion

#### Inter-Process Communication
- **`pipe()`** - Creates communication channel
- **`dup2()`** - Redirects file descriptors

#### File Descriptors
- `0` = stdin (standard input)
- `1` = stdout (standard output)
- `2` = stderr (standard error)

### Architecture Decisions

#### Environment as Linked List
Instead of using an array, the environment is stored as a linked list for efficient operations:

```c
typedef struct env_s {
    char *key;
    char *value;
    struct env_s *next;
} env_t;
```

**Advantages:**
- Add variable: O(1)
- Delete variable: Easy traversal and removal
- Modify variable: Search and update
- Convert to array when needed (for `execve`)

#### Built-in vs External Commands
Built-in commands execute in the parent process to modify the shell's state:
- `cd` must change the parent's directory
- `setenv`/`unsetenv` must modify the parent's environment

External commands execute in child processes via `fork()` + `execve()`.

### Pipes Implementation

#### Simple Pipe (2 commands)
```
ls | wc -l

1. pipe(pipefd) → Create communication channel
2. fork() CHILD1 → Execute ls with stdout → pipe
3. fork() CHILD2 → Execute wc with stdin ← pipe
4. close() pipes in parent
5. wait() for both children
```

#### Multiple Pipes (3+ commands)
```
ls | grep m | wc -l

For n commands → n-1 pipes needed
Each command:
  - If not first: stdin from previous pipe
  - If not last: stdout to next pipe
```

### Priority Management

Sequential detection approach:
1. Check for redirections (`>`)
2. Check for pipes (`|`)
3. Check for semicolons (`;`)
4. Execute as simple command

**Note:** This approach works for simple cases but has limitations with complex combinations (e.g., `ls ; cat file | wc -l`). A proper implementation would use an abstract syntax tree (AST) parser.

## 📝 Examples

### Example Session

```bash
$ ./mysh
$> pwd
/home/user/minishell
$> ls
Makefile  README.md  include  mysh  src
$> ls | wc -l
5
$> echo "test" > file.txt
$> cat file.txt
test
$> cd /tmp ; pwd ; cd - ; pwd
/tmp
/home/user/minishell
$> setenv TEST "hello world"
$> env | grep TEST
TEST=hello world
$> exit
```

## ⚠️ Limitations

### Known Limitations
- **Operator Combinations:** Commands mixing semicolons and pipes (e.g., `ls ; cat file | wc -l`) may not execute correctly due to sequential detection instead of proper precedence parsing
- **Redirections:** Only output redirection (`>`) is implemented. Input (`<`), append (`>>`), and here-document (`<<`) are not supported
- **Quotes:** String parsing with quotes is limited
- **Wildcards:** Glob patterns (`*`, `?`) are not expanded

### Design Trade-offs
- Chose **simplicity** over complete operator precedence
- Sequential detection works for all basic project requirements
- A syntax tree parser would be needed for full shell compatibility

## 🎓 Learning Outcomes

This project provided hands-on experience with:

### Unix Fundamentals
- Process creation and management (`fork`, `execve`, `wait`)
- File descriptor manipulation (`dup2`, `close`)
- Inter-process communication (pipes)
- Signal handling

### System Programming
- Memory management (dynamic allocation, linked lists)
- String manipulation and parsing
- Error handling and edge cases

### Software Engineering
- Modular architecture (9 independent modules)
- Clean code principles (<20 lines per function)
- Coding style compliance (Epitech norms)
- Version control with Git

### Problem Solving
- Debugging complex multi-process scenarios
- Managing file descriptor lifecycle
- Synchronizing parent and child processes

## 📊 Statistics

- **Lines of Code:** ~4000
- **Source Files:** 9
- **Functions:** 60+
- **Coding Style:** 100% Epitech compliant
- **Max Lines/Function:** <20

## 🏆 Acknowledgments

Developed as part of the **Epitech PSU (Unix System Programming)** curriculum.

**Key Concepts Mastered:**
- Unix process model
- Shell architecture
- IPC mechanisms
- File descriptor manipulation
- Modular C programming

---

**Author:** Chencho  
**Year:** 2026  
**Institution:** Epitech

---

## 📄 License

This project is part of the Epitech curriculum and is intended for educational purposes.
