# 🔬 C++ Lab: Headers, Overloading, and Exception Handling

**Author:** Henoc Kabeya  
**Course:** CMPSC 272  
**Instructor:** Professor Vaughn  
**Date:** November 30, 2026  

---

## 📌 Project Overview

This project is a modular C++ **Shape File Parser** that reads geometric shape definitions from a text file, validates their dimensions, calculates their areas, and gracefully handles runtime errors without crashing.

The codebase separates interfaces (`.h`) from implementations (`.cpp`) across custom utility libraries and uses structured C++ exception handling (`try`, `catch`, `throw`) with both custom and standard exception classes.

---

## 🎯 Key C++ Concepts Demonstrated

1. **Multi-File Architecture:** Separates declarations and implementations into distinct header (`.h`) and source (`.cpp`) files protected by include guards / `#pragma once`.
2. **Function Overloading:** Overloads `calculateArea()` in `GeometryUtils` to handle both squares (1 parameter) and rectangles (2 parameters), alongside `calculateCircleArea()`.
3. **Custom Exception Classes:** Defines `FileOpenException` and `ParseException` inheriting from `std::exception` and overriding `what() const noexcept`.
4. **Structured Error Handling:**
   * Catches `FileOpenException` during file opening and prompts the user for an alternative filename.
   * Catches `std::invalid_argument` for zero or negative shape dimensions while allowing parsing to continue.
   * Catches `ParseException` when encountering unknown shape types in the input stream.

---

## 📂 Project File Structure

| File | Role & Implementation Summary |
| :--- | :--- |
| **`Exceptions.h` / `Exceptions.cpp`** | Defines custom `FileOpenException` and `ParseException` classes (including an overloaded `ParseException(message, lineNumber)` constructor) and implements `what()`. |
| **`FileUtils.h` / `FileUtils.cpp`** | Implements `openFileForReading()`, which throws and catches `FileOpenException`, prompts for a fallback filename on failure, resets stream flags, and exits cleanly if the retry fails. |
| **`GeometryUtils.h` / `GeometryUtils.cpp`** | Declares and implements overloaded `calculateArea(double)` (square), `calculateArea(double, double)` (rectangle), and `calculateCircleArea(double)` (circle), throwing `std::invalid_argument` for dimensions `<= 0`. |
| **`main.cpp`** | Client entry point that prompts for a filename, reads shape tokens from the file, and manages nested `try...catch` blocks for `ParseException` and `std::invalid_argument`. |
| **`shapes.txt`** | Sample test dataset containing valid shapes, negative/zero dimensions, and unknown shape tokens. |

---

## 🛠️ Error Handling Architecture

* **File Opening (`FileUtils.cpp`):** Attempts to open the user-supplied filename. If `!file.is_open()`, throws `FileOpenException`, catches it, prints the error, clears stream flags, and prompts for an alternative filename.
* **Dimension Validation (`GeometryUtils.cpp`):** Each geometry function validates that all input dimensions are strictly positive (`> 0`). Invalid inputs throw `std::invalid_argument`, which `main.cpp` catches per shape so processing continues to the next entry.
* **Shape Parsing (`main.cpp`):** Wraps the file-reading loop in a `try...catch (const ParseException& e)` block. Any unrecognized shape token throws a `ParseException` containing the offending token and line number.

---

## ⚙️ Compilation & Execution

### Using Command Line (`g++` / `clang++`)
```bash
g++ -std=c++20 main.cpp Exceptions.cpp FileUtils.cpp GeometryUtils.cpp -o ExceptionLab
./ExceptionLab
