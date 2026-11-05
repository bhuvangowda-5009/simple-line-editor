
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// Structure of a linked list node
struct Node
{
    char data[200];
    struct Node *next;
};

// Head pointer
struct Node *head = NULL;

// Create a new node
struct Node* createNode(char text[])
{
    struct Node *newNode;

    newNode = (struct Node*)malloc(sizeof(struct Node));

    if (newNode == NULL)
    {
        printf("Memory allocation failed!\n");
        return NULL;
    }

    strcpy(newNode->data, text);
    newNode->next = NULL;

    return newNode;
}

// Insert a line at a given position
void insertLine(int position, char text[])
{
    if (position <= 0)
    {
        printf("Invalid position!\n");
        return;
    }

    struct Node *newNode = createNode(text);

    if (newNode == NULL)
        return;

    // Insert at beginning
    if (position == 1)
    {
        newNode->next = head;
        head = newNode;
    }
    else
    {
        struct Node *temp = head;

        for (int i = 1; i < position - 1 && temp != NULL; i++)
        {
            temp = temp->next;
        }

        if (temp == NULL)
        {
            printf("Invalid position!\n");
            free(newNode);
            return;
        }

        newNode->next = temp->next;
        temp->next = newNode;
    }

    printf("Line inserted successfully!\n");
}

// Delete a line
void deleteLine(int position)
{
    if (head == NULL)
    {
        printf("Document is empty!\n");
        return;
    }

    if (position <= 0)
    {
        printf("Invalid position!\n");
        return;
    }

    struct Node *temp;

    // Delete first node
    if (position == 1)
    {
        temp = head;
        head = head->next;

        free(temp);

        printf("Line deleted successfully!\n");
        return;
    }

    struct Node *prev = head;

    for (int i = 1; i < position - 1 && prev != NULL; i++)
    {
        prev = prev->next;
    }

    if (prev == NULL || prev->next == NULL)
    {
        printf("Invalid line number!\n");
        return;
    }

    temp = prev->next;
    prev->next = temp->next;

    free(temp);

    printf("Line deleted successfully!\n");
}

// Display all lines
void displayDocument()
{
    struct Node *temp = head;
    int line = 1;

    if (head == NULL)
    {
        printf("Document is empty!\n");
        return;
    }

    printf("\n====== DOCUMENT ======\n");

    while (temp != NULL)
    {
        printf("%d. %s\n", line, temp->data);

        temp = temp->next;
        line++;
    }

    printf("======================\n");
}

// Save document to a file
void saveFile(char filename[])
{
    FILE *fp = fopen(filename, "w");

    if (fp == NULL)
    {
        printf("Unable to save file!\n");
        return;
    }

    struct Node *temp = head;

    while (temp != NULL)
    {
        fprintf(fp, "%s\n", temp->data);
        temp = temp->next;
    }

    fclose(fp);

    printf("File saved successfully!\n");
}

// Load document from a file
void loadFile(char filename[])
{
    FILE *fp = fopen(filename, "r");

    if (fp == NULL)
    {
        printf("File not found!\n");
        return;
    }

    struct Node *temp;

    // Clear existing document
    while (head != NULL)
    {
        temp = head;
        head = head->next;
        free(temp);
    }

    char text[200];

    while (fgets(text, sizeof(text), fp) != NULL)
    {
        text[strcspn(text, "\n")] = '\0';

        // Append node at the end
        struct Node *newNode = createNode(text);

        if (newNode == NULL)
        {
            fclose(fp);
            return;
        }

        if (head == NULL)
        {
            head = newNode;
        }
        else
        {
            temp = head;

            while (temp->next != NULL)
            {
                temp = temp->next;
            }

            temp->next = newNode;
        }
    }

    fclose(fp);

    printf("File loaded successfully!\n");
}

// Search for a word
void searchWord(char word[])
{
    struct Node *temp = head;
    int line = 1;
    int found = 0;

    while (temp != NULL)
    {
        if (strstr(temp->data, word) != NULL)
        {
            printf("Found at line %d: %s\n", line, temp->data);
            found = 1;
        }

        temp = temp->next;
        line++;
    }

    if (found == 0)
    {
        printf("Word not found!\n");
    }
}

// Count lines and words
void countWords()
{
    struct Node *temp = head;

    int lines = 0;
    int words = 0;
    int insideWord;

    while (temp != NULL)
    {
        lines++;
        insideWord = 0;

        for (int i = 0; temp->data[i] != '\0'; i++)
        {
            if (isspace((unsigned char)temp->data[i]))
            {
                insideWord = 0;
            }
            else if (insideWord == 0)
            {
                words++;
                insideWord = 1;
            }
        }

        temp = temp->next;
    }

    printf("Total lines: %d\n", lines);
    printf("Total words: %d\n", words);
}

// Free all allocated memory
void freeList()
{
    struct Node *temp;

    while (head != NULL)
    {
        temp = head;
        head = head->next;

        free(temp);
    }
}

// Main function
int main()
{
    int choice;
    int position;

    char text[200];
    char filename[100];

    while (1)
    {
        printf("\n===== SIMPLE LINE EDITOR =====\n");

        printf("1. Insert Line\n");
        printf("2. Delete Line\n");
        printf("3. Display Document\n");
        printf("4. Save File\n");
        printf("5. Load File\n");
        printf("6. Search Word\n");
        printf("7. Count Lines and Words\n");
        printf("8. Exit\n");

        printf("\nEnter your choice: ");

        if (scanf("%d", &choice) != 1)
        {
            printf("Invalid input!\n");

            int ch;
            while ((ch = getchar()) != '\n' && ch != EOF);

            continue;
        }

        switch (choice)
        {
            case 1:
                printf("Enter position: ");

                if (scanf("%d", &position) != 1)
                {
                    printf("Invalid position!\n");
                    int ch;
                    while ((ch = getchar()) != '\n' && ch != EOF);
                    break;
                }
                
                printf("Enter text: ");

                getchar();

                if (fgets(text, sizeof(text), stdin) == NULL)
                    break;

                text[strcspn(text, "\n")] = '\0';

                insertLine(position, text);
                break;

            case 2:
                printf("Enter line number: ");

                if (scanf("%d", &position) != 1)
                {
                    printf("Invalid line number!\n");
                    int ch;
                    while ((ch = getchar()) != '\n' && ch != EOF);
                    break;
                }

                deleteLine(position);
                break;

            case 3:
                displayDocument();
                break;

            case 4:
                printf("Enter filename: ");
                scanf("%99s", filename);

                saveFile(filename);
                break;

            case 5:
                printf("Enter filename: ");
                scanf("%99s", filename);

                loadFile(filename);
                break;

            case 6:
                printf("Enter word: ");
                scanf("%199s", text);

                searchWord(text);
                break;

            case 7:
                countWords();
                break;

            case 8:
                freeList();

                printf("Exiting editor. Goodbye!\n");

                return 0;

            default:
                printf("Invalid choice!\n");
        }
    }
}
