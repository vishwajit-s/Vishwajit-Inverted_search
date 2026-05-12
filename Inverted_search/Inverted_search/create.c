#include "inverted.h"
#include <ctype.h>   // for tolower()

void create_database(M_node *HT[], F_node *head)
{
    F_node *f_temp = head;   // pointer to traverse file linked list

    /* Traverse each file in file list */
    while (f_temp != NULL)
    {
        FILE *fptr = fopen(f_temp->f_name, "r");   // open file in read mode

        /* Check if file opened successfully */
        if (fptr == NULL)
        {
            printf("ERROR: Unable to open %s\n", f_temp->f_name);
            f_temp = f_temp->link;   // move to next file
            continue;                // skip current file
        }

        char word[25];   // buffer to store each word from file

        /* Read words one by one from file */
        while (fscanf(fptr, "%24s", word) != EOF)   // avoid overflow
        {
            /* Convert word to lowercase (case-insensitive indexing) */
            for(int i = 0; word[i]; i++)
                word[i] = tolower(word[i]);

            int index = get_index(word);   // get hash index based on first character

            M_node *m_temp = HT[index];   // pointer to main node list
            M_node *m_prev = NULL;        // previous main node

            /* Search for word in main node list */
            while (m_temp != NULL && strcmp(m_temp->word, word) != 0)
            {
                m_prev = m_temp;                  // update previous node
                m_temp = m_temp->main_link;       // move to next main node
            }

            /* Case 1: Word not found → create new main node */
            if (m_temp == NULL)
            {
                M_node *m_new = malloc(sizeof(M_node));   // allocate main node
                S_node *s_new = malloc(sizeof(S_node));   // allocate sub node

                /* Check memory allocation */
                if(m_new == NULL || s_new == NULL)
                {
                    printf("Memory allocation failed\n");
                    fclose(fptr);
                    return;
                }

                /* Initialize main node */
                strcpy(m_new->word, word);
                m_new->file_count = 1;
                m_new->main_link = NULL;

                /* Initialize sub node (first file entry) */
                strcpy(s_new->filename, f_temp->f_name);
                s_new->word_count = 1;
                s_new->sub_link = NULL;

                m_new->sub_link = s_new;   // link sub node to main node

                /* Insert main node into hash table */
                if (m_prev == NULL)
                    HT[index] = m_new;           // insert at head
                else
                    m_prev->main_link = m_new;   // insert at end
            }
            else
            {
                /* Case 2: Word found → check sub list (files) */
                S_node *s_temp = m_temp->sub_link;   // sub node pointer
                S_node *s_prev = NULL;               // previous sub node

                /* Search if file already exists in sub list */
                while (s_temp != NULL && strcmp(s_temp->filename, f_temp->f_name) != 0)
                {
                    s_prev = s_temp;
                    s_temp = s_temp->sub_link;
                }

                /* File found → increment word count */
                if (s_temp != NULL)
                {
                    s_temp->word_count++;
                }
                else
                {
                    /* File not found → create new sub node */
                    S_node *s_new = malloc(sizeof(S_node));

                    if(s_new == NULL)
                    {
                        printf("Memory allocation failed\n");
                        fclose(fptr);
                        return;
                    }

                    strcpy(s_new->filename, f_temp->f_name);
                    s_new->word_count = 1;
                    s_new->sub_link = NULL;

                    /* Insert sub node */
                    if (s_prev == NULL)
                        m_temp->sub_link = s_new;   // insert at head
                    else
                        s_prev->sub_link = s_new;   // insert at end

                    m_temp->file_count++;   // increment number of files containing word
                }
            }
        }

        fclose(fptr);             // close file after processing
        f_temp = f_temp->link;    // move to next file
    }

    printf("INFO: Database created successfully\n");
}