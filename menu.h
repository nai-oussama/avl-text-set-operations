#ifndef MENU_H
#define MENU_H
#include "TPlib.h"
#include <stdio.h>
#include <stdlib.h>


int MainMenu();
int operation_menu();
int ChooseFile(char **files, int numFiles);
void chooseParagraphs(int numParagraphs, int *pa , int *pb);
void chooseFiles(int numFiles, int *fa , int *fb);
void level_menu (int *choiceLEVEL);
int  select_operation();
void SaveResult(Pointer_TNode result);

#endif