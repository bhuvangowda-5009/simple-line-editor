
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>
#include <errno.h>

#define MAX_LINES 100
#define MAX_LENGTH 200
#define MAX_FILENAME 100

char lines[MAX_LINES][MAX_LENGTH];
int lineCount = 0;
char fileName[MAX_FILENAME];

// Read input safely
int readInput(char str[], int size) {
    if (fgets(str, size, stdin) == NULL) {
        return 0;
    }

    size_t len = strlen(str);

    if (len > 0 && str[len - 1] == '\n') {
        str[len - 1] = '\0';
    } else if (!feof(stdin)) {
        int ch;
        while ((ch = getchar()) != '\n' && ch != EOF);
        printf("Input is too long!\n");
        return -1;
    }

    return 1;
}

// Read an integer
int readNumber(const char prompt[], int *number) {
    char input[MAX_LENGTH];
    char *end;
    long value;

    printf("%s", prompt);

    if (readInput(input, sizeof(input)) != 1) {
        return 0;
    }

    errno = 0;
    value = strtol(input, &end, 10);

    while (isspace((unsigned char)*end)) {
        end++;
    }

    if (end == input || *end != '\0' || errno != 0 ||
        value < 0 || value > 2147483647L) {
        return 0;
    }

    *number = (int)value;
    return 1;
}

// Check filename extension
int validFileName(const char name[]) {
    size_t len = strlen(name);

    if (len < 5 || len >= MAX_FILENAME) {
        return 0;
    }

    if (strchr(name, '/') != NULL ||
        strchr(name, '\\') != NULL ||
        strchr(name, ':') != NULL) {
        return 0;
    }

    return strcmp(name + len - 4, ".txt") == 0;
}

// Insert a line
void insertLine() {
    int position;
    char newLine[MAX_LENGTH];

    if (lineCount >= MAX_LINES) {
        printf("Document is full!\n");
        return;
    }

    if (!readNumber("Enter line number: ", &position)) {
        printf("Invalid number!\n");
        return;
    }

    if (position < 1 || position > lineCount + 1) {
        printf("Invalid position! Valid range: 1 to %d\n",
               lineCount + 1);
        return;
    }

    printf("Enter text: ");

    if (readInput(newLine, MAX_LENGTH) != 1) {
        return;
    }

    for (int i = lineCount; i >= position; i--) {
        strcpy(lines[i], lines[i - 1]);
    }

    strcpy(lines[position - 1], newLine);
    lineCount++;

    printf("Line inserted successfully!\n");
}

// Delete a line
void deleteLine() {
    int position;

    if (lineCount == 0) {
        printf("Document is empty!\n");
        return;
    }

    if (!readNumber("Enter line number to delete: ", &position)) {
        printf("Invalid number!\n");
        return;
    }

    if (position < 1 || position > lineCount) {
        printf("Invalid line number!\n");
        return;
    }

    for (int i = position - 1; i < lineCount - 1; i++) {
        strcpy(lines[i], lines[i + 1]);
    }

    lineCount--;

    printf("Line deleted successfully!\n");
}

// Display document
void displayLines() {
    if (lineCount == 0) {
        printf("\nDocument is empty!\n");
        return;
    }

    printf("\n========== DOCUMENT ==========\n");

    for (int i = 0; i < lineCount; i++) {
        printf("%d. %s\n", i + 1, lines[i]);
    }

    printf("==============================\n");
    printf("Total lines: %d\n", lineCount);
}

// Save document to selected file
void saveFile() {
    FILE *fp = fopen(fileName, "w");

    if (fp == NULL) {
        printf("Unable to save the file!\n");
        return;
    }

    for (int i = 0; i < lineCount; i++) {
        if (fprintf(fp, "%s\n", lines[i]) < 0) {
            printf("Error writing file!\n");
            fclose(fp);
            return;
        }
    }

    if (fclose(fp) != 0) {
        printf("Error closing file!\n");
        return;
    }

    printf("Document saved successfully to %s!\n", fileName);
}

// Load document from selected file
void loadFile() {
    FILE *fp = fopen(fileName, "r");
    char temp[MAX_LINES][MAX_LENGTH];
    char buffer[MAX_LENGTH];
    int count = 0;
    int ch;
    int extraLines = 0;
    int longLines = 0;

    if (fp == NULL) {
        printf("File does not exist. Starting with an empty document.\n");
        lineCount = 0;
        return;
    }

    while (count < MAX_LINES) {
        int i = 0;
        int tooLong = 0;

        while ((ch = fgetc(fp)) != EOF && ch != '\n') {
            if (i < MAX_LENGTH - 1) {
                buffer[i++] = (char)ch;
            } else {
                tooLong = 1;
            }
        }

        if (ch == EOF && i == 0 && !tooLong) {
            break;
        }

        if (tooLong) {
            longLines++;
            if (ch == EOF) {
                break;
            }
            continue;
        }

        buffer[i] = '\0';

        strcpy(temp[count], buffer);
        count++;

        if (ch == EOF) {
            break;
        }
    }

    // Check whether more lines exist
    if (count == MAX_LINES) {
        while ((ch = fgetc(fp)) != EOF) {
            if (ch == '\n') {
                extraLines++;
            }
        }
    }

    fclose(fp);

    for (int i = 0; i < count; i++) {
        strcpy(lines[i], temp[i]);
    }

    lineCount = count;

    printf("Document loaded from %s!\n", fileName);
    printf("Total lines loaded: %d\n", lineCount);

    if (longLines > 0) {
        printf("Warning: %d overlong lines were skipped.\n", longLines);
    }

    if (extraLines > 0) {
        printf("Warning: Additional lines exceeded the limit.\n");
    }
}

// Search for a word or phrase
void searchWord() {
    char word[MAX_LENGTH];
    int found = 0;

    if (lineCount == 0) {
        printf("Document is empty!\n");
        return;
    }

    printf("Enter word or phrase to search: ");

    if (readInput(word, MAX_LENGTH) != 1 || strlen(word) == 0) {
        printf("Invalid search text!\n");
        return;
    }

    for (int i = 0; i < lineCount; i++) {
        if (strstr(lines[i], word) != NULL) {
            printf("Found at line %d: %s\n", i + 1, lines[i]);
            found = 1;
        }
    }

    if (!found) {
        printf("Word or phrase not found!\n");
    }
}

// Find and replace a word or phrase
void findReplace() {
    char search[MAX_LENGTH];
    char replacement[MAX_LENGTH];
    char temp[MAX_LENGTH];
    int found = 0;

    if (lineCount == 0) {
        printf("Document is empty!\n");
        return;
    }

    printf("Enter word or phrase to find: ");

    if (readInput(search, MAX_LENGTH) != 1 ||
        strlen(search) == 0) {
        printf("Invalid search text!\n");
        return;
    }

    printf("Enter replacement text: ");

    if (readInput(replacement, MAX_LENGTH) != 1) {
        return;
    }

    for (int i = 0; i < lineCount; i++) {
        char *current = lines[i];
        char *match;
        size_t used = 0;
        size_t searchLen = strlen(search);
        size_t replaceLen = strlen(replacement);
        int overflow = 0;

        temp[0] = '\0';

        while ((match = strstr(current, search)) != NULL) {
            size_t prefixLen = (size_t)(match - current);

            if (used + prefixLen + replaceLen >= MAX_LENGTH) {
                overflow = 1;
                break;
            }

            memcpy(temp + used, current, prefixLen);
            used += prefixLen;

            memcpy(temp + used, replacement, replaceLen);
            used += replaceLen;

            current = match + searchLen;
        }

        if (overflow) {
            printf("Replacement too long for line %d. Skipped.\n",
                   i + 1);
            continue;
        }

        size_t remaining = strlen(current);

        if (used + remaining >= MAX_LENGTH) {
            printf("Replacement too long for line %d. Skipped.\n",
                   i + 1);
            continue;
        }

        memcpy(temp + used, current, remaining);
        used += remaining;
        temp[used] = '\0';

        if (strcmp(temp, lines[i]) != 0) {
            strcpy(lines[i], temp);
            printf("Replaced text in line %d.\n", i + 1);
            found++;
        }
    }

    if (found == 0) {
        printf("No matching text found or replaced.\n");
    } else {
        printf("Replacement completed in %d line(s)!\n", found);
    }
}

// Display document statistics
void documentStats() {
    int wordCount = 0;

    for (int i = 0; i < lineCount; i++) {
        int inWord = 0;

        for (int j = 0; lines[i][j] != '\0'; j++) {
            if (isspace((unsigned char)lines[i][j])) {
                inWord = 0;
            } else if (!inWord) {
                wordCount++;
                inWord = 1;
            }
        }
    }

    printf("\n======= DOCUMENT STATISTICS =======\n");
    printf("Total lines : %d\n", lineCount);
    printf("Total words : %d\n", wordCount);
    printf("===================================\n");
}

// Main function
int main() {
    int choice;

    printf("====================================\n");
    printf("       COMMAND LINE LINE EDITOR     \n");
    printf("====================================\n");

    // Ask filename at startup
    while (1) {
        printf("Enter .txt file name: ");

        if (readInput(fileName, MAX_FILENAME) != 1) {
            printf("Invalid filename input!\n");
            continue;
        }

        if (validFileName(fileName)) {
            break;
        }

        printf("Please enter a valid filename ending in .txt\n");
    }

    // Load selected document
    loadFile();

    while (1) {
        printf("\n========== EDITOR MENU ==========\n");
        printf("Current file: %s\n", fileName);
        printf("1. Insert Line\n");
        printf("2. Delete Line\n");
        printf("3. Display Document\n");
        printf("4. Save Document\n");
        printf("5. Load Document\n");
        printf("6. Search Word\n");
        printf("7. Exit\n");
        printf("8. Find and Replace\n");
        printf("9. Document Statistics\n");
        printf("=================================\n");

        if (!readNumber("Enter your choice: ", &choice)) {
            printf("Invalid input! Enter a number.\n");
            continue;
        }

        switch (choice) {
            case 1:
                insertLine();
                break;

            case 2:
                deleteLine();
                break;

            case 3:
                displayLines();
                break;

            case 4:
                saveFile();
                break;

            case 5:
                loadFile();
                break;

            case 6:
                searchWord();
                break;

            case 7:
                printf("Exiting Line Editor. Goodbye!\n");
                return 0;

            case 8:
                findReplace();
                break;

            case 9:
                documentStats();
                break;

            default:
                printf("Invalid choice! Select 1 to 9.\n");
        }
    }

    return 0;
}
