#include "inverted_Search.h"

char *fname;  // used globally by update_link_table()

// Function to create the full word database from all files
void create_database(Flist *f_head, Wlist *head[])
{
    while (f_head)
    {
        read_datafile(f_head, head, f_head->file_name);
        f_head = f_head->link;
    }
}

// Reads a file and updates the word list
Wlist *read_datafile(Flist *file, Wlist *head[], char *filename)
{
    fname = filename;

    FILE *fptr = fopen(filename, "r");
    if (fptr == NULL)
    {
        printf("Failed to open file: %s\n", filename);
        return NULL;
    }

    char word[WORD_SIZE];

    while (fscanf(fptr, "%s", word) != EOF)
    {
        int flag = 1;
        int index;

        // Hash based on first character
        if (isalpha(word[0]))
            index = tolower(word[0]) - 'a';  // 0 to 25
        else
            index = 26;  // Non-alphabetic

        if (head[index] != NULL)
        {
            Wlist *temp = head[index];
            while (temp)
            {
                if (!strcmp(temp->word, word))
                {
                    update_word_count(&temp, filename);
                    flag = 0;
                    break;
                }
                temp = temp->link;
            }
        }

        if (flag == 1)
        {
            insert_at_last(&head[index], word);
        }
    }

    fclose(fptr);
    return NULL;
}

// Update word count if file matches; else create new Ltable node
int update_word_count(Wlist **head, char *file_name)
{
    Ltable *temp = (*head)->Tlink;

    while (temp)
    {
        if (strcmp(temp->file_name, file_name) == 0)
        {
            temp->word_count++;
            return SUCCESS;
        }
        temp = temp->table_link;
    }

    // File not found — create new Ltable node
    Ltable *new = malloc(sizeof(Ltable));
    if (new == NULL)
        return FAILURE;

    new->word_count = 1;
    strcpy(new->file_name, file_name);
    new->table_link = NULL;

    if ((*head)->Tlink == NULL)
    {
        (*head)->Tlink = new;
    }
    else
    {
        temp = (*head)->Tlink;
        while (temp->table_link)
            temp = temp->table_link;
        temp->table_link = new;
    }

    (*head)->file_count++;
    return SUCCESS;
}
