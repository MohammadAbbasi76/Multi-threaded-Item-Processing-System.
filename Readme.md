# Multi-threaded Item Processing System

A C++ application demonstrating two-part multi-threaded item processing with JSON serialization. Part One generates items across multiple threads and exports to JSON. Part Two reads a JSON file and processes items in parallel.
## main story
**Problem Statement**

The desired output is a program that receives two types of input and behaves based on the input type. The first type is a number and the second type is a file name (the user is only allowed to enter one of these two input types in each execution). The program's behavior based on the input will be as follows (parts one and two):

**Part One:**
If the user enters a number as input:

1) The desired program receives a number between 1000 and 100000 from the user and creates one Thread for every 1000 units (for example, for input 10000, 10 Threads are created).

2) Each created thread is assigned an English alphabet letter as a name (such as a, b, c, ...), and in each thread, 1000 object items are created with the following conditions:

```
Class Item {
    int _id;
    string _name;
}
```

The values of id and name for each object are determined as follows:
- **id**: For each object, it equals its index from one to 1000 (example: first object is 1, second object is 2, ..., last object is 1000)
- **name**: For each object, it consists of the combination of the thread name and the object's id.

Examples:
- a1: name of the first object from the first thread
- c10: name of the 10th object from the third thread

4) A JSON file named "item" is created alongside the program, and each Thread saves its objects inside it. The structure of the JSON file will ultimately be as follows (the order of objects in the file is not important):

```json
[{_id:1, _name: a-1}, {_id:2, _name: a-2}, {_id:1, _name: b-1}, {_id:2, _name: b-2}, ...]
```

**Part Two:**
If the user enters a file name as input:

1) The program receives the user's input, which includes the file name/address (which is a JSON file - the format of the file is the same as the file created in part one), and based on the number of items in the file, creates a number of Threads (one Thread for every 1000 items).

2) Each Thread reads 1000 items from the file, and for each item, creates and initializes an object of type Item class (which was explained in part one) and inserts this object into a global list named `items`.
## Features

- **Two-part architecture**: Item generation (Part One) and JSON file processing (Part Two)
- **Object-oriented design** with clean separation of concerns
- **Multi-threaded processing** for optimal performance using C++17
- **Thread-safe operations** using mutex synchronization
- **JSON serialization and deserialization** using nlohmann/json library
- **Configurable batch processing** (1000 items per thread)
- **Input validation** for both numeric and file inputs
- **CMake build system** for cross-platform compilation

## Requirements

### Dependencies

- C++17 or higher
- [nlohmann/json](https://github.com/nlohmann/json) library (v3.11.3+)
- POSIX threads support

### Compiler

- GCC 7.0+ with C++17 support
- Clang 5.0+ with C++17 support
- MSVC 2017+ on Windows

## Installation

### Prerequisites

Install the nlohmann/json library:

**Ubuntu/Debian:**
```bash
sudo apt-get install nlohmann-json3-dev
```

**macOS (Homebrew):**
```bash
brew install nlohmann-json
```

**Using vcpkg:**
```bash
vcpkg install nlohmann-json
```

### Build Instructions

```bash
# Create and navigate to build directory
mkdir build && cd build

# Configure and build with CMake
cmake ..
cmake --build .

# Run the executable
./ThreadPool
```

## Usage

### Part One: Item Generation

Generate items across multiple threads:

```bash
./ThreadPool
Enter a number (between 1000 and 100000): 50000
```

The program will:
1. Calculate the number of threads needed (1 thread per 1,000 items)
2. Create and start worker threads
3. Each thread generates 1,000 items with unique identifiers
4. Write all items to `item.json` in a thread-safe manner
5. Output the generated JSON file

**Output Format (item.json):**
```json
[
  {"_id": 1, "_name": "thread-0-1"},
  {"_id": 2, "_name": "thread-0-2"},
  {"_id": 1, "_name": "thread-1-1"},
  {"_id": 2, "_name": "thread-1-2"},
  ...
]
```

Where:
- `_id`: Item identifier (1-1000 per thread)
- `_name`: Item name in format `thread-{thread_id}-{item_id}`

### Part Two: JSON File Processing

Process an existing JSON file in parallel:

```bash
./ThreadPool
[Enter number input to skip to Part Two]
[OR provide JSON file path for Part Two processing]
```

The application:
1. Reads items from a JSON file
2. Distributes items across threads (1000 items per thread)
3. Processes items in parallel using `ItemProcessorPartTwo`
4. Stores results in thread-safe `ItemRepositoryPartTwo`
5. Displays all processed items

## Architecture

### Core Classes

#### Part One (Item Generation)

- **`ItemPartOne`**: Represents an individual item with id and name properties

- **`ItemGenerator`**: Static class for generating item batches with unique identifiers based on thread identifier

- **`JsonWriterPartOne`**: Handles thread-safe JSON writing operations using mutex protection to prevent concurrent modification issues

- **`ThreadWorkerPartOne`**: Executes item generation and writing for a specific thread

- **`ItemProcessorPartOne`**: Orchestrates the complete multi-threaded processing pipeline, manages thread creation and synchronization

- **`InputValidatorPartOne`**: Validates user input against configurable minimum and maximum values

- **`ApplicationPartOne`**: Main application controller for Part One

#### Part Two (File Processing)

- **`ItemPartTwo`**: Represents an item read from the JSON file

- **`JsonFileReaderPartTwo`**: Reads and parses JSON files, handles file I/O operations

- **`ItemRepositoryPartTwo`**: Thread-safe storage for processed items using mutex protection

- **`ItemProcessorPartTwo`**: Processes item batches in parallel, handles range-based item processing

- **`ThreadManagerPartTwo`**: Manages parallel processing and thread creation for Part Two

- **`FileProcessorApplicationPartTwo`**: Main application controller for Part Two

### Threading Model

Both parts use efficient threading models:
- **Part One**: Thread-per-batch design (1 thread per 1,000 items)
- **Part Two**: Distributes file items across parallel processors
- **Mutex-protected resources**: All writes to shared data structures are protected
- **Thread synchronization**: Uses `std::thread::join()` to wait for all workers to complete before proceeding
- **Lock duration**: Mutex is held only during critical sections to minimize contention

## Performance Characteristics

- **Scalable**: Tested with up to 100 threads (100,000 items)
- **Memory efficient**: Uses local item vectors per thread to minimize lock hold time
- **Minimal contention**: Mutex is held only during the brief JSON write operation

### Testing with Different Loads

```bash
# Minimal load (1 thread)
./ThreadPool
Enter a number: 1000

# Medium load (10 threads)
./ThreadPool
Enter a number: 10000

# Maximum load (100 threads)
./ThreadPool
Enter a number: 100000
```

## Project Structure

```
├── main.cpp              # Main entry point and core logic
├── inputNumber.h         # Header for Part One classes
├── inputNumber.cpp       # Implementation for Part One
├── inputFile.h           # Header for Part Two classes
├── inputFile.cpp         # Implementation for Part Two
├── CMakeLists.txt        # CMake build configuration
├── build/                # Build artifacts (generated)
└── Readme.md             # This file
```

## Error Handling

- **Input validation**: Rejects inputs outside the 1,000-100,000 range
- **Thread safety**: Mutex protection prevents data corruption during concurrent access
- **File I/O**: Proper file stream handling and closure

## Building with Different Compilers

**GCC:**
```bash
g++ -std=c++17 -pthread main.cpp inputNumber.cpp inputFile.cpp -o ThreadPool
```

**Clang:**
```bash
clang++ -std=c++17 -pthread main.cpp inputNumber.cpp inputFile.cpp -o ThreadPool
```

## License

This project is provided as-is for educational and commercial use.

## Author

Mohammad Javad Abbasi

## Acknowledgments

- [nlohmann/json](https://github.com/nlohmann/json) for excellent JSON handling in C++
- C++ Standard Library for threading support