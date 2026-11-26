# SysPulse

A lightweight Linux system monitor written in C, built from the ground up using native system interfaces.

## Overview

SysPulse is a systems programming project focused on collecting, processing, and displaying Linux system metrics.

The project aims to provide a modular C API for accessing system information, alongside a lightweight terminal interface.

Its primary purpose is to explore low-level programming, operating system internals, and software architecture.

## Features

### Implemented

- System uptime
- System task count
- Total and free RAM
- Total and free swap memory

### Roadmap — Version 1.0

- [ ] Modular system monitoring API
- [ ] Real-time system monitoring
- [ ] CPU information and utilization
- [ ] Memory utilization
- [ ] Disk usage
- [ ] System and kernel information
- [ ] Load average
- [ ] Terminal dashboard
- [ ] Error handling

## Technologies

- C
- Linux
- GNU C Library (glibc)
- Linux system calls
- Proc filesystem (procfs)
- ANSI escape sequences

## Project Goals

- Understand how user-space applications interact with the Linux kernel.
- Explore native Linux system interfaces.
- Develop a modular and reusable C API.
- Understand system resource utilization.
- Improve low-level programming and software design skills.

## Planned Architecture

The project is designed around three independent components:

- **Core API:** System information collection and processing.
- **Terminal interface:** Visualization of system metrics.
- **Application:** Execution flow and periodic updates.

## Requirements

- Linux
- GCC or another compatible C compiler

## Build and run

From the project root:

```sh
mkdir -p build
cc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Iinclude src/main.c src/monitor.c src/terminal.c -o build/syspulse
./build/syspulse
```

The program prints one snapshot of system, runtime, memory, disk, and IPv4
network information, then exits. Unavailable measurements appear as `N/A`.
Disk information refers to the filesystem containing the executable.

## Project Status

Currently under active development.

The first version focuses on establishing the core monitoring API and a functional terminal interface before introducing more advanced features.
