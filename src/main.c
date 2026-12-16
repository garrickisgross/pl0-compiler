#include <sys/stat.h>
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#include "headers/print.h"
#include "headers/errors.h"
#include "headers/types.h"



/*
 * pl0c -- PL/0 compiler.
 *
 * program	= block "." .
 * block	= [ "const" ident "=" number { "," ident "=" number } ";" ]
 *		  [ "var" ident { "," ident } ";" ]
 *		  { "procedure" ident ";" block ";" } statement .
 * statement	= [ ident ":=" expression
 *		  | "call" ident
 *		  | "begin" statement { ";" statement } "end"
 *		  | "if" condition "then" statement
 *		  | "while" condition "do" statement ] .
 * condition	= "odd" expression
 *		| expression ( "=" | "#" | "<" | ">" ) expression .
 * expression	= [ "+" | "-" ] term { ( "+" | "-" ) term } .
 * term		= factor { ( "*" | "/" ) factor } .
 * factor	= ident
 *		| number
 *		| "(" expression ")" .
 */

char *raw;
BuildContext ctx;

void parse(){
	printf("TODO: IMPLEMENT PARSER");
	return;
}

int read_in(char *filename, BuildContext ctx){
	int fd;
	struct stat st;


	// Missing Extension
	if (strrchr(filename, '.') == NULL){
		print_err(FILE_DOESNT_HAVE_PROPER_EXTENSION_ERROR, ctx);
		return FILE_DOESNT_HAVE_PROPER_EXTENSION_ERROR;
	}

	// Missing Correct Extension
	if (!!strcmp(strrchr(filename, '.'), ".pl0")){
		print_err(FILE_DOESNT_HAVE_PROPER_EXTENSION_ERROR, ctx);
		return FILE_DOESNT_HAVE_PROPER_EXTENSION_ERROR;
	}

	// Attempt to open file
	if ((fd = open(filename, O_RDONLY)) == -1){
		print_err(COULD_NOT_OPEN_FILE_ERROR, ctx);
		return COULD_NOT_OPEN_FILE_ERROR;
	}

	// Get File Size
	if (fstat(fd, &st) == -1){
		print_err(COULD_NOT_GET_FILE_SIZE_ERROR, ctx);
		return COULD_NOT_GET_FILE_SIZE_ERROR;
	}


	// Allocate memory for for file
	if ((raw == malloc(st.st_size + 1)) == NULL){
		print_err(COULD_NOT_ALLOCATE_MEMORY_FOR_FILE_ERROR, ctx);
		return COULD_NOT_ALLOCATE_MEMORY_FOR_FILE_ERROR;
	}

	// Read in file
	if (read(fd, raw, st.st_size) != st.st_size){
		print_err(COULD_NOT_READ_FILE_ERROR, ctx);
		return COULD_NOT_READ_FILE_ERROR;
	}

	raw[st.st_size] = '\0';

	(void) close(fd);

	return 0;

}


int main (int argc, char *argv[]){

	ctx.status = "Processing Arguments";


	if (argc != 2){
		print_err(NO_FILE_PROVIDED_ERROR, ctx);
		return NO_FILE_PROVIDED_ERROR;
	}

	char *file_name = argv[1];

	ctx.status = "Reading File Into Memory";

	int x = read_in(file_name, ctx);
	if (x != 0) {
		return x;
	}

	char *startp = raw;


	parse();

	free(startp);

	return 0;

}




