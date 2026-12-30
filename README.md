# logAnalyzer

A command-line log analyzer written in C++23.

Each log line has this format:
"timestamp|level|message"

## What it does
It reads a log file and creates seven .txt reports:

- All parsed entries
- Number of entries per level
- Entries whose message matches "Database"
- ERROR entries only
- All entries sorted by severity
- Repeated messages
- Errors per hour

## How to build
Requires CMake 3.20 or later and a C++23 compiler.
    ```
    cmake -B build
    cmake --build build
    ```
## How to run
./build/logAnalyzer <input_file> <output_directory>

## Tests
Tests are disabled by default. To build and run them:
```
cmake -B build-DLOGANALYZER_BUILD_TESTS=ON
cmake --build build
ctest --test-dir build
```
CMake downloads GoogleTest, so this step needs Git and an internet connection
    
