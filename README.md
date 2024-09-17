# Templated C++ Sparse Matrix

[![Language](https://img.shields.io/badge/Language-C%2B%2B11%20%2F%20C%2B%2B14-00599C.svg?style=flat-square&logo=c%2B%2B)](https://isocpp.org/)
[![Type](https://img.shields.io/badge/Container-Generic%20%26%20Templated-blue.svg?style=flat-square)]()
[![Iterators](https://img.shields.io/badge/Iterators-Forward%20const__iterator-brightgreen.svg?style=flat-square)]()
[![Status](https://img.shields.io/badge/Status-Academic%20Project%20Specification-lightgrey.svg?style=flat-square)]()

A generic, template-based **Compressed Sparse Matrix (2D)** container engineered in modern C++. Designed for applications in scientific computing, linear algebra, and graph processing where large matrices are populated predominantly by a single default value (typically zero), making standard contiguous dense arrays computationally prohibitive.

Developed as a course project specification for the **Advanced C++ Programming Course** (*Programmazione II*) at the **University of Milano-Bicocca**.

---

## Architectural & Design Principles

```mermaid
classDiagram
    class sparse_matrix~T, Equal~ {
        -size_t num_rows
        -size_t num_cols
        -T default_val
        -size_t non_zero_count
        -Node* head
        +sparse_matrix(rows: size_t, cols: size_t, default_val: T)
        +operator()(r: size_t, c: size_t) const T&
        +set(r: size_t, c: size_t, value: T)
        +rows() size_t
        +cols() size_t
        +count_non_default() size_t
        +begin() const_iterator
        +end() const_iterator
    }

    class Node {
        +size_t row
        +size_t col
        +T value
        +Node* next
    }

    class const_iterator {
        -Node* current
        +operator*() tuple~size_t, size_t, T~
        +operator++() const_iterator&
        +operator==(other) bool
    }

    sparse_matrix *-- Node
    sparse_matrix ..> const_iterator
```

### 1. Memory Efficiency & Sparse Storage
In a dense $R \times C$ matrix, space complexity scales as $O(R \times C)$. For large dimensions (e.g., $10^5 \times 10^5$), dense allocation requires gigabytes of memory.
The `sparse_matrix` container dynamically allocates storage **only for non-default entries**:
- Memory usage scales with $O(K)$, where $K \ll R \times C$ is the number of non-default elements.
- Querying an unset coordinate returns a `const T&` reference to the shared default element without triggering a memory allocation.

### 2. Generic Functor Architecture
```cpp
template <typename T, typename Equal = std::equal_to<T>>
class sparse_matrix;
```
Enables arbitrary data types `T` (scalars, complex numbers, custom objects) paired with customizable equality predicates (`Equal`) to identify default elements.

### 3. Rule of Three / Rule of Five Compliance
To prevent memory leaks and dangling pointers during dynamic coordinate linked-list operations:
- **Destructor:** Traverses and releases all dynamically allocated non-default nodes.
- **Copy Constructor:** Performs a deep clone of matrix dimensions, default values, and non-default coordinate entries.
- **Copy Assignment Operator:** Implemented using the exception-safe copy-and-swap idiom.

### 4. Custom STL-Compliant Iterators
Provides forward `const_iterator` types allowing developers to traverse solely non-default cells in coordinate order:
```cpp
for (const auto& entry : matrix) {
    // entry provides row, col, and value
}
```

---

## Container Interface Specification

| Member Function | Signature | Complexity | Description |
|---|---|---|---|
| `operator()` | `const T& operator()(size_t r, size_t c) const` | $O(K)$ | Constant element lookup; returns default value if cell is unset |
| `set` | `void set(size_t r, size_t c, const T& val)` | $O(K)$ | Inserts or updates element; removes node if `val == default_val` |
| `rows` | `size_t rows() const` | $O(1)$ | Returns total row count |
| `cols` | `size_t cols() const` | $O(1)$ | Returns total column count |
| `non_default_count` | `size_t non_default_count() const` | $O(1)$ | Returns count of non-default elements stored in memory |
| `evaluate_density`| `double density() const` | $O(1)$ | Computes matrix sparsity ratio $\frac{K}{R \times C}$ |

---

## Getting Started

### Prerequisites
- Modern C++ compiler (`g++` or `clang++`) supporting C++11 or higher.
- `make` or CMake build tool.

### Building & Testing
```bash
# Clone the repository
git clone https://github.com/FerrarioChristian/cpp-sparsematrix.git
cd cpp-sparsematrix

# Compile using g++
g++ -std=c++11 -Wall -Wextra -pedantic main.cpp -o sparsematrix.exe

# Execute unit tests
./sparsematrix.exe
```

---

## Status & Disclaimer

> [!NOTE]
> **Academic Project Specification — Completed & Archived.**
> Formulated for the Advanced C++ Programming (Programmazione II) course at the University of Milano-Bicocca. Preserved for portfolio review and data structure reference.

