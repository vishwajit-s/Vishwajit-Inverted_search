#include "inverted.h"

void save_database(M_node *HT[])
{
    char f_name[20]; // to store output file name

    printf("Enter a filename: ");
    scanf("%s", f_name); // read file name from user

    // Check .txt extension
    if (strstr(f_name, ".txt") == NULL) // verify .txt file
    {
        printf("Invalid file\n");
        return; // exit if invalid extension
    }

    FILE *fptr = fopen(f_name, "w"); // open file in write mode
    if (fptr == NULL) // check if file created successfully
    {
        printf("ERROR: Unable to create file\n");
        return; // exit on failure
    }

    for (int i = 0; i < 27; i++) // traverse hash table
    {
        if (HT[i] != NULL) // check if index has data
        {
            M_node *m_temp = HT[i]; // pointer to main node

            while (m_temp != NULL) // traverse main nodes
            {
                fprintf(fptr, "#%d;%s;%d;", i, m_temp->word, m_temp->file_count); // write index, word, file count

                S_node *s_temp = m_temp->sub_link; // pointer to sub nodes

                while (s_temp != NULL) // traverse sub nodes
                {
                    fprintf(fptr, "%s;%d;", s_temp->filename, s_temp->word_count); // write file name and word count
                    s_temp = s_temp->sub_link; // move to next sub node
                }
                fprintf(fptr,"#\n"); // mark end of one word entry
                m_temp = m_temp->main_link; // move to next main node
            }
        }
    }

    fclose(fptr); // close file

    printf("INFO: Database saved successfully in %s\n", f_name); // success message
}