# C Core Library: Algorithms & Data Structures

### Overview
A C library built entirely from scratch. This project implements foundational data structures and generic algorithms, with a strong emphasis on low-level memory management (`void*`), pointer arithmetic, and algorithmic complexity optimization.

This repository serves as a showcase of low-level software engineering, bypassing standard C-library collections in favor of custom, highly optimized implementations designed for scalability on massive datasets.

---

### Core Modules & Technical Highlights

#### 1. Generic Sorting Engine (`ex1`)
* **True Generics:** Implementation of `merge_sort` and `quick_sort` utilizing `void*` pointers and byte-level arithmetic, allowing the sorting of any data type.
* **Large-Scale Benchmarking:** Tested on a real-world dataset of **20 Million records**. 
* **Critical Algorithmic Analysis:** While Quick Sort heavily outperformed Merge Sort on numeric fields (due to in-place sorting), profiling revealed a critical edge case on text fields (`field1`). The presence of thousands of identical strings caused standard Quick Sort partitioning to degrade to $O(n^2)$ complexity, resulting in a timeout, whereas Merge Sort maintained its strict $O(n \log n)$ stability.

**Hardware Profiling (20M Records):**
| Algorithm | Field Type | MacBook Pro M2 (8GB) | HP Pavilion (16GB) |
| :--- | :--- | :--- | :--- |
| **Quick Sort** | Integer (`field2`) | ~ 56.03s | ~ 1m 29s |
| **Quick Sort** | Double (`field3`) | ~ 51.65s | ~ 1m 31s |
| **Merge Sort** | String (`field1`) | ~ 1m 11s | ~ 4m 10s |

#### 2. Edit Distance & Dynamic Programming (`ex2`)
* **Algorithmic Evolution:** Developed a baseline recursive algorithm to calculate the Levenshtein-like Edit Distance, which was then evolved into a highly optimized **Dynamic Programming** solution.
* **2D Memory Management:** Utilized a dynamically allocated memoization matrix with strict lifecycle control, ensuring zero memory leaks during the parsing of extensive texts.
* **Real-Time Spell Checker:** Built a CLI application capable of analyzing texts, stripping punctuation at the byte level, and comparing words against a dynamic dictionary to suggest the top 10 closest matches.

**Hardware Profiling (Dictionary Check):**
| Text Size | MacBook Pro M2 (8GB) | HP Pavilion (16GB) |
| :--- | :--- | :--- |
| **49 Words** | 9.25s | 31.06s |
| **178 Words** | 59.92s | 118.58s |

#### 3. Dynamic Hash Table & UTF-8 Parsing (`ex3`)
* **Custom Architecture:** Developed a generic Hash Table utilizing **Separate Chaining** for collision resolution, supporting arbitrary data types via function pointers for hashing (using the *djb2* algorithm) and comparison.
* **Dynamic Resizing (Load Factor):** Implemented auto-scaling logic. The table doubles its bucket capacity when the load factor exceeds `0.75` and halves it when it drops below `0.25`, strictly optimizing the memory footprint and maintaining an $O(1)$ average time complexity.
* **Byte-Level Parsing:** A text-frequency analyzer that intercepts and normalizes special UTF-8 characters at the hexadecimal level (e.g., converting `0xE28094` em-dashes to standard hyphens).

#### 4. Sparse Graphs & Breadth-First Search (BFS) (`ex4`)
* **Nested Hash Table Architecture:** Engineered a Graph data structure specifically optimized for **sparse datasets**. Adjacency lists are implemented by nesting the previously built Hash Table (Key: Node, Value: Hash Table of Edges).
* **Optimal Complexity:** Operations like inserting or querying an edge (`graph_contains_edge`) are executed in absolute $O(1)$ time, bypassing the classic $O(V)$ bottlenecks of linked-list adjacency structures.
* **Spatial Routing:** A practical application based on BFS and custom Queues (`queue.h`) to compute paths within a CSV dataset containing distances between thousands of Italian cities. BFS execution time on the M2 chip was recorded at an optimal **0.131 seconds**.

---

### LLM-Assisted Engineering & Refactoring
As part of modern development practices, Module 3 was developed in an experimental "pair-programming" environment with an LLM (ChatGPT). 

A critical finding from this workflow was that raw LLM output is highly error-prone in low-level C. The AI frequently hallucinated undefined functions (e.g., `hash_table_insert`), ignored strict architectural constraints, and produced redundant logic. Therefore, the AI-generated code required heavy **manual refactoring** to:
1.  Resolve structural memory leaks during bucket reallocation.
2.  Enforce strict `void*` generic pointer design patterns.
3.  Implement robust UTF-8 punctuation parsing which the LLM failed to handle.

This approach demonstrated the ability to leverage AI for rapid prototyping while maintaining absolute human control over the integrity, safety, and performance of low-level memory operations.

---

### Team & Collaboration
This library was developed with a collaborative pair-programming approach. Both members contributed equally to the architectural design, memory management debugging, and the development of the automated Unit Testing suites.

**Authors:** Davide Giaccherini, Francesco Gaia

---

### Build Instructions
Each module is isolated and can be compiled using its respective Makefile.

1. Navigate to the desired module directory (e.g., `ex1`, `ex3-4`).
2. Compile the source code and the test suite:
   ```bash
   make all
   ```
3. Run the automated Unit Test (based on assert) to verify memory and logic integrity:
   ```bash
   bin/test_exX
   ```

