# Command-Line Line Editor Using C

## Project Description

The Command-Line Line Editor is a menu-driven text editing application developed using the C programming language. It allows users to insert, delete, display, save, load, and search document lines.

## Developer

- Bhuvan

## Data Structure Used

**Two-Dimensional Character Array**

The document lines are stored using a two-dimensional character array. Each row stores one line of text. This makes it easy to access, insert, delete, and display lines by their positions.

## Features

### Core Features

- Insert a line at a specified position.
- Delete a line using its position.
- Display all document lines.
- Save the document to a text file.
- Load a document from a text file.

### Bonus Feature

- Search for a word or phrase in the document.

## Technologies Used

- C Programming
- Two-Dimensional Character Arrays
- File Handling
- String Handling

## How to Compile

```bash
gcc -std=c11 -Wall -Wextra main.c -o editor.exe
```

## How to Run

On Windows PowerShell:

```powershell
.\editor.exe
```

## Project Files

- `main.c` – Main source code.
- `HELP.md` – User instructions and command descriptions.
- `README.md` – Project documentation.

## Conclusion

This project demonstrates the practical use of arrays, strings, menu-driven programming, and file handling in C programming.
