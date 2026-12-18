# Ring Buffer Implementation in C - Ritika Mali

## Description
This project implements a Ring Buffer (Circular Buffer) in C using an array of 8 bytes. It follows the FIFO (First In, First Out) principle, where the first inserted byte is the first one to be read.

## Features
- Fixed buffer size of 8 bytes.
- Write and read operations.
- Circular indexing using bitwise AND.
- Buffer overflow detection.
- Buffer underflow detection.
- Reuse of available buffer locations.

## Project Structure

```text
RingBuffer/
├── ring_buffer.c
└── README.md
```

## Build Instructions

### Prerequisites
- GCC compiler
- Windows Command Prompt or PowerShell

### Compile

```bash
gcc ring_buffer.c -o ring_buffer.exe
```

### Run

Command Prompt:
```bash
ring_buffer.exe
```

PowerShell:
```powershell
.\ring_buffer.exe
```

## Test Scenarios
1. Initialize the ring buffer.
2. Write 8 bytes into the buffer.
3. Attempt to write an extra byte to test buffer overflow.
4. Read 3 bytes from the buffer.
5. Write 3 new bytes into the available locations.
6. Read all remaining bytes.
7. Attempt to read from an empty buffer to test underflow.

## Conclusion
This project demonstrates circular buffer implementation, FIFO data handling, circular indexing, and overflow/underflow management using C programming.