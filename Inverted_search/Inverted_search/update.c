
#include "inverted.h"

int update_database(M_node *HT[], F_node **head)
{
    char filename[20];                 
    FILE *fp;                          
    F_node *new_file;                  

    printf("Enter a filename : ");
    scanf("%19s", filename);   //  prevent buffer overflow

    /* check .txt extension */
    if(strstr(filename, ".txt") == NULL)
    {
        printf("INFO : Not a txt file\n");
        return FAILURE;
    }

    /* check duplicate */
    if(check_duplicates(*head, filename))
    {
        printf("INFO : File already present\n");
        return FAILURE;
    }

    /* check file presence */
    fp = fopen(filename, "r");
    if(fp == NULL)
    {
        printf("INFO : File not found\n");
        return FAILURE;
    }

    /* check empty file */
    fseek(fp, 0, SEEK_END);
    if(ftell(fp) == 0)
    {
        printf("INFO : File is empty\n");
        fclose(fp);
        return FAILURE;
    }
    rewind(fp);   //  reset pointer 

    fclose(fp);

    /* insert into file list */
    insert_last(head, filename);

    /* get last node  */
    new_file = *head;
    while(new_file->link != NULL)
    {
        new_file = new_file->link;
    }

    /* update database only for this file */
    create_database(HT, new_file);  // processes only new file

    printf("INFO : Database updated successfully\n");

    return SUCCESS;
}