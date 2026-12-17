# Sparse Matrix Multilist Implementation

## Overview

This project implements a sparse matrix in C++ using a multilist data structure. Each non-zero element is stored as a node shared by two linked lists: a row list and a column list.

This representation avoids storing zero elements and provides access to matrix elements through both row-wise and column-wise connections.

## Technologies

- C++
- Standard Template Library (STL)
- Dynamic memory allocation
- Pointers and linked lists

## Data Structure

The implementation consists of two main components:

- **Node** — stores the row index, column index, numerical value, and two pointers:
  - `right` — points to the next element in the same row.
  - `down` — points to the next element in the same column.
- **SparseMatrix** — manages the matrix dimensions and two arrays of head pointers:
  - `rowHeads` — stores the starting nodes of row lists.
  - `colHeads` — stores the starting nodes of column lists.

Each non-zero element belongs to both a row list and a column list. The elements are maintained in sorted order within these lists.

## Implemented Operations

- **Insertion** — adds a non-zero element to the corresponding row and column lists.
- **Display** — prints the matrix in a tabular format, showing zeroes for positions without stored elements.
- **Scalar multiplication** — multiplies all stored elements by a given number.
- **Transposition** — creates a new matrix with swapped row and column indices.
- **Matrix addition** — combines the elements of two matrices by matching their positions.

## Additional Features

- Configurable matrix dimensions.
- Dynamic memory allocation for matrix nodes and pointer arrays.
- Copy constructor and copy assignment operator.
- Destructor for memory management.
- Interactive console menu for testing matrix operations.

## Project Structure

```text
sparse-matrix-multilist/
├── main.cpp
└── README.md
```

## Running the Project

The source code uses Windows-specific console functions for setting the input and output encoding.

To compile with MinGW on Windows:

```bash
g++ main.cpp -o sparse_matrix.exe
```

Run the executable:

```bash
sparse_matrix.exe
```

The program prompts the user to enter the matrix dimensions and then provides a menu for performing operations.

## Academic Context

This project was developed as Laboratory Work No. 3 for the **Discrete Structures** course.

**Topic:** Sparse Matrix Representation Using a Multilist Structure

**Author:** Tetiana Matviichuk  
**Group:** PT-23-1
