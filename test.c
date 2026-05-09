#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include "TPlib.c"


bool isEmptyLine(char *line) {
    int i=0;
    while (line[i] != '\0')
    {
        if (line[i] != ' ' && line[i] != '\t' && line[i] != '\n')  return false;
        i++;
    }
    return true;
}
int NumberParagraphs (FILE *f){
    int cpt=0, lastchar;
    char buffer[100] ;
    while (fgets(buffer, 100, f) != NULL )
    {
        lastchar = strlen(buffer) - 1;
        if (buffer[lastchar] == '\n')
        {
            if (!isEmptyLine(buffer)) cpt++;
        }
    }
    return cpt;
} 

void ReadFiles(FILE *files ,int numFILES){
    
    char filename[20];
    for (int i = 0; i < numFILES; i++) {
        printf("Enter the path of file %d: ", i + 1);
        scanf("%s", filename);
    }   
}
void openFile (FILE *files , int file){
    FILE *f;
    f = fopen (files[file-1] , "r");
}
void closeFile (FILE *files , int file){
    fclose (files[file]);
}
  

int main()
{   
    FILE *f ;
    f = fopen("in.txt", "r");
    if (f == NULL)
    {
        printf("Error opening file\n");
        return 1;
    }
    
  

   fclose(f);
    
    
    return 0;
}
