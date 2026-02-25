# smart-pointer-cpp

Custom smart pointer implementation in C++ using reference counting.  
Built with CMake and structured for clean project organization.

## Features

- Manual reference counting mechanism
- Copy constructor & assignment operator handling
- Automatic memory management
- Clean separation of header and source files
- CMake build system

## Project Structure

```
include/    # Header files
src/        # Source files
CMakeLists.txt
```

## Build & Run

### 1) Configure and build

```bash
mkdir -p build
cd build
cmake ..
cmake --build .
```

### 2) Run

```bash
./smart_pointer
```

## Concepts Demonstrated

- RAII principle
- Rule of Three / Rule of Five
- Dynamic memory management
- Reference counting logic
- Copy semantics

## Technologies

- C++
- CMake

## License

MIT