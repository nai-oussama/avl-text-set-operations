#ifndef OPERATION_H
#define OPERATION_H
#include "TPlib.h"


bool Search(Pointer_TNode root, Typeelem_Tree val);
Pointer_TNode insertAll(Pointer_TNode src, Pointer_TNode dest);
Pointer_TNode Union(Pointer_TNode a, Pointer_TNode b);
Pointer_TNode Intersection(Pointer_TNode a, Pointer_TNode b);
Pointer_TNode Difference(Pointer_TNode a, Pointer_TNode b) ;
#endif