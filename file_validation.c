#include"inverted_Search.h"

void file_validation_n_file_list(Flist **f_head, char *argv[])
{
    int i = 1 , empty;
    while(argv[i] != NULL)
    {
        empty = isFileEmpty(argv[i]);
        if(empty == FILE_NOTAVAILABLE)
        {
            printf("File : %s is not available \n" , argv[i]);
            printf("Hence we are not adding that file into file linked list\n");
            i++;
            continue;
        }
        else if(empty == FILE_EMPTY)
        {
            printf("File : %s is not having any content \n" , argv[i]);
            printf("Hence we are not adding that file into file linked list\n");
            i++;
            continue;
        }
        else
        {
            int ret_val = to_create_list_of_files(f_head , argv[i]);

            if(ret_val == SUCCESS)
            {
                printf("Successfully inserted the file %s into file linked list\n", argv[i]);
            }
            else if(ret_val == REPEATATION )
            {
                printf("This file %s is repeated . Do not add that file to file linked list\n" , argv[i]);
            }
            else
            {
                printf("Failure\n");
            }
            i++;
            continue;
        }
    }
}

//fun is to check file availability and for file contents
 
int isFileEmpty(char *filename)
{
    FILE *fptr = fopen(filename , "r");
    if(fptr == NULL)
    {
        if(errno == ENOENT)
            return FILE_NOTAVAILABLE;
        return FAILURE;
    }

    fseek(fptr , 0 , SEEK_END);
    if(ftell(fptr) == 0)
    {
        fclose(fptr);
        return FILE_EMPTY;
    }

    fclose(fptr);
    return SUCCESS;
}


// fun() is to create file linked list (insert_last())

int to_create_list_of_files(Flist **f_head, char *name)
{      //.....1. TODO.........
    //check for duplicancy 

    Flist *t = *f_head;

    while (t)
    {
        if (!strcmp(t->file_name, name))
            return REPEATATION;
        t = t->link;
    }

    // Create a new node
    Flist *new = malloc(sizeof(Flist));
    if (!new)
        return FAILURE;

    strcpy(new->file_name, name);
    new->link = NULL;

    // Insert at end
    if (*f_head == NULL)
    {
        *f_head = new;
    }
    else
    {
        t = *f_head;
        while (t->link)
            t = t->link;
        t->link = new;
    }

    return SUCCESS;

}
