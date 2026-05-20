#include <stdio.h>
#include <stdlib.h>
#include <time.h>

struct tbtnode {
    int l;
    struct tbtnode *lft;
    int data;
    int r;
    struct tbtnode *rgt;
};

struct tbtnode *tbtroot = NULL;

struct tbtnode *createnode() {
    struct tbtnode *n = (struct tbtnode*)malloc(sizeof(struct tbtnode));
    int v;
    printf("Enter value: ");
    scanf("%d",&v);
    n->data = v;
    n->lft = NULL;
    n->rgt = NULL;
    n->l = 0;
    n->r = 0;
    return n;
}

void placenode(struct tbtnode *n) {
    if(tbtroot == NULL) {
        tbtroot = n;
        return;
    }

    struct tbtnode *c = tbtroot;

    while(1) {
        if(n->data < c->data) {
            if(c->l == 0) {
                n->lft = c->lft;
                n->rgt = c;
                c->lft = n;
                c->l = 1;
                break;
            } else {
                c = c->lft;
            }
        } else {
            if(c->r == 0) {
                n->rgt = c->rgt;
                n->lft = c;
                c->rgt = n;
                c->r = 1;
                break;
            } else {
                c = c->rgt;
            }
        }
    }
}

struct tbtnode* leftmost(struct tbtnode *n) {
    while(n->l == 1)
        n = n->lft;
    return n;
}

void tbt_inorder_print(struct tbtnode *r) {
    struct tbtnode *c = leftmost(r);
    while(c != NULL) {
        printf("%d ", c->data);
        if(c->r == 1)
            c = leftmost(c->rgt);
        else
            c = c->rgt;
    }
}

void tbt_inorder_noprint(struct tbtnode *r) {
    struct tbtnode *c = leftmost(r);
    while(c != NULL) {
        if(c->r == 1)
            c = leftmost(c->rgt);
        else
            c = c->rgt;
    }
}

struct bstnode {
    int data;
    struct bstnode *left;
    struct bstnode *right;
};

struct bstnode* createNode(int data) {
    struct bstnode *newNode = (struct bstnode*)malloc(sizeof(struct bstnode));
    newNode->data = data;
    newNode->left = newNode->right = NULL;
    return newNode;
}

struct bstnode* insert(struct bstnode *root, int data) {
    if (root == NULL) return createNode(data);
    if (data < root->data)
        root->left = insert(root->left, data);
    else
        root->right = insert(root->right, data);
    return root;
}

void bst_inorder_print(struct bstnode *root) {
    if (root == NULL) return;
    bst_inorder_print(root->left);
    printf("%d ", root->data);
    bst_inorder_print(root->right);
}

void bst_inorder_noprint(struct bstnode *root) {
    if (root == NULL) return;
    bst_inorder_noprint(root->left);
    bst_inorder_noprint(root->right);
}

int main() {
    int n, i, val;
    struct bstnode *bstroot = NULL;

    printf("Enter number of nodes: ");
    scanf("%d", &n);

    // Seed for random numbers (optional)
    srand(time(NULL));

    // Insert SAME data into TBT and BST
    for (i = 0; i < n; i++) {
        // We can use random or manual input
        val = rand() % 100000;


        // TBT
        struct tbtnode *tbtn = (struct tbtnode*)malloc(sizeof(struct tbtnode));
        tbtn->data = val;
        tbtn->lft = tbtn->rgt = NULL;
        tbtn->l = tbtn->r = 0;
        placenode(tbtn);

        // BST
        bstroot = insert(bstroot, val);
    }

    clock_t start, end;
    double tbt_time, bst_time;

    // TBT inorder timing
    start = clock();
    tbt_inorder_noprint(tbtroot);
    end = clock();
    tbt_time = (double)(end - start) / CLOCKS_PER_SEC;

    //  BST inorder timing 
    start = clock();
    bst_inorder_noprint(bstroot);
    end = clock();
    bst_time = (double)(end - start) / CLOCKS_PER_SEC;

    // Results 
    printf("\nInorder Traversal Timing Results:\n");
    printf("TBT Inorder Time: %f seconds\n", tbt_time);
    printf("BST Inorder Time: %f seconds\n", bst_time);

    return 0;
}
