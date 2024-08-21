#include "types.h"
#include "user.h"
#include "procinfo.h"
#include "param.h"

// TODO: implement this as part of the assignment
struct treeNode {
    struct procinfo_t *p;
    struct treeNode *children[20];
    int c_count;
};

struct treeNode *root; 


void initialise_linkedlist_recursive(struct treeNode *node, struct procinfo_t *pinfo, int max, int parent_pid) {
    node->c_count = 0; // Initialize child count

    for (int i = 0; i < max; i++) {
        if (pinfo[i].parent->pid == parent_pid) //  (parent_pid == -1 && (pinfo[i].parent->pid <= 0 || pinfo[i].parent->pid > NPROC)))
        { // Find children of the current node
            struct treeNode *childNode = malloc(sizeof(struct treeNode));
            childNode->p = &pinfo[i];
            node->children[node->c_count++] = childNode;
            initialise_linkedlist_recursive(childNode, pinfo, max, pinfo[i].pid); 
        }
    }
}


void printSpace(int space) {
    for (int j = 0; j < space; j++) {
        printf(1, " ");

    }
}


void printLine(int c_count, int index) {
    if (c_count > index) {
        printf(1, " | ");
    } else {
        printf(1, "   ");
    }
}

void printLines(int *ancestorSpaces, int depth) {
    for (int i = 0; i < depth; i++) {
        if (ancestorSpaces[i]) {
            printf(1, " | ");
        } else {
            printf(1, "   ");
        }
    }
}

void printtree(struct treeNode *node, int depth, int *children_left, int *ancestorSpaces) {
    
    if (node->p->pid != 1) {
        printf(1, "%d\t%s\t", node->p->pid, node->p->st);
        // Print the indentation depending on the ancestors
        printLines(ancestorSpaces, depth - 1);
        printf(1, "\\_ %s\n", node->p->name);
    } else {
        // Print the root process without any preceding lines
        printf(1, "%d\t%s\t%s\n", node->p->pid, node->p->st, node->p->name);
    }

    // Traverse the children
    for (int i = 0; i < node->c_count; i++) {
        // Set vertical lines for non-last children
        ancestorSpaces[depth] = (i < node->c_count - 1);
        printtree(node->children[i], depth + 1, children_left, ancestorSpaces);
    }
}

int main(int argc, char *argv[])
{
    int max; 
    int n; 
    struct procinfo_t p[NPROC]; 

    if(argc < 2) max = NPROC; 
    else max = atoi(argv[1]);

    if(max > NPROC) {
        printf(2, "Number of entries to display must be at most %d\n", NPROC);
        exit();
    }

    n=procinfo(max, p); 
    if(n < 0) {
        printf(1, "Error\n");
        exit();
    }
    
    root = malloc((sizeof(struct treeNode)));
    root->p = p;
    initialise_linkedlist_recursive(root, p, max, 1);

    int ancestorSpaces[NPROC];
    int children_left[NPROC];
    printf(1,"PID\tState\tName\n");
    printtree(root, 1,children_left,ancestorSpaces);

    free(root);
    exit(); 
}





