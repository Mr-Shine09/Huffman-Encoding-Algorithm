<div align="center">

# 🌳 Huffman Encoding Algorithm
### CIS 22C — Data Abstractions and Structures · Honors Project

*A full-pipeline C++ implementation of the Huffman Encoding Algorithm, built on three fundamental data structures: a direct-address Hash Table, a Sorted Singly Linked List, and a Binary Tree.*

[![Language](https://img.shields.io/badge/C%2B%2B-17-00599C?style=flat-square&logo=cplusplus&logoColor=white)](https://isocpp.org/)
[![Course](https://img.shields.io/badge/CIS%2022C-Honors-4CAF50?style=flat-square)](https://www.deanza.edu/)
[![Status](https://img.shields.io/badge/Status-Complete-brightgreen?style=flat-square)]()
[![License](https://img.shields.io/badge/License-Academic-lightgrey?style=flat-square)]()

</div>

---

## 📋 Table of Contents

- [Overview](#-overview)
- [Architecture](#-architecture)
- [Data Structures & Class Diagram](#-data-structures--class-diagram)
- [How It Works](#-how-it-works)
- [Program Menu](#-program-menu)
- [File Structure](#-file-structure)
- [Purpose & Learning Goals](#-purpose--learning-goals)
- [Team](#-team)

---

## 📖 Overview

This project implements a variation of the **Huffman Encoding Algorithm** in C++ as part of the CIS 22C Honors curriculum at De Anza College. It reads any input text, counts character frequencies, builds an optimal Huffman Tree, and exposes a full menu-driven interface for encoding and decoding text and files using variable-length, prefix-free binary codes.

The program is built on three independently designed data structures, each owning a distinct stage of the pipeline:

| Stage | Data Structure | Responsibility |
|-------|---------------|----------------|
| Frequency Analysis | `HashTable` | Count occurrences of each character in O(1) |
| Priority Ordering | `SortedLinkedList` | Maintain leaf nodes sorted by ascending frequency |
| Code Generation | `TreeNode` (Binary Tree) | Build the Huffman tree via greedy pair-merging |

> **Design principle:** The architecture uses **composition and pointer-based relationships throughout — no inheritance.** Each class has a single, well-defined responsibility, and data flows explicitly between them.

---

## 🏗 Architecture

### Pipeline Overview

```mermaid
flowchart LR
    A["📄 Input Text"] --> B["HashTable\nCount Frequencies"]
    B --> C["SortedLinkedList\nLeaf TreeNodes"]
    C --> D["Greedy Merge\nmin₁ + min₂"]
    D -->|"repeat until\n1 node remains"| D
    D --> E["Huffman Tree\nroot TreeNode*"]
    E --> F["Recursive Traversal\n0 = left · 1 = right"]
    F --> G["HashTable\nStores Codes"]
    G --> H1["✅ Encode\nText / Files"]
    G --> H2["✅ Decode\nBinary → Text"]
```

### Component Relationships

```mermaid
graph TD
    MA["MenuApp\n─────────────\nOrchestrates the\nfull pipeline"] --> HT
    MA --> SLL
    MA --> FM
    MA --> TR["TreeNode*\nhuffmanRoot"]

    HT["HashTable\n─────────────\nHashEntry table[256]"]
    HT --> HE["HashEntry × 256\nchar · freq · code"]

    SLL["SortedLinkedList\n─────────────\nhead → ListNode chain"]
    SLL --> LN["ListNode → ListNode → …"]
    LN --> TN["TreeNode\n─────────────\nFreq data\nleft* · right*"]
    TN --> FR["Freq\nchar data\nint weight"]

    FM["FileManager\n─────────────\nencodeFile()\ndecodeFile()"]
```

---

## 📐 Data Structures & Class Diagram

```mermaid
classDiagram
    class HashEntry {
        +char data
        +int frequency
        +string huffmanCode
        +getData() char
        +getFrequency() int
        +getCode() string
        +setFrequency(int)
        +setCode(string)
    }

    class HashTable {
        -HashEntry table[256]
        +insert(char)
        +incrementFrequency(char)
        +getFrequency(char) int
        +setCode(char, string)
        +getCode(char) string
        +displayFrequencies()
        +displayCodes()
    }

    class Freq {
        +char data
        +int weight
    }

    class TreeNode {
        -Freq data
        -TreeNode* left
        -TreeNode* right
        +TreeNode(Freq)
        +getData() Freq
        +getLeft() TreeNode*
        +getRight() TreeNode*
        +setLeft(TreeNode*)
        +setRight(TreeNode*)
    }

    class ListNode {
        -TreeNode* treePtr
        -ListNode* next
        +ListNode(TreeNode*)
        +getTree() TreeNode*
        +getNext() ListNode*
        +setNext(ListNode*)
    }

    class SortedLinkedList {
        -ListNode* head
        +insert(TreeNode*)
        +removeFront() TreeNode*
        +getSize() int
        +display()
        +~SortedLinkedList()
    }

    class FileManager {
        +encodeFile(string filename, HashTable&)
        +decodeFile(string filename, TreeNode*)
    }

    class MenuApp {
        -HashTable hashTable
        -SortedLinkedList sortedList
        -TreeNode* huffmanRoot
        +run()
        +buildFrequencies(string)
        +buildSortedList()
        +buildTree()
        +generateCodes(TreeNode*, string)
        +printTree(TreeNode*, int)
    }

    HashTable "1" *-- "256" HashEntry : direct-index array
    TreeNode "1" *-- "1" Freq : owns (value)
    TreeNode "1" --> "0..1" TreeNode : left child
    TreeNode "1" --> "0..1" TreeNode : right child
    ListNode "1" --> "1" TreeNode : points to root
    SortedLinkedList "1" *-- "*" ListNode : head chain
    MenuApp "1" *-- "1" HashTable : owns
    MenuApp "1" *-- "1" SortedLinkedList : owns
    MenuApp "1" *-- "1" FileManager : owns
    MenuApp "1" --> "1" TreeNode : huffmanRoot ptr
```

---

## ⚙️ How It Works

The algorithm runs in four sequential phases. The running example below uses `"Mississippi"` — the same example from the project spec.

---

### Phase 1 — Frequency Counting via Hash Table

Each character's **ASCII value is used as a direct index** into a 256-element array of `HashEntry` objects. Because ASCII values are unique integers in the range `[0, 255]`, this eliminates all collision handling — every lookup and insert is guaranteed O(1).

```
'M' → ASCII 77  → table[77].frequency++   →  frequency: 1
'i' → ASCII 105 → table[105].frequency++  →  frequency: 4
's' → ASCII 115 → table[115].frequency++  →  frequency: 4
'p' → ASCII 112 → table[112].frequency++  →  frequency: 2
```

---

### Phase 2 — Building the Sorted Linked List

Non-zero frequency entries are extracted from the hash table. Each character becomes a single-node **leaf `TreeNode`**, then inserted into the `SortedLinkedList` in **ascending order by frequency**.

```
head → (M,1) → (p,2) → (i,4) → (s,4) → NULL
```

---

### Phase 3 — Building the Huffman Tree (Greedy Merges)

Repeat until only one node remains in the list:
1. Call `removeFront()` twice to get the two lightest nodes
2. Create a new **internal `TreeNode`** with `weight = left.weight + right.weight`
3. Re-insert it into the sorted list

The `SortedLinkedList` is fully consumed by this process.

```
── Merge 1 ──  (M,1) + (p,2) = 3
        ( ,3)
       /     \
   (M,1)   (p,2)

   head → ( ,3) → (i,4) → (s,4)

── Merge 2 ──  ( ,3) + (i,4) = 7
          ( ,7)
         /     \
      ( ,3)   (i,4)
      /   \
  (M,1) (p,2)

   head → (s,4) → ( ,7)

── Merge 3 ──  (s,4) + ( ,7) = 11  ← Huffman Root
             ( ,11)
            0/    \1
          (s,4)  ( ,7)
                0/    \1
              ( ,3)  (i,4)
              0/ \1
           (M,1) (p,2)
```

---

### Phase 4 — Code Generation & Storage

The tree is traversed recursively. At each branch, a `0` (left) or `1` (right) is appended to the running code string. Codes are recorded **only at leaf nodes**, which guarantees the **prefix-free property** — no code is a prefix of another.

Codes are written back into the `HashTable` via `setCode(char, string)` for O(1) lookup during encoding and decoding.

| Character | Frequency | Huffman Code | vs ASCII (8 bits) |
|-----------|-----------|:------------:|:-----------------:|
| `s`       | 4         | `0`          | `01110011`        |
| `M`       | 1         | `100`        | `01001101`        |
| `p`       | 2         | `101`        | `01110000`        |
| `i`       | 4         | `11`         | `01101001`        |

**Result — "Mississippi" encoded:**
```
ASCII  (88 bits): 0100110101101001011100110111001101101001011100110111001101101001011100000111000001101001
Huffman (21 bits): 100110011001110110111
```
> Compression ratio: **76% reduction** on this input.

---

## 🖥 Program Menu

```
╔════════════════════════════════════════════════════╗
║          HUFFMAN ENCODING PROGRAM                  ║
╠════════════════════════════════════════════════════╣
║  1. Print character weights (frequencies)          ║
║  2. Print Tree  [Right → Root → Left, indented]    ║
║  3. Print all Huffman codes                        ║
║  4. Enter one character → print its Huffman code   ║
║  5. Enter a word → print ASCII + Huffman encoding  ║
║  6. Enter an encoded string → decode it            ║
║  7. Enter a text file name → encode & save         ║
║  8. Enter an encoded file name → decode & save     ║
║  9. Quit                                           ║
╚════════════════════════════════════════════════════╝
```

---

## 📁 File Structure

```
CIS22C_HonorProject/
│
├── main.cpp                 # Entry point & program startup
├── test_huffman.cpp         # Unit test suite
├── testdata.txt             # Sample input text
│
├── Header_Files/            # Class declarations (.h)
│   │
│   │   ── Authored by Oak ──────────────────────────────────────
│   ├── MenuApp.h            # Menu driver & algorithm orchestration
│   ├── FileManager.h        # File encoding & decoding I/O
│   ├── HashEntry.h          # Single hash table cell (char + freq + code)
│   ├── HashTable.h          # 256-slot direct-index hash table
│   │   ── Authored by Benn ─────────────────────────────────────
│   ├── Freq.h               # Character + weight data object
│   ├── TreeNode.h           # Binary tree node (left*, right*, Freq)
│   ├── ListNode.h           # Linked list node (TreeNode* + next*)
│   └── SortedLinkedList.h   # Sorted list of TreeNodes
│
├── Cpp_Files/               # Class implementations (one .cpp per header)
│
├── Outputs/                 # Sample program runs & encoded/decoded files
│
├── docs/                    # Interactive web demo (GitHub Pages)
│   ├── index.html · huffman.js · app.js · style.css
│
├── assets/banner.svg        # Animated README banner
├── Huffman.md               # This document — full algorithm walkthrough
└── README.md                # Project landing page + live demo link
```

---

## 🎯 Purpose & Learning Goals

This project was designed to move beyond textbook exercises and build an algorithm that is **actually used in production compression systems** — using the same data structure concepts from the course.

### Data Structures Applied

| Structure | Role in This Project | Key Concept Reinforced |
|-----------|---------------------|------------------------|
| **Hash Table** (direct address) | Frequency counting + code storage | O(1) insert/lookup with zero collision overhead |
| **Binary Tree** | Huffman Tree — the core encoding structure | Recursive traversal, pointer-based tree building |
| **Singly Linked List** (sorted) | Priority queue for greedy merges | Sorted insertion, in-order pointer traversal |
| **Composition / Pointer Chains** | `ListNode → TreeNode → Freq` | Layered data modeling without inheritance |

### Algorithm Concepts

- **Greedy Strategy** — always merging the two lightest nodes first guarantees an optimal tree
- **Prefix-Free Property** — codes exist only at leaves, so no code is a prefix of another; decoding is always unambiguous
- **Variable-Length Encoding** — frequent characters receive shorter codes; rare characters receive longer ones
- **Optimality** — for a given set of symbol frequencies, the Huffman tree minimizes the expected bits per character

### Real-World Applications

Huffman encoding is not just an academic exercise — it is embedded in formats you use daily:

| Application | Where Huffman Is Used |
|-------------|----------------------|
| **JPEG / PNG** | Entropy coding stage of image compression |
| **MP3 / AAC** | Audio stream entropy encoding |
| **ZIP / DEFLATE** | File archiving (Huffman + LZ77 in combination) |
| **PDF** | Internal stream compression |
| **HTTP/2** | Header compression via HPACK |

Understanding this algorithm builds foundational intuition for lossless compression, information theory, and efficient data representation — skills that carry directly into systems programming, networking, and data engineering.

---

## 👥 Team

| Member | Contribution |
|--------|-------------|
| **Oak** | `HashEntry`, `HashTable`, `MenuApp`, `FileManager`, `main.cpp` — application layer & hash table design |
| **Benn** | `Freq`, `TreeNode`, `ListNode`, `SortedLinkedList` — tree and list layer |

*CIS 22C · De Anza College · Honors Section*

---

<div align="center">
<sub>Built with 🌳 and a healthy respect for pointer arithmetic.</sub>
</div>
