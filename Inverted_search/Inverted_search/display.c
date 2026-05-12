#include "inverted.h"

void display_database(M_node *HT[])
{
    /* Print table header */
    printf("\n%-6s %-15s %-10s %-20s %-10s\n",
           "Index", "Word", "FileCount", "FileName", "WordCount");

    /* Print separator line */
    printf("--------------------------------------------------------------------------\n");

    /* Traverse all 27 indices (a-z + special index) */
    for (int i = 0; i < 27; i++)
    {
        /* Check if any word exists at this index */
        if (HT[i] != NULL)
        {
            M_node *m_temp = HT[i];   // pointer to main node list

            /* Traverse main nodes (each word) */
            while (m_temp != NULL)
            {
                S_node *s_temp = m_temp->sub_link;  // pointer to sub node list (files)

                /* Print first file entry along with word details */
                if (s_temp != NULL)
                {
                    printf("%-6d %-15s %-10d %-20s %-10d\n",
                           i,                      // index in hash table
                           m_temp->word,           // word
                           m_temp->file_count,     // number of files containing word
                           s_temp->filename,       // first file name
                           s_temp->word_count);    // word frequency in that file

                    s_temp = s_temp->sub_link;     // move to next file node
                }

                /* Print remaining file entries (same word) */
                while (s_temp != NULL)
                {
                    printf("%-6s %-15s %-10s %-20s %-10d\n",
                           "", "", "",             // skip repeated columns (index, word, file count)
                           s_temp->filename,       // next file name
                           s_temp->word_count);    // word frequency

                    s_temp = s_temp->sub_link;     // move to next file node
                }

                /* Move to next word (main node) */
                m_temp = m_temp->main_link;
            }
        }
    }
}