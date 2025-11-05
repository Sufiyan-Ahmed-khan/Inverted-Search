#include "inverted_Search.h"

void display_database(Wlist *head[])
{
    printf("\n%-10s %-15s %-15s %s\n", "[Index]", "[Word]", "[File Count]", "File Name : Word Count");
    printf("--------------------------------------------------------------------------\n");

    for (int i = 0; i < 27; i++)
    {
        if (head[i] != NULL)
        {
            print_word_count(head[i]);
        }
    }
}

int print_word_count(Wlist *head)
{
    while (head != NULL)
    {
        int index = isalpha(head->word[0]) ? tolower(head->word[0]) % 97 : 26;

        printf("[%-7d] %-15s %-15d", index, head->word, head->file_count);

        Ltable *Thead = head->Tlink;
        while (Thead)
        {
            printf(" %s : %d", Thead->file_name, Thead->word_count);
            Thead = Thead->table_link;
        }

        printf("\n");
        head = head->link;
    }

    return SUCCESS;
}
