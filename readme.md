# Yeti Project

## Yeti VM

> "Yeti" is a mythical creature. YetiVM is a virtual machine designed to emulate a fictional processor that resembles a real one :)

YetiVM is an embeddable RISC-V 32bit virtual machine (VM-as-library)

### Main usage cases
- embedding in other projects for simulating RISC-V MCU (SimulIDE for example)
- RISC-V assembly education
- using RISC-V ISA as bytecode(you can use C++ as scripting language, for example)

### Main features
- RV32IM support
- riscv-arch-test integration

#### Supported instruction sets:

 * RV32I - load/store data, basic math, jumps and branches
 * RV32M - integer multiplication/division
 * Zfencei - stub
 * Zicsr - opcode handlers is implemented, but basic_vm trows at any access


### Additional features
- You can replace vm::basic_vm with your own implementation (basic_vm is just a example)
- memory_block interface allows to implement custom MMIO devices (see Yeti_runner for example)
- Zicsr handlers - your can implement own CSR logic
- Zifence handler included

### Customisation points

 * opcode handlers
 * memory access handlers
 * code loaders
 * system calls

### Supported formats

 * binary (`objcopy -O binary`)
 * intel hex (`objcopy -O ihex`)

## Ideas

- run EmBox inside
- run Linux inside
- integrate into SimulIDE

## Changelog

### release/v0.0.7
#### Changes

* fix critical issues
* disable test targets by default
* prepare for refactoring

### release/v0.0.6

Freeze current interface 

#### Changes

* set `YETI_ENABLE_ARCH_TESTS` to `OFF` by default

### release/v0.0.5

#### Changes

 * API changes
 * Implement logic and tests for CSR instructions

#### TODO

 * add concrete CSR handlers
 * add events for execution cycle (PRE/POST)

### release/v0.0.4

At this moment VM can execute `riscv-non-isa/riscv-arch-test` subsets:
 * `rv32i_m/I`
 * `rv32i_m/M`
 * `rv32i_m/privilege`(pass `ecall/ebreack`, throws exception on misaligned access)

#### Changes

 * add integration for [RISC-V Architecture Test](tests/arch-tests/readme.md)
 * fix IntMath handlers

### release/v0.0.3

#### Changes

 * implement tests for RV32I
 * add vm::bit_utils
 * add instruction encoder
 * CMake: add install targets for libraries

### release/v0.0.2

#### Changes

 * fix offset calculation in `load`/`store`
 * fix `div`/`rem` instructions: handle division by zero / overflows
 * add scripts for building RISC-V executables

### release/v0.0.1
