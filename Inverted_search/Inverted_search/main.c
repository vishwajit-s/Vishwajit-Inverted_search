/*
NAME : VISHWAJIT SAWANT
BATCH ID : 25036A
DATE : 23/04/2026
PROJECT NAME : INVERTED SEARCH
DESCRIPTION : This project builds an inverted index from multiple text files, mapping each word to the files in which it appears along with its frequency. 
			  It uses hashing and linked lists for efficient storage and quick searching. The system supports creating, updating, searching, displaying, 
			  and saving the database
*/


#include "inverted.h"

int uflag = 0, cflag = 0, uflg1 = 0; // flags to track update/create status

int main(int argc, char *argv[])
{
    F_node *head = NULL; // head pointer for file linked list
    M_node *HT[27]; // hash table with 27 indices

	for(int i = 0; i < 27; i++)
	{
		HT[i] = NULL; // initialize all hash table entries to NULL
	}

    // Validate_files

	if(argc < 2) // check if command line arguments are passed
	{
		printf("Not enough CLA passed\n");
		return FAILURE; // exit if no files provided
	}

	validate_files(argv, &head); // validate and store valid files in list

    int option; // variable to store user choice
    do
    {
	printf("Select your choice among following operations:\n1. Create Database\n2. Display Database\n3. Save Database\n4. Search\n5. Update Database\n6. Exit\n\nEnter your choice : ");

	scanf("%d", &option); // read user option

	switch (option)
	{
	    case 1:
    	if (cflag == 1 || uflag == 1) // check if database already created/updated
    	{
        	printf("ERROR: Database already created\n");
    	}
    	else
    	{
        	create_database(HT, head); // create inverted index database
        	cflag = 1; // set create flag
    	}
    	break;

	    case 2:
		display_database(HT); // display database contents
		break;

	    case 3:
		save_database(HT); // save database to file
		break;

	    case 4:
		search_database(HT); // search for a word in database
		break;

	    case 5:
		update_database(HT, &head); // update database with new file
		uflag = 1; // set update flag
		break;

	    case 6:
		break; // exit loop

	    default:
		printf("INFO : Please enter the valid option\n"); // invalid choice
	}
    }while(option != 6); // repeat until user selects exit

    return 0; // program ends
}