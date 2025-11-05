/**************************************************************
 *  Project Title : Inverted Search Engine
 *  Done by       : Sufiyan Ahmed Khan
 *  Batch         : ECEP 25001
 *  Reg No.       : 25001_015
 **************************************************************/



 #include "inverted_Search.h"

int main(int argc, char *argv[])
{
    system("clear");
    Wlist *head[27] = {NULL};

    if (argc <= 1)
    {
        printf("Enter the valid number of arguments.\n");
        printf("./Slist.exe file1.txt file2.txt ...\n");
        return 0;
    }

    Flist *f_head = NULL;

    file_validation_n_file_list(&f_head, argv);

    if (f_head == NULL)
    {
        printf("No files added to file linked list\n");
        printf("Hence process got terminated\n");
        return 1;
    }

    int choice;
    char word[WORD_SIZE];

    while (1)
    {
        printf("\nSelect your choice among following options:\n");
        printf("1. Create DATABASE\n");
        printf("2. Display DATABASE\n");
        printf("3. Update DATABASE\n");
        printf("4. Search Word\n");
        printf("5. Save DATABASE\n");
        printf("0. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice)
        {
            case 1:
                create_database(f_head, head);
                break;

            case 2:
                display_database(head);
                break;

            case 3:
                update_database(head, &f_head);
                break;

            case 4:
                printf("Enter the word to search: ");
                scanf("%s", word);
                {
                    int index = isalpha(word[0]) ? tolower(word[0]) % 97 : 26;
                    search(head[index], word);
                }
                break;

            case 5:
                save_database(head);
                break;

            case 0:
                printf("Exiting program.\n");
                return 0;

            default:
                printf("Invalid choice. Try again.\n");
        }
    }

    return 0;
}
/**************************************************************
 *                       DOCUMENTATION
 *  -----------------------------------------------------------
 *  Problem Statement:
 *      Design and implement a file-based Inverted Search Engine.
 *      The program should:
 *        - Accept multiple text files as input.
 *        - Read and index all unique words.
 *        - Maintain for each word:
 *             - The number of files it appears in.
 *             - The count of occurrences per file.
 *        - Provide options to:
 *             - Create the database.
 *             - Display the database.
 *             - Update with new files.
 *             - Search a word.
 *             - Save the database to a file.
 *
 *  Description:
 *      This project builds a mini search engine using C that helps
 *      retrieve and manage word frequency across files using
 *      linked lists and hashing for indexing.
 **************************************************************/
