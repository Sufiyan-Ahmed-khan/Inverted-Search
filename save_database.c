#include "inverted_Search.h"

int save_database(Wlist *head[])
{
    char file_name[FNAME_SIZE];

    printf("Enter the file name\n");
    scanf("%s", file_name);

    FILE *fptr = fopen(file_name, "w");
    if (fptr == NULL)
    {
        perror("Error opening file to save database");
        return FAILURE;
    }

    for (int i = 0; i < 27; i++)
    {
        if (head[i] != NULL)
        {
            write_databasefile(head[i], &fptr);
        }
    }

    fclose(fptr);
    return SUCCESS;
}

// Format: #[index] : [word] : [file_count] : file_name : [word_count];
void write_databasefile(Wlist *head, FILE **databasefile)
{
    while (head)
    {
        int index;
        if (isalpha(head->word[0]))
            index = tolower(head->word[0]) % 97;  // a-z -> 0-25
        else
            index = 26;

        fprintf(*databasefile, "#%d : %s : %d", index, head->word, head->file_count);

        Ltable *temp = head->Tlink;
        while (temp)
        {
            fprintf(*databasefile, " : %s : %d", temp->file_name, temp->word_count);
            temp = temp->table_link;
        }

        fprintf(*databasefile, ";\n");  // End of entry
        head = head->link;
    }
}
