# Binary Tree Construction and Analysis System

A menu-driven C++ console application that constructs a Binary Search Tree (BST) from unsorted user input and performs insertion, deletion, depth-first traversals, and structural analysis.

## Features

- **Dynamic BST Construction:** Accepts unsorted integer input, rejects duplicate values with re-prompting, and builds a Binary Search Tree in heap memory.
- **Insertion:** Dynamically adds new unique elements while preserving the BST ordering property.
- **Deletion:** Searches for a target value and removes it across all three BST cases:
  - Leaf node (0 children)
  - Node with 1 child
  - Node with 2 children (replaced by its inorder successor)
- **Traversals:** Displays **Preorder** (`Root-L-R`), **Inorder** (`L-Root-R`), and **Postorder** (`L-R-Root`) sequences.
- **Tree Analysis:** Identifies and displays:
  - Root Node
  - Left Subtree Nodes
  - Right Subtree Nodes
  - Leaf Nodes
- **Memory Management:** Recursively deallocates all dynamically created nodes before exiting to prevent memory leaks.

## DSA Concepts Used

- Binary Search Tree (BST)
- Dynamic Memory Allocation (`new` / `delete` with pointers)
- Recursion
- Depth-First Search (DFS) Traversals
- `std::vector` for preserving original input order

## Time Complexity

| Operation | Average Case | Worst Case (Skewed Tree) |
| :--- | :---: | :---: |
| Search | $O(\log n)$ | $O(n)$ |
| Insertion | $O(\log n)$ | $O(n)$ |
| Deletion | $O(\log n)$ | $O(n)$ |
| Traversals | $O(n)$ | $O(n)$ |
| Tree Analysis | $O(n)$ | $O(n)$ |

## How to Compile and Run

### Prerequisites
- A C++ compiler (`g++` / MinGW) supporting C++11 or later.

### Compile
```bash
g++ dsa_project_binary_tree.cpp -o dsa_project_binary_tree

