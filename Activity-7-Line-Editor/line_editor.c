
#include <stdio.h>
#include <string.h>

#define MAX_LINES 100
#define MAX_LENGTH 200

char lines[MAX_LINES][MAX_LENGTH];
int lineCount = 0;

// Function declarations
void insertLine();
void deleteLine();
void displayLines();
void saveFile();
void loadFile();
void searchWord();

// Insert a line
void insertLine()
{
    if (lineCount >= MAX_LINES)
    {
        printf("Editor is full!\n");
        return;
    }

    printf("Enter the line: ");
    getchar();

    fgets(lines[lineCount], MAX_LENGTH, stdin);

    lines[lineCount][strcspn(lines[lineCount], "\n")] = '\0';

    lineCount++;

    printf("Line inserted successfully!\n");
}

// Delete a line
void deleteLine()
{
    int n;

    if (lineCount == 0)
    {
        printf("No lines to delete!\n");
        return;
    }

    displayLines();

    printf("Enter line number to delete: ");
    scanf("%d", &n);

    if (n < 1 || n > lineCount)
    {
        printf("Invalid line number!\n");
        return;
    }

    for (int i = n - 1; i < lineCount - 1; i++)
    {
        strcpy(lines[i], lines[i + 1]);
    }

    lineCount--;

    printf("Line deleted successfully!\n");
}

// Display all lines
void displayLines()
{
    if (lineCount == 0)
    {
        printf("No lines available!\n");
        return;
    }

    printf("\n----- TEXT CONTENT -----\n");

    for (int i = 0; i < lineCount; i++)
    {
        printf("%d. %s\n", i + 1, lines[i]);
    }
}

// Save lines to a file
void saveFile()
{
    FILE *fp = fopen("mytext.txt", "w");

    if (fp == NULL)
    {
        printf("Unable to save file!\n");
        return;
    }

    for (int i = 0; i < lineCount; i++)
    {
        fprintf(fp, "%s\n", lines[i]);
    }

    fclose(fp);

    printf("File saved successfully!\n");
}

// Load lines from a file
void loadFile()
{
    FILE *fp = fopen("mytext.txt", "r");

    if (fp == NULL)
    {
        printf("File not found!\n");
        return;
    }

    lineCount = 0;

    while (lineCount < MAX_LINES &&
           fgets(lines[lineCount], MAX_LENGTH, fp) != NULL)
    {
        lines[lineCount][strcspn(lines[lineCount], "\n")] = '\0';

        lineCount++;
    }

    fclose(fp);

    printf("File loaded successfully!\n");
}

// Search for a word (Bonus)
void searchWord()
{
    char word[MAX_LENGTH];
    int found = 0;

    printf("Enter word to search: ");
    getchar();

    fgets(word, MAX_LENGTH, stdin);

    word[strcspn(word, "\n")] = '\0';

    for (int i = 0; i < lineCount; i++)
    {
        if (strstr(lines[i], word) != NULL)
        {
            printf("Found in line %d: %s\n", i + 1, lines[i]);
            found = 1;
        }
    }

    if (!found)
    {
        printf("Word not found!\n");
    }
}

// Main function
int main()
{
    int choice;

    do
    {
        printf("\n===== LINE EDITOR =====\n");
        printf("1. Insert a line\n");
        printf("2. Delete a line\n");
        printf("3. Display all lines\n");
        printf("4. Save to file\n");
        printf("5. Load from file\n");
        printf("6. Search for a word\n");
        printf("7. Exit\n");

        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice)
        {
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
                printf("Exiting Line Editor. Thank you!\n");
                break;

            default:
                printf("Invalid choice! Try again.\n");
        }

    } while (choice != 7);

    return 0;
}
