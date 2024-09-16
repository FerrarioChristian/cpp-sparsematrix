# SparseMatrix

A C++ template implementation of a **Sparse Matrix** data structure.

## Overview

This project implements a generic `SparseMatrix<T, Equals>` class in C++. Only elements that differ from a specified default value are stored in memory, making it space-efficient for matrices where most entries share the same default value. Equality comparisons against the default value are delegated to a custom `Equals` functor.

## Key Features & Capabilities

* **Core Matrix Operations:** Element insertion and update (`set`), element access via `operator()(i, j)` returning a `const T&`, dimension queries (`getRows`, `getCols`), default value retrieval (`getDefaultValue`), stored element count (`size`), and `clear()`.
* **Functional Evaluation (`evaluate`):** Global function that counts how many elements in a `SparseMatrix` satisfy a given predicate functor `P`.
* **Iterators:** Features a nested `const_iterator` supporting pre/post-increment (`operator++`), dereferencing (`operator*`) returning an `element` (`row`, `col`, `value`), arrow access (`operator->`), and equality/inequality checks (`operator==`, `operator!=`) to iterate over stored non-default elements without exposing internal node layouts.

## Architecture & Design

* **Linked List Representation:** Built using dynamically allocated `Element` nodes (`const int row`, `const int col`, `T value`, `Element *next`). Inserting a value equal to the default value automatically removes any existing node at `(row, col)` to preserve sparsity.
* **Memory Management (Rule of Three):** Implements a destructor, copy constructor, and copy assignment operator (`operator=`) using copy-and-swap to guarantee complete deallocation and deep copy semantics without dangling pointers or double-free errors.
* **Custom Equality Functor:** Template parameter `Equals` decouples equality logic from `operator==`, supporting both primitive types and custom user-defined types (e.g. `Person`).

## Getting Started

### Prerequisites

* A C++ compiler (`g++` or `clang++`) supporting C++11 or later

### Build & Run

1. **Clone the repository:**
   ```bash
   git clone https://github.com/FerrarioChristian/cpp-sparsematrix
   cd cpp-sparsematrix
   ```

2. **Compile the executable:**
   ```bash
   g++ -std=c++11 -Wall -Wextra main.cpp -o main.exe
   ```

3. **Run the test suite:**
   ```bash
   ./main.exe
   ```
   *(On Linux/macOS, you can compile to `./main` and run `./main`.)*
