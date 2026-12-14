# Final-Project-II-MiniMIPS-Simulator


# MiniMIPS Simulator

## 1. Project Overview

MiniMIPS is a simplified MIPS assembly simulator written in C++17.

The purpose of this project is to demonstrate how a CPU executes assembly instructions using registers, a program counter, arithmetic operations, and conditional branching.

The simulator reads MIPS assembly files, executes instructions, displays the execution process, and prints the final register values.

## 2. Features

- 32 general-purpose MIPS registers
- 32-bit integer operations
- Program Counter (PC)
- Instruction parsing
- Arithmetic operations
- Conditional branching
- Unconditional jumps
- Label resolution
- Loop execution
- Instruction execution tracing
- Final register display
- Basic error handling

## 3. Supported Instructions

| Instruction | Description |
|-------------|-------------|
| li | Load an immediate value (pseudo-instruction) |
| add | Add two registers |
| addi | Add an immediate value |
| sub | Subtract two registers |
| slt | Set on less than |
| beq | Branch if equal |
| bne | Branch if not equal |
| j | Unconditional jump |

## 4. System Design

The simulator consists of the following components:

- Register File: Stores 32 general-purpose registers.
- Program Counter: Tracks the current instruction index.
- Instruction Memory: Stores assembly instructions.
- Parser: Reads instructions, operands, and labels.
- ALU: Performs arithmetic and comparison operations.
- Control Unit: Handles branches and jumps.

The simulator follows a simplified Fetch-Decode-Execute cycle.

## 5. Requirements

- C++17 compatible compiler
- Clang++ or G++
- Terminal or Command Prompt

MARS is not required to run this project.

## 6. Compilation

Open a terminal in the project directory.

Compile the simulator:

```bash
clang++ -std=c++17 mini_mips.cpp -o simulator
```

Alternatively, use G++:

```bash
g++ -std=c++17 mini_mips.cpp -o simulator
```

## 7. How to Run

Run an assembly program using:

```bash
./simulator examples/sum.asm
```

Run the second example:

```bash
./simulator examples/compare.asm
```

The simulator displays executed instructions and final register values.

## 8. Demo Examples

### Example 1: Sum of Numbers from 1 to 10

Input:

```asm
li $t0, 1
li $t1, 0
li $t2, 11

loop:
    add $t1, $t1, $t0
    addi $t0, $t0, 1
    bne $t0, $t2, loop
```

Expected Result:

```text
$t0 = 11
$t1 = 55
$t2 = 11
```

This example demonstrates arithmetic operations,
conditional branching, and loops.

### Example 2: Absolute Difference

Input:

```asm
li $t0, 30
li $t1, 57

slt $t2, $t0, $t1
beq $t2, $zero, greater

sub $t3, $t1, $t0
j done

greater:
    sub $t3, $t0, $t1

done:
    add $t4, $t3, $zero
```

Expected Result:

```text
$t2 = 1
$t3 = 27
$t4 = 27
```

This example demonstrates comparison operations,
conditional branches, and unconditional jumps.

## 9. Testing

The testing plan covers normal cases and edge cases.

| Test | Description | Expected Result | Status |
|------|-------------|-----------------|--------|
| 01 | Load immediate | 10 | Pending |
| 02 | Addition | 30 | Pending |
| 03 | Subtraction | 10 | Pending |
| 04 | Add immediate | 15 | Pending |
| 05 | Set on less than | 1 | Pending |
| 06 | Branch if equal | Correct branch | Pending |
| 07 | Branch if not equal | Correct branch | Pending |
| 08 | Unconditional jump | Correct jump | Pending |
| 09 | Zero register protection | 0 | Pending |
| 10 | Negative arithmetic | -5 | Pending |
| 11 | Invalid instruction | Error message | Pending |
| 12 | Invalid register | Error message | Pending |

Detailed inputs, expected results, actual results,
and test status will be recorded in:

[Detailed Test Results](tests/test_results.md)

## 10. Project Structure

```text
MiniMIPS-Simulator/
├── mini_mips.cpp
├── README.md
├── .gitignore
├── examples/
│   ├── sum.asm
│   └── compare.asm
└── tests/
    └── test_results.md
```

## 11. Limitations

- Supports only a subset of MIPS instructions.
- Does not support binary machine code decoding.
- Does not support data memory instructions.
- Does not support system calls.
- Does not implement branch delay slots.
- Uses instruction indices instead of byte addresses.
- Does not simulate CPU pipelining.

## 12. Future Improvements

- Add data memory.
- Support lw and sw instructions.
- Support more MIPS instructions.
- Implement binary machine code decoding.
- Add an interactive debugging interface.

## 13. Acknowledgments

- Computer Architecture course materials.
- MIPS assembly language concepts.
- OpenAI ChatGPT for development assistance,
  code explanations, and documentation support.

## 14. Author

Houlin Yang

Computer Architecture Final Project
