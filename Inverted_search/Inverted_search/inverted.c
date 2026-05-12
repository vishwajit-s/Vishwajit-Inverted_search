#include "inverted.h"

/* Function definitions */

void validate_files(char *argv[], F_node **head)
{
    int i = 1; // start from index 1 (skip program name)

    while (argv[i] != NULL) // loop through all command line arguments
    {
        // Check .txt extension
        if (strstr(argv[i], ".txt") == NULL) 
        {
            printf("THE %s FILE DO NOT HAVE .TXT EXTENSION \n",argv[i]);
            i++; // move to next file
            continue; // skip current file
        }

        //check file exist or not
        FILE *fptr = fopen(argv[i], "r"); // open file in read mode
        if (fptr == NULL)
        {
            printf("THE %s FILE DOES NOT EXIST \n", argv[i]);
            i++; // move to next file
            continue; // skip current file
        }

        //check duplicate files found or not
        if(check_duplicates(*head,argv[i]) == SUCCESS) // check if already in list
        {
            printf("DUPLICATE FOUND FOR %s FILE\n",argv[i]);
            i++; // move to next file
            continue; // skip duplicate file
        }

        //check for empty file
        fseek(fptr, 0, SEEK_END); // move pointer to end
        if (ftell(fptr) == 0) //check file size
        {
            printf("FILE %s IS EMPTY - NO DATA FOUND\n", argv[i]);
            fclose(fptr); // close file
            i++; // move to next file
            continue; // skip empty file
        }
        fclose(fptr); //close file 

        insert_last(head, argv[i]); // store valid file name in linked list
        i++; // move to next file
    }
}

int check_duplicates(F_node *head, char *f_name)
{
    F_node *temp = head; // start from head
    while(temp != NULL) // traverse list
    {
        if(strcmp(temp->f_name, f_name) == 0) //compare file names
        {
            return 1;   // duplicate found
        }
        temp = temp->link; // move to next node
    }
    return 0;   // no duplicate found
}

int insert_last(F_node **head, char *f_name)
{
    F_node *new_node = malloc(sizeof(F_node)); // allocate memory for new node
    F_node *temp = *head; // temp pointer for traversal

    if(new_node == NULL)
        return FAILURE; // return if memory allocation fails

    strcpy(new_node->f_name, f_name); // copy file name
    new_node->link = NULL; // set next pointer to NULL

    if(*head == NULL)  // if list is empty 
    {
        *head = new_node; // make new node as head
    }
    else
    {
        while(temp->link != NULL) // traverse to last node
        {
            temp = temp->link; // move to next node
        }
        temp->link = new_node; // link new node at end
    }

    return SUCCESS; // insertion successful
}

int get_index(char *word)
{
    if (word == NULL || word[0] == '\0') 
        return 26;   // return special index for empty word

    char ch = word[0]; // take first character

    if (ch >= 'A' && ch <= 'Z') // for uppercase letters
        return ch - 'A'; // map A-Z to 0-25

    if (ch >= 'a' && ch <= 'z') // for lowercase letters 
        return ch - 'a'; // map a-z to 0-25

    return 26;   // return special index for non-alphabet characters
}

void validate_up_file(char *file,F_node *head)
{
    if (strstr(file, ".txt") == NULL) // check extension
    {
        printf("THE %s FILE DO NOT HAVE .TXT EXTENSION \n",file);
        return; // invalid file
    }

    //check file exist or not
    FILE *fptr = fopen(file, "r"); // open file
    if (fptr == NULL)
    {
        printf("THE %s FILE DOES NOT EXIST \n", file);
        return; // file not found
    }

    //check duplicate files found or not
    if(check_duplicates(head,file) == SUCCESS) // check duplicate
    {
        printf("DUPLICATE FOUND FOR %s FILE\n",file);
        return; // duplicate file
    }

    //check for empty file
    fseek(fptr, 0, SEEK_END); // move pointer to end
    if (ftell(fptr) == 0) //check file size
    {
        printf("FILE %s IS EMPTY - NO DATA FOUND\n",file);
        fclose(fptr); // close file
        return; // empty file
    }
    //fclose(fptr); //close file (intentionally commented)

    // insert_last(head, file); // insertion skipped here
}