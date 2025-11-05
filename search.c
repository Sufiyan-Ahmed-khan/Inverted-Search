#include "inverted_Search.h"

int search(Wlist *head, char *word)
{
    if (head == NULL)
    {
        printf("List is empty\n");
        return FAILURE;
    }

    while (head)
    {
        if (strcmp(head->word, word) == 0)
        {
            printf("Word '%s' is present in %d file/s\n", word, head->file_count);

            Ltable *Thead = head->Tlink;

            while (Thead)
            {
                printf("  In file: %s - %d time(s)\n", Thead->file_name, Thead->word_count);
                Thead = Thead->table_link;
            }

            return SUCCESS;
        }
        head = head->link;
    }

    printf("Search word '%s' not found.\n", word);
    return FAILURE;
}
