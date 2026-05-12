# 🔍 Inverted Search Engine

> A high-performance inverted index engine built in C maps words to the files they appear in, enabling fast full-text search across multiple documents.

---

## 📖 Table of Contents

- [Overview](#overview)
- [Features](#features)
- [Project Structure](#project-structure)
- [Concepts Used](#concepts-used)
- [Technologies Used](#technologies-used)
- [Getting Started](#getting-started)
- [Sample Input / Output](#sample-input--output)
- [Author](#author)

---

## Overview

The **Inverted Search Engine** builds an inverted index from multiple text files. Each word encountered across the files is mapped to a list of files in which it appears similar to how real-world search engines index web pages.

This enables efficient keyword lookup without scanning every file on every query.

---

## Features

- 📂 Build an inverted index from multiple `.txt` files
- 🔎 Search any word and retrieve all files containing it
- 🖥️ Display word-to-file mappings clearly
- ♻️ Dynamically update the index with new files or words
- ⚡ Fast retrieval using hash tables and linked lists

---

## Project Structure

```
Inverted_search/
│
├── main.c          # Entry point — drives the program flow
├── create.c        # Builds the inverted index from source files
├── display.c       # Displays the index or search results
├── search.c        # Handles word lookup in the index
├── update.c        # Updates the index dynamically
├── inverted.h      # Header file — structs, macros, and declarations
│
└── source_files/   # Directory containing input .txt files
    ├── file1.txt
    ├── file2.txt
    └── ...
```

---

## Concepts Used

| Concept | Usage |
|---|---|
| **Hash Table** | Stores word-to-file mappings for O(1) average lookup |
| **Linked List** | Chains multiple file entries per word |
| **File Handling** | Reads and parses multiple `.txt` source files |
| **Dynamic Memory Allocation** | `malloc` / `free` for index nodes at runtime |
| **String Manipulation** | Tokenizes and normalizes words from file content |
| **Modular Programming** | Separate `.c` files for each logical operation |
| **Pointer Operations** | Traversing linked lists and managing node references |

---

## Technologies Used

- **Language:** C (C99)
- **Compiler:** GCC
- **Platform:** Linux / Windows (GCC supported)

---

## Getting Started

### Prerequisites

Ensure GCC is installed:

```bash
gcc --version
```

### Compile

From the project root directory:

```bash
gcc *.c -o inverted_search
```

### Run

```bash
./inverted_search
```

On Windows:

```bash
inverted_search.exe
```

### Adding Source Files

Place your `.txt` files inside the `source_files/` directory before running. The engine will automatically index all files in that folder.

---

## Sample Input / Output

### 📥 Input Files

**`source_files/file1.txt`**
```
hello world
```

**`source_files/file2.txt`**
```
hello c
```

### 🔍 Search Output

```
Enter word to search: hello

Found in:
  → file1.txt
  → file2.txt
```

```
Enter word to search: world

Found in:
  → file1.txt
```

```
Enter word to search: python

Word not found in any file.
```

---

## Author

**Vishwajit Sawant**

---
