# 🧠 XM23 CPU Emulator

A complete emulator for the **XM23**, a 16-bit RISC-style teaching architecture, written from scratch in C (about 4,800 lines) for Dalhousie's Computer Architecture course (Winter 2025).

It loads a program from a Motorola S-record file into a simulated 64 KiB memory and runs it through a **fetch → decode → execute** cycle. The emulator covers the full XM23 instruction set, **conditional execution (CEX)**, **memory-mapped I/O devices**, **priority-based interrupts and faults**, and a **configurable cache simulator**. An interactive debugger lets you step, set breakpoints and inspect the machine.

---

## ✨ Features

### ⚙️ CPU core
- **Fetch / decode / execute** loop. All memory traffic goes through a bus modeled on **MAR/MBR** registers, with word and byte access in little-endian order.
- **Register file** with R0–R7 (R5 = LR, R6 = SP, R7 = PC) and the XM23 constant table
- **PSW** with N, Z, C and V flags, plus current and previous priority fields
- Complete **S-record loader** (`S0`/`S1`/`S9`) with checksum validation

### 📜 Instruction set
| Group | Instructions |
|---|---|
| Branch | `BL`, `BEQ/BZ`, `BNE/BNZ`, `BC/BHS`, `BNC/BLO`, `BN`, `BGE`, `BLT`, `BRA`. Offsets are sign-extended, and the branch conditions are a table of function pointers. |
| Arithmetic / logic | `ADD`, `ADDC`, `SUB`, `SUBC`, `DADD`, `CMP`, `XOR`, `AND`, `OR`, `BIT`, `BIC`, `BIS`, each in register or constant form and word or byte size |
| Register ops | `MOV`, `SWAP`, `SRA`, `RRC`, `COMP`, `SWPB`, `SXT` |
| Moves | `MOVL`, `MOVLZ`, `MOVLS`, `MOVH` |
| Memory | `LD` / `ST` with pre/post increment and decrement, and `LDR` / `STR` with a relative offset |
| Control | `CEX` (conditional execution over 16 condition codes), `SETCC` / `CLRCC`, `SETPRI`, `SVC` |

### ⚡ Interrupts, faults & devices
- **Memory-mapped I/O** for three devices: a **timer**, a **keyboard** and a **screen**. Each has a control/status register (IE, IO, DBA, OF, ENA bits) and a data register.
- **Interrupt vector table** at `0xFFC0`. On entry, the CPU state (PC, LR, PSW, CEX state) is pushed to the stack, then restored on return.
- **Priority interrupt controller.** It picks the highest-priority pending device above the current priority, supports **nested interrupts**, and **tail-chains** pending interrupts on ISR return.
- **Fault handling** for illegal instructions, illegal addresses, priority faults and **double faults**
- `SVC` software traps into the vector table

### 🗃️ Cache simulator
- **16-line cache** with two mapping modes: **direct-mapped**, or **fully associative with LRU replacement**
- **Write-through** or **write-back** policy, with dirty-bit tracking and write-back on eviction
- Hit/miss counters and **hit-ratio** reporting
- Mapping mode and write policy can be switched at runtime from the menu

> In this final version, the CPU's memory path calls the bus directly, and the `cache_bus` calls are commented out. The cache is a standalone module that you configure and inspect from the menu.

### 🐞 Debugger
```
===== MENU =====
0. Exit                       B. Set breakpoint
1. Run CPU                    R. Update a register
2. Input custom instruction   L. Load a new file
3. Display memory             C. View cache
4. Change program counter     U. Change cache mode / policy
5. Print registers            d. Show device ports
6. Print PSW                  v. Show interrupt vector table
```
- Run until a **breakpoint**, or stop a running program with **Ctrl+C** (`SIGINT` handler)
- Type in a raw 16-bit opcode to test the decoder
- Edit registers, change the PC, and dump memory as bytes or words

---

## 🗂️ Code Layout

| File | Responsibility |
|---|---|
| `Main.c` | Entry point. Loads the S-record file and initializes devices, the PSW and the cache |
| `file_operation.c`, `Reading_Srecords.c` | File I/O, S-record parsing and checksums |
| `Fetch.C` | Bus, fetch, decode dispatch and the main menu |
| `Branch_Instruction.c` | `BL` and the conditional branches |
| `ALU_instruction.c` | Arithmetic, logic, bit and register-op instructions |
| `Register_Init_function.c` | Register file, PSW, moves, loads and stores |
| `end_instrct.c` | `CEX`, `SETCC`/`CLRCC`, `SETPRI`, `SVC` |
| `device.c` | Timer, keyboard and screen emulation, and the interrupt controller with tail-chaining |
| `inturupts.c`, `exception.c` | Interrupt entry and return, the vector table, and faults |
| `cache.c`, `cache_main.c` | Cache mapping, LRU, write policies and statistics |
| `suplementry_function.c` | Run loop, breakpoints, Ctrl+C handling and register editing |
| `*.xme` | Sample XM23 programs: a load test, a checksum, a polled keyboard, and a clock with screen interrupts |

---

## 🔧 Build & Run

The project is a **Visual Studio** solution for Windows (it uses `conio.h` for keyboard polling).

1. Open `Lab 2 - Computer Architecture.sln` in Visual Studio and build it
2. Run it with an XM23 S-record file, for example one of the included samples:
   ```
   "Lab 2 - Computer Architecture.exe" clkscr.xme
   ```
   You can also drag and drop the file onto the `.exe`, or run it with no arguments and type the filename.
3. Use the menu to run, step, set breakpoints and inspect the machine

---

## 🧠 What I Learned

- How a CPU's datapath and control fit together, from the bus and registers to the decoder and status flags
- How interrupts actually work: vector tables, stacking CPU state, priority levels, nesting and tail-chaining
- Memory-mapped device registers and status bits, the same pattern used on real MCUs like STM32 and TI parts
- Cache design trade-offs: direct-mapped vs. associative mapping, LRU, and write-through vs. write-back
- Growing a C codebase over a full term, through 50+ commits, while keeping modules and headers clean

---

*Kanav Tyagi · Computer Engineering, Dalhousie University*
