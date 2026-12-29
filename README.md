# Intro to CS (89-110) — C Programming Assignments

C programming assignments (`ex_2`–`ex_6`) for Bar-Ilan University's **Introduction to Computer Science (89-110)** course. Topics covered include base conversions, bitwise operations, string and word manipulation, games, dynamic memory management, file I/O, and sorting.

---

## Repository Structure

### `ex_2/` — Base Conversions & Bitwise Operations
Exercises covering number-base conversions, bitwise operations, and foundational C control flow and arithmetic.

### `ex_3/` — Control Flow & Problem Solving
C exercises focused on loops, functions, arrays, and algorithmic problem solving.

### `ex_4/` — Strings, Word Manipulation & Hangman Game
String and word manipulation exercises, including a console-based **Hangman** game.

#### Hangman Input / Insertion Template
Use the following format when entering words and guesses:

```text
<secret word or word list>
<clue or category (optional)>
<single letter guess>
...
```

Example:
```text
Enter word: programming
Enter clue: Writing software
Guess a letter: a
Guess a letter: p
Guess a letter: g
```

### `ex_5/` — Multilingual Dictionaries Manager
**Files:** `ex_5.c`

A menu-driven C program for managing multiple multilingual dictionaries using **structs**, **dynamic memory allocation** (`malloc` / `realloc` / `free`), and **linked lists**.

**Features:**
1. Create a new dictionary (comma-separated languages, e.g., `English,Spanish,Hebrew`).
2. Add a word with translations to a selected dictionary.
3. Delete a word from a dictionary (with `y/n` confirmation).
4. Search for a word and display its translations.
5. Delete an entire dictionary (with `y/n` confirmation).
6. Exit cleanly and free all allocated memory.

**Compile & Run (MSVC):**
```powershell
cl /nologo ex_5.c
.\ex_5.exe
```

### `ex_6/` — Person Sorting (Modular C & File I/O)
**Files:** `ex_6.c`, `person.c`, `person.h`, `sorting.c`, `sorting.h`, `persons.txt`

A multi-file C program that loads person records from `persons.txt`, sorts them alphabetically by first name using **Quicksort**, and writes the sorted results to `sorted.txt`.

**Compile & Run (MSVC):**
```powershell
cl /nologo ex_6.c person.c sorting.c /Fe:ex_6.exe
.\ex_6.exe
```

---

## Notes
* Tested and compiled using **MSVC (`cl.exe`)** on Windows.
* `ex_5/` and `ex_6/` include the original assignment PDFs for reference.
