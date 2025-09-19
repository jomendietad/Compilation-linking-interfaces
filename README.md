# Closed-Loop Controller

This project implements a simple closed-loop controller in C. It reads from a simulated sensor and controls an LED and a buzzer based on a threshold.

## Build Instructions

To build the controller, you can use the provided Makefile.

### 64-bit Build
```bash
make ctl64
```

### 32-bit Build
To build the 32-bit version, you may need to install cross-compiling tools. For Debian-based systems (like Ubuntu), you can do this with:
```bash
sudo apt-get install gcc-multilib
```
Then, you can build the 32-bit version with:
```bash
make ctl32
```

### Clean
To clean the build files:
```bash
make clean
```

## Execution Logs
To run the controller:
```bash
./ctl64
```
The output will be a CSV stream of timestamps, sensor values, and actuator states.

## Binary Inspection
You can inspect the generated binaries using `file` and `readelf`.

### `file`
```bash
file ctl64
file ctl32
```

### `readelf`
To inspect the ELF header:
```bash
readelf -h ctl64
readelf -h ctl32
```

## Reflection

### Compile vs. Link Errors
* **Compilation errors** happen when the compiler is translating a single source file and finds a syntax error, a type mismatch, or an undeclared variable. These are usually confined to a single `.c` file.
* **Linking errors** occur after all source files have been successfully compiled into object files. The linker's job is to combine these object files and resolve references between them. A linking error happens if the linker can't find the definition for a function or variable that was declared (e.g., with `extern`) but not defined in any of the object files.

### Wrappers and Interfaces
This project uses an **actuator interface** to demonstrate polymorphism in C. The `actuator_t` struct defines a common interface (a set of function pointers) for different types of actuators. The `led_actuator.c` and `buzzer_actuator.c` files provide concrete implementations for this interface. This approach allows the main controller logic in `ctl.c` to work with any actuator that conforms to the `actuator_t` interface, without needing to know the specific details of each actuator. This makes the system more modular and extensible.
