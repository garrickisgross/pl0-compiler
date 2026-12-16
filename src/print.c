#include <stdio.h>
#include "headers/print.h"
#include "headers/types.h"


void print_err(STATUS err_no, BuildContext ctx){
	
	printf("Error %s.\n\n", ctx.status);
	switch (err_no){
		case NO_FILE_PROVIDED_ERROR:
			printf(RED "ERROR: " RESET "No file provided.\t\t");
			printf(BOLD_YL "Usage: " RESET "pl0 <file>.pl0\n");
			break;

		case FILE_DOESNT_HAVE_PROPER_EXTENSION_ERROR:
			printf(RED "ERROR: " RESET "Provided File does not have proper extension. \t\t");
			printf(BOLD_YL "Usage: " RESET "pl0 <file>.pl0 \n");
			break;

		case COULD_NOT_OPEN_FILE_ERROR:
			printf(RED "ERROR: " RESET "Error opening provided file.\t\t");
			printf(BOLD_YL "Help: " RESET "Check provided path for typos, or that file exists.");
			break;

		case COULD_NOT_GET_FILE_SIZE_ERROR:
			printf(RED "ERROR: " RESET "Error getting size of file.\t\t");
			printf(BOLD_YL "Help: " RESET "Check permissions?");
			break;

		case COULD_NOT_ALLOCATE_MEMORY_FOR_FILE_ERROR:
			printf(RED "ERROR: " RESET "Error allocating memory to process file.\t\t");
			printf(BOLD_YL "Help: " RESET "IDK. I called malloc.");
			break;

		default:
			break;
			

		
	}

	printf("\n\n");
}