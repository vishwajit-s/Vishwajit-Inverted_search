#include "inverted.h"
#include <ctype.h>

void search_database(M_node *HT[])
{
    char word[20];   // buffer to store input word

    printf("enter the word to search\n");
    scanf("%19s", word);   // read word safely (avoid overflow)

    /* Convert input word to lowercase for case-insensitive search */
    for(int i = 0; word[i]; i++)
        word[i] = tolower(word[i]);

    int index = get_index(word);   // get hash index based on first character

    M_node *m_temp = HT[index];   // pointer to main node list at that index

    /* Traverse main node list to find the word */
    while(m_temp != NULL)
    {
        /* If word matches */
        if(strcmp(m_temp->word, word) == 0)
        {
            printf("word %s is present in %d files\n",
                    m_temp->word, m_temp->file_count);

            S_node *s_temp = m_temp->sub_link;   // pointer to sub node list (files)

            /* Traverse sub nodes to display file-wise count */
            while (s_temp != NULL)
            {
                printf("-> %s : %d times\n",
                        s_temp->filename,      // file name
                        s_temp->word_count);   // frequency in that file

                s_temp = s_temp->sub_link;     // move to next file node
            }
            return;   // exit after finding the word
        }

        m_temp = m_temp->main_link;   // move to next word node
    }

    /* If word not found in database */
    printf("WORD NOT FOUND\n");
}