# EasiScript

EasiScript is a beginner-friendly, extensible scripting language and interpreter written in C++. It is designed for educational and automation purposes, with a simple syntax inspired by Python and BASIC.

## Features
- Easy-to-read syntax
- Arithmetic, logic, string, file, and network commands
- Interactive REPL terminal
- Extensible with new commands
- Cross-platform (Windows, Linux, macOS)

## Getting Started

### Prerequisites
- C++17 compatible compiler (e.g., g++, clang++, MSVC)
- CMake (optional, for build automation)

### Building

#### Using g++ (Linux/macOS/WSL)
```sh
g++ -std=c++17 -o easiscript main.cpp parser.cpp lexer.cpp ASTNode.cpp interpreter.cpp gcobject.cpp
```

#### Using MSVC (Windows)
```sh
cl /EHsc /std:c++17 main.cpp parser.cpp lexer.cpp ASTNode.cpp interpreter.cpp gcobject.cpp
```

#### Using CMake
Create a `CMakeLists.txt` (not included by default) and run:
```sh
cmake .
make
```

### Running
```
./easiscript
```
You will see:
```
EasiScript Interactive Terminal Developed by PulsewaveSoftware
Type your EasiScript code below. Type 'exit' to quit.
>
```

## Language Syntax & Commands

### Print and Variables
```
print "Hello, World!"
set x = 42
print x
```

### Arithmetic
```
add 5 3
subtract 10 4
multiply 6 7
divide 20 5
mod 10 3
```

### Logic
```
if equal x 42
    print "x is 42"
endif
```

### Lists
```
list mylist
append mylist 10
append mylist 20
length mylist
```

### File I/O
```
open "file.txt" "w"
write "file.txt" "Hello file!"
close "file.txt"
```

### Networking
```
connect "127.0.0.1:8080"
send 1 "Hello"
receive 1
disconnect 1
```

### More Examples
See the `examples/` directory (if available) for more scripts.

## Extending EasiScript
- Add new commands by extending the `Interpreter` and `ASTNode` classes.
- See the source code for Doxygen documentation.

## Contributing
Pull requests are welcome! Please:
- Fork the repo
- Create a feature branch
- Add tests/examples if possible
- Open a pull request

## License
MIT License. See LICENSE file.

## Authors
PulsewaveSoftware, 2025
