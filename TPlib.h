#ifndef TPLIB_H
#define TPLIB_H
#include<stdlib.h>
#include<stdio.h>

    // Structers declarations
    //Linked List
    typedef int Typeelem_Li; 

    typedef struct LiNode{
        Typeelem_Li data; 
        struct LNode *next;
    }LiNode;
 
    typedef LiNode * Pointer_Li ;
  

#endif