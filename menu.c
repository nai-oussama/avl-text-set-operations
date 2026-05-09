#include "menu.h"

int MainMenu() {
    int choice;
    do{
    printf("╔══════════════════════════════════════════╗\n");
    printf("║          Welcome to ADDS Lab             ║\n");
    printf("║               ESI Algiers                ║\n");
    printf("╠══════════════════════════════════════════╣\n");
    printf("║  Presented by:                           ║\n");
    printf("║    • NAIMI Oussama                       ║\n");
    printf("║    • MAHMOUDI Ouissal                    ║\n");
    printf("╠══════════════════════════════════════════╣\n");
    printf("║  1. Load the files                       ║\n");
    printf("║  2. Perform a set operation              ║\n");
    printf("║  0. Exit                                 ║\n");
    printf("╚══════════════════════════════════════════╝\n");
    printf("Enter your choice: ");
    scanf("%d", &choice);
    if (choice < 0 || choice > 2) printf ("Invalid choice !");
    }while (choice < 0 || choice > 2);
    
    
    return choice;
}

//operation menu
int operation_menu(  ) {
    int choice;
    do {
    printf("╔══════════════════════════════════════════╗\n");
    printf("║          Set Operation Menu              ║\n");
    printf("╠══════════════════════════════════════════╣\n");
    printf("║  1. Within the same file  (sentences)    ║\n");
    printf("║  2. Across different files               ║\n");
    printf("║  0. Back to main menu                    ║\n");
    printf("╚══════════════════════════════════════════╝\n");
    printf("Your choice: ");
    scanf("%d", &choice);
    if (choice < 0 || choice > 2) printf ("Invalid choice !");
    
    }while(choice < 0 || choice > 2);
    return choice ;
}

//Same File
int ChooseFile(char **files, int numFiles) {
    int fileIndex, pa, pb;

    //Choosing the file
    displayFiles (files, numFiles);
    do{
    printf("Select file: ");
    scanf("%d", &fileIndex);

    if (fileIndex < 1 || fileIndex > numFiles) 
        printf("Invalid file!\n");
    
    }while (fileIndex < 1 || fileIndex > numFiles);
    return fileIndex ;
}
void chooseParagraphs(int numParagraphs, int *pa , int *pb){
    do
    {
    
    printf("Enter paragraph A: ");
    scanf("%d", pa);
    printf("Enter paragraph B: ");
    scanf("%d", pb);

    if (*pa < 1 || *pa > numParagraphs || *pb < 1 || *pb > numParagraphs)  printf("Invalid paragraph number!\n");
        
    } while (*pa < 1 || *pa > numParagraphs || *pb < 1 || *pb > numParagraphs);
    
}

//different files 
void chooseFiles(int numFiles, int *fa , int *fb){
    do
    {
    printf("Enter File A: ");
    scanf("%d", fa);
    printf("Enter File B: ");
    scanf("%d", fb);

    if (*fa < 1 || *fa > numFiles || *fb < 1 || *fb > numFiles)  
        printf("Invalid File number!\n");
    } while (*fa < 1 || *fa > numFiles || *fb < 1 || *fb > numFiles);   
}
void level_menu (int *choiceLEVEL) {
    do
    {
    
    printf("╔══════════════════════════════════════════╗\n");
    printf("║            Select Level                  ║\n");
    printf("╠══════════════════════════════════════════╣\n");
    printf("║  1. Sentences                            ║\n");
    printf("║  2. Paragraphs                           ║\n");
    printf("║  0. Back                                 ║\n");
    printf("╚══════════════════════════════════════════╝\n");
    printf("Your choice: ");
    scanf("%d", choiceLEVEL);
       
    } while (*choiceLEVEL < 0 || *choiceLEVEL > 2);
}

//across different files 


//select operation 
int select_operation() {
    int op;
    do
    {
        printf("╔══════════════════════════════════════════╗\n");
        printf("║           Select Operation               ║\n");
        printf("╠══════════════════════════════════════════╣\n");
        printf("║  1. Union        ( A ∪ B )               ║\n");
        printf("║  2. Intersection ( A ∩ B )               ║\n");
        printf("║  3. Difference   ( A \\ B )               ║\n");
        printf("╚══════════════════════════════════════════╝\n");
        printf("Your choice: ");
        scanf("%d", &op);
        if (op < 1 || op > 3)  printf("Invalid choice !\n");
    
    } while ( op < 1 || op > 3);
    return op;
}

//in a new file
void SaveResult(Pointer_TNode result) {
    char saveChoice;

    do {
        printf("Do you want to save the result in a file? (y/n): ");
        scanf(" %c", &saveChoice);

        if (saveChoice != 'y' && saveChoice != 'Y' &&
            saveChoice != 'n' && saveChoice != 'N') {
            printf("Invalid choice! Please enter y or n.\n");
        }
    } while (saveChoice != 'y' && saveChoice != 'Y' &&
             saveChoice != 'n' && saveChoice != 'N');

    if (saveChoice == 'y' || saveChoice == 'Y') {
        char outputFile[256];

        printf("Enter output file path: ");
        scanf("%255s", outputFile);
        fileres(result, outputFile);
        printf("Result saved in %s\n", outputFile);
    }
}
