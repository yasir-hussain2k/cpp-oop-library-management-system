# 📚 Library Management System

## 📖 Project Description

This project is a **command-line Library Management System** written in **C++ (C++17)** using an **object-oriented design**. It supports essential library operations for managing books and members, such as issuing and returning books.

### Key Highlights:

- **Clean Architecture**: A well-organized codebase for easy maintenance.
- **Automated Testing**: Unit testing with **Google Test & Google Mock**.
- **Memory Safety**: Analysis using **AddressSanitizer** to detect runtime issues.
- **Build Automation**: A robust **Makefile** for streamlined development.

---

## ✅ Features

- **Book Management**: Add, issue, and return books.
- **Member Management**: Add and manage members.
- **Testing**: Comprehensive unit tests to ensure code quality.
- **Memory Analysis**: AddressSanitizer integration for detecting leaks and buffer overflows.

---

## 🖥️ Environment

- **Operating System**: Windows 10 / 11
- **IDE**: Visual Studio Code
- **Compiler**: clang++ (MSYS2 Clang64)
- **Build System**: make (mingw32-make alias)
- **Unit Testing Framework**: Google Test & Google Mock

---

## 📂 Project Structure

```
.
├── bin/            # Compiled executables
├── build/          # Intermediate object files
├── extern/         # External libraries (Google Test)
├── include/        # Header files
├── src/            # Source files
├── test/           # Test source files
├── Makefile        # Build automation script
└── README.md       # Project documentation
```

---

## ⚙️ Prerequisites

You need the following tools to compile and run the project:

- **MSYS2**: A software distribution for Windows.
- **Clang**: The C++ compiler.
- **Git**: To clone the repository.
- **Google Test**: The unit testing framework.

---

## 🛠 Installation Guide (Windows)

### **1️⃣ Install MSYS2**

Download the installer from the [MSYS2 Official Site](https://www.msys2.org/).

---

### **2️⃣ Update MSYS2**

Open the **MSYS2 terminal** and run:

```bash
pacman -Syu
```

Restart the terminal and run:

```bash
pacman -Su
```

---

### **3️⃣ Install Clang64 Toolchain**

Install **Clang**, **make**, and essential build tools:

```bash
pacman -S --needed base-devel clang64/mingw-w64-clang-x86_64-toolchain
```

---

### **4️⃣ Install Google Test**

```bash
pacman -S mingw-w64-clang-x86_64-gtest
```

---

### **5️⃣ Install Git**

```bash
pacman -S git
```

---

### **6️⃣ Add Clang to PATH**

Add this to your **Windows Environment Variables**:

```
C:\msys64\clang64\bin
```

---

### **7️⃣ Create an Alias for `make`**

By default, `make` is called `mingw32-make`. Create an alias:

```bash
echo "alias make=mingw32-make" >> ~/.bashrc
source ~/.bashrc
```

---

## ✅ Build & Run Instructions

All build commands are handled by the **Makefile**.

### **Build Application**

```bash
make all
```

This compiles all source files and creates:

```
bin/LMS.exe
```

---

### **Run Application**

```bash
make run
```

---

### **Build & Runs Tests**

```bash
make test
```

This compiles your test files and creates and runs it:

```
bin/tests.exe
```

---

### **Memory Analysis**

To check for memory leaks using **AddressSanitizer**:

```bash
make memory_leak_check
```

Generates:

```
memory_leak_report.txt
```

---

### **Clean Project**

```bash
make clean
```
