# Binary Data Inspector

A modular command-line tool written in **C** for inspecting and analyzing primitive data types, binary representations, memory layouts, and string contents.

Binary Data Inspector provides a practical way to understand how data is represented and stored in computer memory. It displays values in multiple formats, including decimal, hexadecimal, binary, and raw memory bytes.

---

## Table of Contents

- [Overview](#overview)
- [Features](#features)
- [Supported Data Types](#supported-data-types)
- [Project Structure](#project-structure)
- [Technologies](#technologies)
- [Requirements](#requirements)
- [Build Instructions](#build-instructions)
- [Usage](#usage)
- [Example Output](#example-output)
- [Technical Details](#technical-details)
- [Architecture](#architecture)
- [Limitations](#limitations)
- [Future Improvements](#future-improvements)
- [Author](#author)

---

## Overview

Binary Data Inspector is a C-based command-line application designed to inspect primitive data types and visualize their low-level representations.

The project focuses on connecting high-level C data types with their underlying memory representation.

For example, when inspecting an integer, the application displays:

- Decimal representation.
- Hexadecimal representation.
- Binary representation.
- Memory bytes.
- Data type information.
- Size and signedness.

It also provides floating-point inspection using IEEE 754 representation, character-by-character string analysis, endianness detection, and raw memory visualization.

---

## Features

### 1. Integer Inspector

Analyzes integer values and displays:

- Decimal representation.
- Hexadecimal representation.
- Binary representation.
- Raw memory bytes.
- Data type name.
- Memory size.
- Signedness.

Supports signed and unsigned integer types.

### 2. Floating-Point Inspector

Analyzes `float` and `double` values and displays:

- Decimal representation.
- Hexadecimal representation.
- Binary representation.
- IEEE 754 fields:
  - Sign bit.
  - Exponent.
  - Fraction (Mantissa).
- Raw memory bytes.
- Data type size.

### 3. String Inspector

Analyzes strings byte by byte and displays:

- Original string.
- String length.
- Storage size.
- Character information.
- ASCII values.
- Hexadecimal representation of each character.
- Binary representation of each character.
- Raw memory bytes, including the null terminator.

### 4. Type Information

Provides information about supported data types:

- Type name.
- Size in bytes.
- Signedness.
- Minimum representable value.
- Maximum representable value.

### 5. Endianness Detector

Detects the system's byte order and identifies whether the system uses:

- Little Endian.
- Big Endian.
- Unknown Endianness.

### 6. Memory Viewer

Displays raw memory contents in a hexadecimal dump format.

Features include:

- Memory offsets.
- Hexadecimal byte representation.
- ASCII representation.
- 16 bytes per row.

### 7. Input Validation

The input handler provides:

- Numeric input parsing.
- Range validation.
- Invalid input handling.
- Automatic re-prompting.
- String input handling.

---

## Supported Data Types

| Category | Supported Types |
|---|---|
| Character | `char` |
| Signed Integer | `signed char`, `short`, `int`, `long`, `long long` |
| Unsigned Integer | `unsigned char`, `unsigned short`, `unsigned int`, `unsigned long`, `unsigned long long` |
| Floating Point | `float`, `double` |

---

## Project Structure

```text
BinaryDataInspector/
│
├── main.c
│
├── data_types.h
├── inspection_results.h
│
├── input_handler.c
├── input_handler.h
│
├── output_formatter.c
├── output_formatter.h
│
├── type_inspector.c
├── type_inspector.h
│
├── integer_inspector.c
├── integer_inspector.h
│
├── float_inspector.c
├── float_inspector.h
│
├── string_inspector.c
├── string_inspector.h
│
├── endian_detector.c
├── endian_detector.h
│
├── memory_viewer.c
├── memory_viewer.h
│
├── binary_utils.c
├── binary_utils.h
│
├── build/
│
├── .gitignore
│
└── README.md
```

### Module Responsibilities

| Module | Responsibility |
|---|---|
| `main.c` | Application entry point and module coordination |
| `data_types.h` | Shared data type definitions and enums |
| `inspection_results.h` | Structures used to store inspection results |
| `input_handler` | User input and validation |
| `output_formatter` | Formatting and displaying inspection results |
| `type_inspector` | Type sizes, signedness, and numeric limits |
| `integer_inspector` | Integer representation analysis |
| `float_inspector` | Floating-point and IEEE 754 analysis |
| `string_inspector` | String and character analysis |
| `endian_detector` | System endianness detection |
| `memory_viewer` | Raw memory visualization |
| `binary_utils` | Binary, hexadecimal, and bit manipulation utilities |

---

## Technologies

- **Programming Language:** C
- **C Standard:** C17
- **Compiler:** Microsoft C/C++ Compiler (MSVC)
- **IDE:** Visual Studio Community
- **Platform:** Windows

### C Concepts Applied

- Primitive data types.
- Signed and unsigned integers.
- Integer representation.
- Binary and hexadecimal conversions.
- Bitwise operations.
- Pointers.
- Pointer arithmetic.
- Structures and unions.
- Dynamic memory allocation.
- `memcpy()` and memory representation.
- String handling.
- Input validation.
- Modular programming.
- IEEE 754 floating-point representation.
- Endianness.

---

## Requirements

Before building the project, make sure you have:

1. Windows operating system.
2. Visual Studio Community.
3. Desktop development with C++ workload installed.
4. MSVC compiler available through the Developer Command Prompt.

---

## Build Instructions

### 1. Clone the Repository

```bash
git clone https://github.com/HaiderMohammed7/BinaryDataInspector.git
```

### 2. Navigate to the Project Directory

```bash
cd BinaryDataInspector
```

### 3. Open Developer Command Prompt

Use the Visual Studio Developer Command Prompt to ensure that the MSVC compiler (`cl`) is available.

### 4. Create the Build Directory

```bat
mkdir build
```

If the directory already exists, this step can be skipped.

### 5. Compile the Project

```bat
cl /std:c17 /W4 /TC main.c input_handler.c output_formatter.c type_inspector.c integer_inspector.c float_inspector.c string_inspector.c endian_detector.c memory_viewer.c binary_utils.c /Fe:build/BinaryDataInspector.exe
```

### 6. Run the Application

```bat
build\BinaryDataInspector.exe
```

---

## Usage

After launching the application, the main menu appears:

```text
========================================
       BINARY DATA INSPECTOR
========================================

1. Integer Inspector
2. Floating-Point Inspector
3. String Inspector
4. Type Information
5. Endianness Detector
6. Memory Viewer

0. Exit

Select an option:
```

Select an option by entering its corresponding number.

### Example: Integer Inspection

Select:

```text
1. Integer Inspector
```

Choose a data type and enter a value.

For example:

```text
Select type (1-13): 6
Enter value: -250
```

The application analyzes the integer and displays its different representations.

### Example: String Inspection

Select:

```text
3. String Inspector
```

Enter a string:

```text
Enter string: Hello
```

The application analyzes the string and displays information about each character.

---

## Example Output

The following examples illustrate the expected output format.

### Integer Inspection

```text
========================================
          INTEGER INSPECTION
========================================
Type       : int
Size       : 4 bytes
Signedness : Signed
Decimal    : -250
Hexadecimal: 0xFFFFFF06
Binary     : 11111111111111111111111100000110

Memory Bytes:
06 FF FF FF
========================================
```

*Example assumes a little-endian system with a 32-bit `int`.*

### Floating-Point Inspection

```text
========================================
           FLOAT INSPECTION
========================================
Type       : float
Size       : 4 bytes
Decimal    : 3.14
Hexadecimal: 0x4048F5C3
Binary     : [32-bit representation]

IEEE 754 REPRESENTATION
----------------------------------------
Sign Bit   : 0
Exponent   : [8 bits]
Fraction   : [23 bits]
========================================
```

*The exact decimal formatting depends on the floating-point formatting used by the implementation.*

### String Inspection

```text
========================================
           STRING INSPECTION
========================================
String      : "Hello"
Length      : 5 characters/bytes
Storage Size: 6 bytes

Character Information:
----------------------------------------
Character  ASCII      Hex        Binary
H          72         0x48       01001000
e          101        0x65       01100101
l          108        0x6C       01101100
l          108        0x6C       01101100
o          111        0x6F       01101111
========================================
```

---

## Technical Details

### Integer Representation

Integer values are inspected using their raw memory representation.

The application supports both signed and unsigned integer types and converts their values into binary and hexadecimal formats.

### Floating-Point Representation

The floating-point inspector extracts the fields of IEEE 754 representations:

```text
+------+------------------+----------------------+
| Sign | Exponent         | Fraction             |
+------+------------------+----------------------+
```

For standard IEEE 754 formats:

| Format | Sign | Exponent | Fraction | Total |
|---|---:|---:|---:|---:|
| Single Precision (`float`) | 1 bit | 8 bits | 23 bits | 32 bits |
| Double Precision (`double`) | 1 bit | 11 bits | 52 bits | 64 bits |

### Memory Representation

The application uses byte-level inspection to display how values are stored in memory.

The `memcpy()` function is used when reading typed values into local variables or extracting their bit representations, avoiding direct type-punning through incompatible pointers.

### Endianness

Endianness determines the order in which bytes are stored in memory.

- Little Endian: Least significant byte first.
- Big Endian: Most significant byte first.

---

## Architecture

The application follows a modular design in which each module has a specific responsibility.

```text
                 +----------------------+
                 |        main.c        |
                 | Application Control  |
                 +----------+-----------+
                            |
             +--------------+--------------+
             |                             |
             v                             v
    +------------------+          +------------------+
    |  Input Handler   |          | Output Formatter |
    +--------+---------+          +--------^---------+
             |                             |
             v                             |
    +------------------+                   |
    | Inspection       |-------------------+
    | Modules          |
    +------------------+
       |      |      |
       v      v      v
    Integer  Float  String

    Additional Modules:
    - Type Inspector
    - Endian Detector
    - Memory Viewer
    - Binary Utilities
```

This separation makes the project easier to understand, maintain, test, and extend.

---

## Limitations

- The application currently targets Windows and MSVC.
- String inspection operates on bytes rather than Unicode code points.
- Floating-point field extraction is intended for systems using the expected IEEE 754 binary32 and binary64 representations.
- Memory output reflects the host system's actual memory layout and endianness.
- The application is currently a command-line tool.

---

## Future Improvements

Potential improvements include:

- Support for additional data representations.
- Custom memory inspection for user-defined structures.
- File binary analysis.
- More advanced memory visualization.
- Exporting inspection results to files.
- Cross-platform compiler support.
- Improved interactive terminal interface.

---

## Author

**Haider Mohammed**

Developed as a practical C programming project focused on low-level data representation, memory inspection, and foundational concepts used in Reverse Engineering.

---

## License

This project is available for educational and personal learning purposes. A formal license can be added when the repository is published.