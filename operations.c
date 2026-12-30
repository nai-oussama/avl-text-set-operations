#include "operations.h" 

//search for a value
bool Search(Pointer_TNode root, Typeelem_Tree val) {
    if (root == NULL) return false;
    int cmp = strcmp(val, NodeValue(root));
    if (cmp == 0) return true;
    else if (cmp < 0) 
    { return Search(LC(root), val);}
    else {return Search(RC(root), val);}
}
//copy every word of src into dest
Pointer_TNode insertAll(Pointer_TNode src, Pointer_TNode dest) {
    if (src == NULL) return dest;
    dest = insertavl(dest, NodeValue(src));
    dest = insertAll(LC(src), dest);
    dest = insertAll(RC(src), dest);
    return dest;
}

Pointer_TNode Union(Pointer_TNode a, Pointer_TNode b) {
    if (a == NULL && b == NULL) return NULL;
    Pointer_TNode result = NULL;
    result = insertAll(a, result);
    result = insertAll(b, result);
    
    return result;
}
Pointer_TNode Intersection(Pointer_TNode a, Pointer_TNode b) {
    if (a == NULL || b == NULL) return NULL;
    
    Pointer_TNode result = NULL;
    
    if (Search(b, NodeValue(a)))
        result = insertavl(result, NodeValue(a));
    
    Pointer_TNode leftsubtree  = Intersection(LC(a), b);
    Pointer_TNode rightsubtree = Intersection(RC(a), b);
    
    Pointer_TNode merged = Union(leftsubtree, result);
    FreeTree(result);
    result = Union(rightsubtree, merged);
    FreeTree(merged);
    FreeTree(leftsubtree);
    FreeTree(rightsubtree);

    return result;
}
Pointer_TNode Difference(Pointer_TNode a, Pointer_TNode b) {
    if (a == NULL) return NULL;
    
    Pointer_TNode result = NULL;
    
    if (!Search(b, NodeValue(a)))
        result = insertavl(result, NodeValue(a));
    
    Pointer_TNode leftResult  = Difference(LC(a), b);
    Pointer_TNode rightResult = Difference(RC(a), b);
    
    Pointer_TNode merged = Union(result, leftResult);
    FreeTree(result);
    result = Union(merged, rightResult);
    FreeTree(merged);
    FreeTree(leftResult);
    FreeTree(rightResult);

    return result;
}