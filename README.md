# AVL Text Set Operations

A command-line tool in C that loads text files into **AVL trees** and compares them with set operations: **union**, **intersection** and **difference**, at the level of sentences or whole paragraphs.

Built as a lab project for the *Algorithms and Dynamic Data Structures* (ALSDD) course at **ESI Algiers**, by NAIMI Oussama and MAHMOUDI Ouissal.

## How it works

Each sentence (split on `.`) or paragraph (separated by a blank line) becomes a node in a self-balancing AVL tree, ordered alphabetically. Duplicates are ignored, so every tree is a set.

| Operation | Result |
|---|---|
| A ∪ B | every element of A and B |
| A ∩ B | elements found in both A and B |
| A \ B | elements of A that are not in B |

Insertion and lookup are O(log n) thanks to the AVL rotations, so comparing two texts costs O(n log n).

You can compare:
- **two paragraphs of the same file**, sentence by sentence, or
- **two different files**, sentence by sentence or paragraph by paragraph.

Results are printed in alphabetical order and can be saved to a file.

## Build and run

Requires a C compiler (gcc or clang).

```bash
make
./avl-sets
```

Then follow the menu: load your files (option 1), then perform an operation (option 2). Three sample texts are included: `ai_education_1.txt`, `ai_education_2.txt` and `ai_education_3.txt`.

## Project structure

| File | Contents |
|---|---|
| `TPlib.c` / `TPlib.h` | Tree abstract machine, AVL insertion and rotations, file reading |
| `operations.c` / `operations.h` | Search, union, intersection, difference |
| `menu.c` / `menu.h` | Interactive menus |
| `main.c` | Program entry point |
| `AVL-Tree-on-Text-File-Processing.pdf` | Project document |
