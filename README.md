# 💻 Vole Machine Simulator
🏛️ Cairo University — Faculty of Computers and Artificial Intelligence

**Course:** CS213 — Object Oriented Programming  
**Academic Year:** 2026–2027  
**Instructor:** Dr. Mohamed El-Ramly

## 📌 Project Description

This project is a C++ desktop application that simulates the Vole Machine, a simplified computer architecture designed to demonstrate fundamental computer organization and machine-level programming concepts.

The application provides an interactive graphical user interface (GUI) developed using Qt Widgets, allowing users to load and enter machine instructions, execute programs, monitor CPU registers, inspect memory, and view program output.

## ✨ Features

- 💻 Interactive graphical user interface built with Qt Widgets.
- 📂 Load programs from `.txt` files.
- ⌨️ Enter machine instructions manually through the input editor.
- ▶️ Execute instructions one at a time using the STEP function.
- ⚡ Run programs continuously using the RUN function.
- 🧠 Monitor CPU information, including the Program Counter (PC), Instruction Register (IR), and execution status.
- 🔢 View and monitor all 16 CPU registers (`R0`–`RF`).
- 💾 Inspect the contents of all 256 memory locations (`00`–`FF`).
- 🖥️ Display program output through the simulated screen.
- 🔄 Reset the simulator to its initial state.
- ⚠️ Handle invalid operations and execution errors.

## 🧰 Technologies and Tools

| Tool | Version / Configuration |
|---|---|
| C++ | Standard configured for the project |
| Qt | Qt 6 |
| Qt Widgets | Graphical user interface |
| Qt Creator | IDE and build environment |
| MinGW / MSVC | Compatible C++ compiler |
| Git & GitHub | Version control and team collaboration |

## 🖥️ Vole Machine Architecture

The simulator models the main components of the Vole Machine:

| Component | Description |
|---|---|
| Main Memory | 256 memory locations, addressed from `00` to `FF`. |
| Registers | 16 general-purpose registers, from `R0` to `RF`. |
| Program Counter (PC) | Holds the address of the next instruction. |
| Instruction Register (IR) | Holds the currently executing instruction. |
| CPU | Fetches, decodes, and executes machine instructions. |
| Screen | Handles and displays program output. |

Each machine instruction consists of four hexadecimal digits, occupying two memory locations. The Program Counter advances by two addresses after each instruction.

## ⚙️ Requirements

Before building and running the application, make sure you have:

- Windows.
- Git.
- Qt 6 with the Qt Widgets module.
- Qt Creator or another compatible Qt build environment.
- MinGW or MSVC compiler compatible with your Qt installation.
- CMake, if the project uses a `CMakeLists.txt` file.

**Note:** Make sure the compiler kit matches the Qt installation. For example, a MinGW-based Qt installation requires a compatible MinGW compiler.

## 🚀 Installation and Setup

### 1. Clone the Repository

Open a terminal and run:

```bash
git clone https://github.com/Aisha-Hany-K/Vole-Machine-Simulator.git
cd Vole-Machine-Simulator
```

### 2. Configure the Development Environment

1. Install Qt 6 and Qt Creator.
2. Install a compatible compiler (MinGW or MSVC).
3. Make sure the Qt Widgets module is installed.
4. Open the cloned project in Qt Creator.
5. Select a compatible Qt kit and configure the project.

### 3. Build and Run

1. Open the project in Qt Creator.
2. Select the appropriate build configuration:
   - **Debug:** For development and debugging.
   - **Release:** For the final executable.
3. Build the project.
4. Run the application after successful compilation.

**Note:** If the project is distributed as a Windows executable, the required Qt libraries and plugins must be deployed alongside it. This can be done using Qt's `windeployqt` tool.

## 🖥️ How to Use

1. Launch the application.
2. Enter machine instructions in the input editor or load a program from a `.txt` file.
3. Click **LOAD** to load the program into the simulator.
4. Click **STEP** to execute one instruction at a time.
5. Click **RUN** to execute the program continuously.
6. Monitor the CPU information and register values.
7. Inspect memory changes through the memory viewer.
8. View the program's output in the output panel.
9. Use **RESET** to reset the simulator.

## 👥 Team Members and Work Division

The project was developed collaboratively, with team members contributing to the simulator's core components, CPU operations, memory management, and graphical user interface.

- **Zeyad Mohamed Saeed:** ALU.h, ALU.cpp, Types.h, CPU.h, CPU.cpp, Instructions.h, Instructions.cpp,
- **Ahmed Saif Sayed:** MainMemory.h, MainMemory.cpp, RegisterFile.h, RegisterFile.cpp, Screen.h, Screen.cpp
- **Youssef Ahmed Mostafa:** InstructionDecoder.h, InstructionDecoder.cpp, Programloader.h, Programloader.cpp
- **Aisha Hany Kamal:** Simulator.cpp, Simulator.h, Status.h, Widget.h, Widget.cpp ,GUI integration, Testing, 
.

## 📂 Project Resources

- 📁 **Source Code:** Available in this repository.
- 📄 **Sample Programs:** Text files containing example Vole Machine instructions Available in the repository
- 📹 **Demonstration Video:** https://drive.google.com/drive/folders/1i92sdXX-j4ved586FAGdnGoHW041cVoJ?usp=sharing
- 📚 **Project Documentation:** Available in the repository (if included).

⭐ Developed as part of the CS213 Object Oriented Programming course at the Faculty of Computers and Artificial Intelligence, Cairo University.

