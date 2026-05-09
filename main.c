#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include "TPlib.h"
#include "menu.h"
#include "operations.h"



int main() {
    int choice = -1;
    int numFiles = 0;
    bool filesLoaded = false;
    char **files = NULL; 

    do {
        choice = MainMenu();
        switch (choice) {
        case 1:
        {
            loadfiles(&files, &numFiles);
            filesLoaded = true;
            break;
        }

        case 2:
        {
            if (!filesLoaded) {
                printf("Please load the files first (option 1).\n");
                break;
            }
            int choiceFiles = operation_menu();
            switch (choiceFiles) {

            case 1: //Same file
            {
                int fileIndex = ChooseFile(files, numFiles) - 1;
                int count = NumberParagraphs(files[fileIndex]);
                printf("File has %d paragraphs\n", count);
                
                int pa = 0, pb = 0;
                chooseParagraphs(count, &pa, &pb);

                Pointer_TNode paragraphA = NULL;
                Pointer_TNode paragraphB = NULL;

                
                paragraphA = insertsentenceByPos( files[fileIndex] , pa);
                paragraphB = insertsentenceByPos( files[fileIndex], pb);
                 
                
                int op = select_operation();
                Pointer_TNode result = NULL;
                switch (op) {
                    case 1: result = Union(paragraphA, paragraphB);        
                            printf("\n\n\n A ∪ B = {");    
                            break;
                    case 2: result = Intersection(paragraphA, paragraphB); 
                            printf("\n\n\nA ∩ B = {");
                            break;
                    case 3: result = Difference(paragraphA, paragraphB);   
                            printf("\n\n\n A \\ B = {");   
                            break;
                }
                inorder(result);
                printf("}\n\n");
                SaveResult(result);
                
                //Free the memory
                FreeTree(paragraphA);
                FreeTree(paragraphB);
                FreeTree(result);
                break;
            }

            case 2: // different files
            {
                int fileA = 0, fileB = 0;
                chooseFiles(numFiles, &fileA, &fileB);
                
                //to get the index
                fileA--; 
                fileB--;  

                //Ask for level
                int level;
                level_menu(&level);

                Pointer_TNode treeA = NULL, treeB = NULL;

                switch (level) {

                case 1: //sentences 
                {   
                    treeA = insertsentence(files[fileA]);
                    treeB = insertsentence(files[fileB]); 
                    break;
                }

                case 2: //paragraphs
                {
                    treeA = insertparag(files[fileA]);
                    treeB = insertparag(files[fileB]);
                    break;
                }

                case 0: break;
                default: printf("Invalid choice!\n");
                }

                if (treeA != NULL && treeB != NULL) {

                    int op = select_operation();
                    Pointer_TNode result = NULL;
                    switch (op) {
                        case 1: 
                            result = Union(treeA, treeB);        
                            printf("\n\n\n A ∪ B = {");      
                            break;
                        case 2: 
                            result = Intersection(treeA, treeB); 
                            printf("\n\n\nA ∩ B = {");
                            break;
                        case 3: 
                            result = Difference(treeA, treeB);   
                            printf("\n\n\n A \\ B = {");  
                            break;
                    }
                    inorder(result);
                    printf(" }\n\n\n");

                    //Ask the user if he wants to save the result
                    SaveResult(result);

                    //Free the memory
                    FreeTree(treeA);
                    FreeTree(treeB);
                    FreeTree(result);
                }
                break;
            }

            case 0: break;
            default: printf("Invalid choice!\n");
            }
            break;
        }

        case 0:
            printf("Exiting. Goodbye!\n");
            break;

        default:
            printf("Invalid choice!\n");
            break;
        }
    } while (choice != 0);
    
    //Free the memory
    for (int i = 0; i < numFiles; i++)
        free(files[i]);
    free(files);

    return 0;
}
