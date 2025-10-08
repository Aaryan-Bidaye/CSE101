#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "List.h"




//helpers

static char* my_strdup(const char* s){

	size_t n = strlen(s);
	char* p = (char*)malloc(n+1);
	
	if(!p){

		fprintf(stderr,"Out of memory\n"); 
		exit(EXIT_FAILURE);

	}
	memcpy(p, s, n+1);
	return p;
}

static int find_word(char** words, int nWords, const char* w){

	for(int i = 0; i < nWords; i++){

		if( strcmp(words[i], w) == 0){
		
			return i;

		}

	}
	return -1;
}


int main( int argc, char** argv){


	if(argc != 3){

		fprintf(stderr, "Usage: %s <input file> <output file>\n", argc?argv[0]:"Words");
        	return EXIT_FAILURE;

	}

	const char* inName = argv[1];
	const char* outName = argv[2];





	FILE* in = fopen( inName, "r");

	if(!in){

		fprintf(stderr,"Unable to open file %s\n", inName); 
		return EXIT_FAILURE;

	}



	const char* DELIMS = " \t\n\r\\\"',<.>/?;:[{]}|`~!@#$%^&*()-_=+0123456789";

	
	char** words = NULL;
	int nWords = 0;
	int cap = 0;

	char line[4096];

	while(fgets(line, sizeof(line), in)){

		char* tok = strtok(line, DELIMS);

		while(tok){

			if(tok[0] != '\0'){

				if(find_word(words, nWords, tok) < 0){

					if(nWords == cap){

						cap = cap ? cap*2 : 16;
						char** tmp = (char**)realloc(words, sizeof(char**)*cap);

						if(!tmp) {

							fprintf(stderr,"Out of memory\n"); 
							exit(EXIT_FAILURE);

						}

						words = tmp;

					}

					words[nWords++] = my_strdup(tok);
				}

			}

			tok = strtok(NULL, DELIMS);
		}



	}
	fclose(in);



	List L = newList();

	for( int i = 0; i < nWords; i++){

		int inserted = 0;

		if(length(L) == 0){

			append(L, i);
			continue;

		}


		moveFront(L);

		while(position(L) >= 0){

			int j = get(L);
			int cmp = strcmp(words[i], words[j]);
			
			if(cmp < 0){
				insertBefore(L, i);
				inserted = 1;
				break;

			}

			moveNext(L);

		}

		if(!inserted){

			append(L,i);

		}

	}


	
	FILE* out = fopen(outName,"w");
	if(!out){
	
		fprintf(stderr,"Unable to open file %s for writing\n", outName);
    		freeList(&L);
    		return EXIT_FAILURE;

	}

	fprintf(out, "(");
	int first = 1;

	for (moveFront(L); position(L) >= 0; moveNext(L)) {

		int idx = get(L);
    	
		if (!first) fprintf(out, ", ");
    	
		fprintf(out, "%d", idx);
    	
		first = 0;
	}

	fprintf(out, ")\n\n");

// Then the words in sorted order via the index list
	for (moveFront(L); position(L) >= 0; moveNext(L)) {
    
		fprintf(out, "%s\n", words[get(L)]);

	}

	fclose(out);


    	for(int i=0;i<nWords;++i) free(words[i]);
    	
	free(words);
    	freeList(&L);
    
	return EXIT_SUCCESS;

	}
	



