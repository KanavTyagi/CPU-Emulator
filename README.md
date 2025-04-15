# 🧠 XM23 CPU Emulator

A fully functional emulator for the XM23 machine architecture written in C, implementing key architectural components including instruction fetch-decode-execute, memory hierarchy with cache, and interrupt handling with programmable interrupt controller (PIC).

## 🔧 Features

### 🌀 Core Execution Pipeline
- **Instruction Fetch, Decode, and Execute**: Implements the classic pipeline for the XM23 architecture.
- **Instruction Set**: Supports arithmetic, logic, branching, memory access, and control operations.

### 🧮 Cache Architecture
- **Direct-Mapped and N-Way Associative Cache**: Selectable cache modes with configurable line/block size.
- **Write Policies**:
  - **Write-Through**: Immediate memory update on write.
  - **Write-Back**: Delayed write to memory for better performance.
- **LRU Replacement Policy**: Implemented for associative cache to manage evictions efficiently.

### ⚡ Interrupt and Exception Handling
- **Interrupt Service Routines (ISRs)**: Handles timer, I/O, and software exceptions.
- **Programmable Interrupt Controller (PIC)**:
  - Prioritizes and masks device interrupts.
  - Supports vectored interrupt mechanism.
  - Tail chaining and nested interrupt support.

### 📦 Memory and Bus
- **Little Endian Memory Access**: Accurate emulation of XM23 memory conventions.
- **Memory-Mapped I/O**: Peripheral device simulation and interaction.
- **Exception Stack Frame**: Stores CPU state on fault or interrupt.

