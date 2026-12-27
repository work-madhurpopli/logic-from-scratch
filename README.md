# Digital logic from scratch in C++

A simulation of digital circuits, built up in layers starting from a NAND gate.

## What's inside `logic.cpp`

- **Gates:** NAND, AND, OR, NOT, XOR, NOR
- **Arithmetic:** half and full adders, ripple-carry adder, adder/subtractor, carry-lookahead adder, BCD adder, shift-add and Booth multipliers
- **Combinational blocks:** decoders, multiplexers, demultiplexers
- **Sequential blocks:** SR, D and JK latches, D, JK and T flip-flops, parallel-load register
- **4-bit ALU:** ADD, SUB, AND, OR, XOR, SLL, SRL, SRA, SLT, SLTU (the RV32I register operations), with Zero, Negative, Carry and Overflow flags
- **Register file:** 32 registers of 32 bits, with `x0` always 0

## Run it

Needs g++ with C++17, on Linux or macOS.

```
g++ -std=c++17 logic.cpp -o logic
./logic
```

This runs the register file test. The ALU test is in the comment inside `runALU`: paste it into `main()` to run it.

## Limits

- This is a software simulation, not Verilog or RTL.
- Some blocks are behavioral models rather than gate-level, including the SR latches, `N1MUX` and `Decoder5to32`.
- The ALU is 4 bits wide, and this is not a complete CPU.
