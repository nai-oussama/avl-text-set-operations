#include "TPlib.h"
#include <ctype.h>

// Abstract Machine
Pointer_TNode AllocateNode(Typeelem_Tree data) {
    Pointer_TNode p = malloc(sizeof(LiNode));
    if (p == NULL) return NULL;
    p->word = malloc(strlen(data) + 1);
    if (p->word == NULL) { free(p); return NULL; }
    strcpy(p->word, data); p->left = NULL; p->right = NULL;
    return p;
}
char *NodeValue(Pointer_TNode p)
 { return p->word; }
Pointer_TNode LC(Pointer_TNode p) 
{ return p->left; }
Pointer_TNode RC(Pointer_TNode p)
 { return p->right; }
void Ass_Node_Val(Pointer_TNode p, Typeelem_Tree data)
 { strcpy(p->word, data); }
void Ass_LC(Pointer_TNode p, Pointer_TNode q) 
{ p->left = q; }
void Ass_RC(Pointer_TNode p, Pointer_TNode q)
 { p->right = q; }
void FreeNode(Pointer_TNode p)
 { free(p->word); free(p); }

// AVL
int highttree (Pointer_TNode root){
    int hight;
    if (root==NULL) return 0;
    else{
        if (highttree(root->right) > highttree(root->left)) 
            hight = highttree(root->right) + 1 ;
        else 
            hight = highttree(root->left) + 1 ;
        return hight;
    }
}
int balancefactor(Pointer_TNode root) {
    if (root == NULL) return 0;
    return highttree(LC(root)) - highttree(RC(root));
}
Pointer_TNode rotateR(Pointer_TNode root) {
    Pointer_TNode q = LC(root);
    Ass_LC(root, RC(q));   // root->left = q->right  (transfer inner subtree)
    Ass_RC(q, root);       // q->right   = root
    return q;
}
Pointer_TNode rotateL(Pointer_TNode root) {
    Pointer_TNode q = RC(root);
    Ass_RC(root, LC(q));   
    Ass_LC(q, root);       
    return q;
}
Pointer_TNode insertavl(Pointer_TNode root, Typeelem_Tree val) {
    if (root == NULL) 
        return AllocateNode(val);
    int cmp = strcmp(val, NodeValue(root));
    if (cmp < 0)
        Ass_LC(root, insertavl(LC(root), val));
    else if (cmp > 0) 
        Ass_RC(root, insertavl(RC(root), val));
    else return root;
    if (balancefactor(root) > 1) {
        if (balancefactor(LC(root)) < 0) 
            Ass_LC(root, rotateL(LC(root)));
        root = rotateR(root);
    }
    if (balancefactor(root) < -1) {
        if (balancefactor(RC(root)) > 0) 
            Ass_RC(root, rotateR(RC(root)));
        root = rotateL(root);
    }
    return root;
}
void inorder(Pointer_TNode root) {
    if (root == NULL) return;
    inorder(LC(root));
    printf("%s ,", NodeValue(root));
    inorder(RC(root));
}
void FreeTree(Pointer_TNode root) {
    if (root == NULL) return;
    FreeTree(LC(root)); 
    FreeTree(RC(root)); 
    FreeNode(root);
}
// FILES
bool isEmptyLine(char *line) {
    int i = 0;
    while (line[i] != '\0') {
        if (line[i] != ' ' && line[i] != '\t' && line[i] != '\n') return false;
        i++;
    }
    return true;
}
int NumberParagraphs(char *filename) {
    int cpt = 0;
    char buffer[2048];     
    FILE *f = fopen(filename, "r");
    if (f == NULL)
       { printf("Error: cannot open file!\n"); return 0; }

    while (fgets(buffer, sizeof(buffer), f) != NULL)
        if (!isEmptyLine(buffer)) cpt++;
    fclose(f);
    return cpt;
}
void loadfiles(char ***files, int *numFiles) {
    printf("Enter the number of files: ");
    scanf("%d", numFiles);
    *files = malloc(*numFiles * sizeof(char *));
    printf ("Please make sure that the files are text files\n\n");
    ReadFiles(*files, *numFiles);
}
void ReadFiles(char **files, int numFiles) {
    for (int i = 0; i < numFiles; i++) {
        files[i] = malloc(256 * sizeof(char));
        printf("Enter path of file %d: ", i + 1);
        scanf("%255s", files[i]);
    }
}
void displayFiles(char **files, int numFiles) {
    printf("Available files:\n");
    for (int i = 0; i < numFiles; i++)
        printf("  [%d] %s\n", i + 1, files[i]);
}

// insert
// strip the spaces left around a sentence after splitting on '.'
static char *trim(char *s) {
    while (isspace((unsigned char)*s)) s++;
    char *end = s + strlen(s);
    while (end > s && isspace((unsigned char)end[-1])) end--;
    *end = '\0';
    return s;
}
Pointer_TNode insertsentence(char *file) {
    Pointer_TNode p = NULL;
    char line[2000];
    char *s;
    FILE *f = fopen(file, "r");
    if (f == NULL) { printf("Cannot open file!\n"); return NULL; }

    while (fgets(line, sizeof(line), f) != NULL) {
        line[strcspn(line, "\n")] = '\0';
        s = strtok(line, ".");
        while (s != NULL) {
            s = trim(s);
            if (strlen(s) > 0)
                p = insertavl(p, s);
            s = strtok(NULL, ".");
        }
    }
    fclose(f);
    return p;
}
Pointer_TNode insertsentenceByPos(char *file, int pos) {
    Pointer_TNode p = NULL;
    char line[2048];
    int cpt = 1;
    char *s;

    FILE *f = fopen(file, "r");
    if (f == NULL) { printf("Cannot open file!\n"); return NULL; }
    while (fgets(line, sizeof(line), f) != NULL) {
        if (cpt == pos) break;             
        if (isEmptyLine(line)) cpt++;       
    }

    do {
        if (isEmptyLine(line)) break;       
        line[strcspn(line, "\n")] = '\0';   
        s = strtok(line, ".");
        while (s != NULL) {
            s = trim(s);
            if (strlen(s) > 0)
                p = insertavl(p, s);
            s = strtok(NULL, ".");
        }
    } while (fgets(line, sizeof(line), f) != NULL);

    fclose(f);
    return p;
}
Pointer_TNode insertparag(char *file) {
    char fullparag[10000];
    char parag[2048];
    fullparag[0] = '\0';
    Pointer_TNode p = NULL;
    FILE *f = fopen(file, "r");
    if (f == NULL) { printf("Cannot open file!\n"); return NULL; }
    while (fgets(parag, sizeof(parag), f) != NULL) {
        while (strcmp(parag, "\n") != 0 && (!isEmptyLine(parag))) {
            strcat(fullparag, parag);
            if (fgets(parag, sizeof(parag), f) == NULL) break;
        }
        p = insertavl(p, fullparag);
        fullparag[0] = '\0';
    }
    fclose(f);
    return p;
}
void inorderfile(Pointer_TNode root, FILE *f){
if (root==NULL) return;
else { inorderfile(LC(root),f);
    fprintf(f, "%s, ",NodeValue(root));
    inorderfile(RC(root),f);
}
}
void fileres(Pointer_TNode result, char *files){
    FILE *f=fopen(files,"w");
    fprintf(f,"[");
    inorderfile(result,f);
    fprintf(f,"]");
    fclose(f);

}