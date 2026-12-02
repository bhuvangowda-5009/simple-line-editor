# HELP – Command-Line Line Editor

## 1. About

The Command-Line Line Editor is a menu-driven application developed using the C programming language. It allows users to insert, delete, display, save, load, and search text lines through simple commands.

The document is stored in memory using a two-dimensional character array.

## 2. How to Compile

Open the terminal in the project folder and execute:

```bash
gcc -std=c11 -Wall -Wextra main.c -o editor.exe
```

## 3. How to Run

On Windows:

```powershell
.\editor.exe
```

## 4. File Selection

When the program starts, enter the name of the text file.

Example:

```text
Enter .txt file name: notes.txt
```

The editor loads the selected file if it exists. Otherwise, it starts with an empty document.

## 5. Menu Options

1. **Insert Line:** Inserts a new line at the specified position.

   Example: Enter position 2 to insert a line at the second position.

2. **Delete Line:** Deletes a line using its line number.

   Example: Enter 2 to delete the second line.

3. **Display Document:** Displays all stored lines with their line numbers.

4. **Save Document:** Saves the current document into the selected text file.

5. **Load Document:** Loads the contents of the selected text file into the editor.

6. **Search Word:** Searches for a word or phrase and displays the matching line numbers.

7. **Exit:** Closes the application.

## 6. Important Instructions

- Enter a valid numeric position when inserting or deleting lines.
- Enter a filename ending in `.txt` when starting the editor.
- Use option 4 to save changes permanently.
- Use option 5 to reload the selected document.
- The editor supports a maximum of 100 lines.
- Each line can contain up to 199 characters.
- Search is case-sensitive.

## 7. Data Structure Used

A two-dimensional character array is used to store document lines.

```c
char lines[100][200];
int lineCount = 0;
```

- Each row stores one line of text.
- Maximum 100 lines can be stored.
- Each line can contain up to 199 characters.
- `lineCount` maintains the current number of lines.

## 8. Example

```text
Enter .txt file name: notes.txt

1. Insert Line
2. Delete Line
3. Display Document
4. Save Document
5. Load Document
6. Search Word
7. Exit


The user can select an option to perform the required operation on the document.