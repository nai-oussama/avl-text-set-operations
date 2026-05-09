#ifndef TPLIB_H
#define TPLIB_H
#include<stdlib.h>
#include<stdio.h>
#include<string.h>
#include<stdbool.h>

    // Structers declarations
    //AVL Tree
    typedef char* Typeelem_Tree; 

    typedef struct treeNode{
        Typeelem_Tree word ; 
        struct treeNode *left ;
        struct treeNode *right ;
    }LiNode;
 
    typedef LiNode * Pointer_TNode ;
    
  
    //Abstract machine (Trees)
    Pointer_TNode AllocateNode ( Typeelem_Tree data );
    void FreeNode ( Pointer_TNode p );
    char*  NodeValue ( Pointer_TNode p );
    Pointer_TNode LC( Pointer_TNode p );
    Pointer_TNode RC( Pointer_TNode p );
    void Ass_Node_Val(Pointer_TNode p, Typeelem_Tree data );
    void Ass_LC(Pointer_TNode p, Pointer_TNode q);
    void Ass_RC(Pointer_TNode p, Pointer_TNode q);
    void FreeNode (Pointer_TNode p);
    //******************************
    //AVL
    int highttree (Pointer_TNode root);
    int balancefactor(Pointer_TNode root);
    Pointer_TNode rotateR(Pointer_TNode root);
    Pointer_TNode rotateL(Pointer_TNode root);
    Pointer_TNode insertavl(Pointer_TNode root, Typeelem_Tree val);
    void inorder(Pointer_TNode root);
    //FILES
    bool isEmptyLine(char *line);
    int NumberParagraphs (char *filename);
    void ReadFiles(char **files ,int numFILES);
    void loadfiles (char ***file , int *numFile);
    void displayFiles (char **files , int numFiles);
    //insert
   
    Pointer_TNode insertsentence(char *file);
    Pointer_TNode insertsentenceByPos(char *file,int pos);
    Pointer_TNode insertparag(char *file);
    void FreeTree(Pointer_TNode root);
    void fileres(Pointer_TNode result, char *files);
    void inorderfile(Pointer_TNode root, FILE *f);

    
    

#endif