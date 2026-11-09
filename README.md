# Vole Machine Simulator - FCAI OOP Project

A C++ desktop application that simulates the Vole Machine, a simplified computer architecture. It provides an interactive graphical interface for loading programs, executing instructions, monitoring CPU registers, inspecting memory, and viewing program output.

The project was developed as part of the Object-Oriented Programming course at the Faculty of Computers and Artificial Intelligence, Cairo University.

## Features

- **Graphical User Interface:** Interactive desktop interface built with Qt Widgets.
- **Program Loading:** Load programs from `.txt` files.
- **Manual Input:** Enter instructions directly through the input editor.
- **Instruction Execution:** Execute instructions one at a time using the Step feature.
- **Continuous Execution:** Run a loaded program until it halts or encounters an error.
- **CPU Monitoring:** View the current Program Counter (PC), Instruction Register (IR), and CPU status.
- **Register Viewer:** Inspect the values of all 16 CPU registers (`R0`–`RF`).
- **Memory Viewer:** Inspect the contents of the machine's 256 memory cells (`00`–`FF`).
- **Output Display:** View the program's output in the GUI.
- **Reset:** Reset the simulator to its initial state.

## About the Vole Machine

The Vole Machine is a simplified computer architecture used to understand fundamental computer organization and machine-level programming concepts.

The simulator models:

| Component | Description |
| Main Memory | 256 memory locations, addressed from 00 to FF. |
| Registers | 16 general-purpose registers, from R0 to RF. |
| Program Counter (PC) | Stores the address of the next instruction. |
| Instruction Register (IR) | Holds the currently executing instruction. |
| CPU | Fetches, decodes, and executes instructions. |
| Screen | Handles program output. |

Each instruction is represented using four hexadecimal digits. The Program Counter advances by two memory addresses for each instruction.

## Technologies Used

- **C++** – Core simulator implementation.
- **Qt Widgets** – Graphical user interface.
- **CMake / Qt build system** – Project configuration and compilation (depending on the provided project files).
- **Git & GitHub** – Version control and team collaboration.

## Requirements

Before building the project, make sure you have:

1. Git installed.
2. Qt installed with the Qt Widgets module.
3. A compatible C++ compiler.
4. A compatible build tool.

### Recommended Development Setup

- Qt 6
- Qt Creator
- MinGW or MSVC compiler compatible with your Qt installation
- C++ compiler supporting the C++ standard configured by the project
- CMake, if the repository uses `CMakeLists.txt`

**Important:** Use a compiler kit compatible with the Qt version you installed. For example, a MinGW-built Qt installation requires a compatible MinGW compiler.

## Installation and Setup

### 1. Clone the Repository

### 2. Open the Project

Open the project in Qt Creator.

- If the repository contains a .pro file, open that file.
- If it contains a CMakeLists.txt, open the CMake project.
- Select a compatible Qt kit and configure the project.

### 3. Build the Project

Select the desired build configuration:

- **Debug:** For development and debugging.
- **Release:** For the final executable.

Build the project using Qt Creator.

### 4. Run the Application

Run the project from Qt Creator, or execute the generated application from its build directory.

## How to Use

1. Launch the application.
2. Enter instructions in the input editor or load a program from a `.txt` file.
3. Use **LOAD** to load the program into the simulator.
4. Use **STEP** to execute one instruction at a time.
5. Use **RUN** to execute the program continuously.
6. Monitor the CPU information, registers, and memory as the program executes.
7. View the output in the output panel.
8. Use **RESET** to reset the machine before loading or executing another program.

## Running the Executable on Windows

A Release build can be distributed as a Windows executable.

To deploy the Qt dependencies, use Qt's windeployqt tool from the matching Qt command prompt:

windeployqt Vole-Machine.exe

The deployment tool copies the required Qt libraries and plugins into the application directory.

When sharing the application, distribute the entire deployed folder rather than the .exe alone.

## Project Structure

The project is organized into separate components to keep responsibilities clear.

| Component | Responsibility |
| CPU | Executes machine instructions and manages CPU state. |
| Simulator | Coordinates the CPU, memory, screen, and execution process. |
| MainMemory | Stores program instructions and data. |
| Registers | Stores CPU register values. |
| InstructionDecoder | Decodes machine instructions. |
| Screen | Handles program output. |
| Status | Represents the simulator's current state. |
| Widget | Implements the graphical interface. |
| Main | Initializes and launches the Qt application. |

*The exact filenames and directory structure may vary depending on the final repository version.*

## Error Handling

The simulator handles invalid operations and execution errors through exception handling and simulator status updates. The GUI displays relevant error information to help users identify problems.

## Team Project

Developed collaboratively by Computer Science students at Cairo University as part of the Object-Oriented Programming course.

## License

This project was developed for educational purposes. Unless a license file is added to the repository, all rights remain with the project contributors.
