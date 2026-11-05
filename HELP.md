# HELP – Simple Line Editor

## 1. About
The Simple Line Editor is a menu-driven application developed using C programming. It uses a singly linked list to store and manage document lines.

## 2. How to Compile
Open the terminal in the project folder and execute:

```bash
gcc main.c -o editor
```

## 3. How to Run

On Windows:

```powershell
.\editor.exe
```

## 4. Menu Options

1. **Insert Line:** Inserts a new line at the specified position.
2. **Delete Line:** Deletes a line using its line number.
3. **Display Document:** Displays all lines stored in the editor.
4. **Save File:** Saves the document into a text file.
5. **Load File:** Loads the contents of a previously saved text file.
6. **Search Word:** Searches for a word and displays the matching line number.
7. **Count Lines and Words:** Counts the total number of lines and words.
8. **Exit:** Closes the application.

## 5. Important Instructions

- Enter a valid numeric position when inserting or deleting lines.
- Enter a filename when saving or loading.
- Use option 4 to save your changes.
- Use option 5 to load a previously saved document.

## 6. Data Structure Used

A singly linked list is used to store document lines. Each node contains a character array to store one line and a pointer to the next node.