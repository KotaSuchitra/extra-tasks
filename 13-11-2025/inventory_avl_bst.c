#include <stdio.h>
#include <stdlib.h>
#include <time.h>

 // BST (unbalanced) section
 
typedef struct BSTNode {
    int id;
    int stock;
    struct BSTNode *left, *right;
} BSTNode;

BSTNode *bst_create_node(int id, int stock) {
    BSTNode *n = malloc(sizeof(BSTNode));
    if (!n) { perror("malloc"); exit(EXIT_FAILURE); }
    n->id = id; n->stock = stock; n->left = n->right = NULL;
    return n;
}

BSTNode *bst_insert(BSTNode *root, int id, int stock) {
    if (!root) {
        printf("[BST] Inserted product ID=%d, stock=%d\n", id, stock);
        return bst_create_node(id, stock);
    }
    if (id == root->id) {
        printf("[BST] Product ID=%d exists, updating stock from %d to %d\n",
               id, root->stock, stock);
        root->stock = stock;
    } else if (id < root->id) {
        root->left = bst_insert(root->left, id, stock);
    } else {
        root->right = bst_insert(root->right, id, stock);
    }
    return root;
}

BSTNode *bst_search(BSTNode *root, int id) {
    if (!root) return NULL;
    if (id == root->id) return root;
    if (id < root->id) return bst_search(root->left, id);
    return bst_search(root->right, id);
}

void bst_update_stock(BSTNode *root, int id, int delta) {
    BSTNode *n = bst_search(root, id);
    if (!n) {
        printf("[BST] Product ID=%d not found.\n", id);
        return;
    }
    int old = n->stock;
    n->stock += delta;
    if (n->stock < 0) n->stock = 0;
    printf("[BST] Updated product ID=%d stock: %d -> %d (delta %d)\n",
           id, old, n->stock, delta);
}

void bst_inorder(BSTNode *root) {
    if (!root) return;
    bst_inorder(root->left);
    printf("ID=%d, stock=%d\n", root->id, root->stock);
    bst_inorder(root->right);
}

void bst_free(BSTNode *root) {
    if (!root) return;
    bst_free(root->left);
    bst_free(root->right);
    free(root);
}

//  AVL (self-balancing) section
 
typedef struct AVLNode {
    int id;
    int stock;
    int height;
    struct AVLNode *left, *right;
} AVLNode;

AVLNode *avl_create_node(int id, int stock) {
    AVLNode *n = malloc(sizeof(AVLNode));
    if (!n) { perror("malloc"); exit(EXIT_FAILURE); }
    n->id = id; n->stock = stock; n->height = 1;
    n->left = n->right = NULL;
    return n;
}

int avl_height(AVLNode *n) { return n ? n->height : 0; }
int avl_balance_factor(AVLNode *n) { return n ? avl_height(n->left) - avl_height(n->right) : 0; }
void avl_update_height(AVLNode *n) {
    if (!n) return;
    int hl = avl_height(n->left);
    int hr = avl_height(n->right);
    n->height = (hl > hr ? hl : hr) + 1;
}

AVLNode *avl_rotate_right(AVLNode *y) {
    AVLNode *x = y->left;
    AVLNode *T2 = x->right;
    x->right = y;
    y->left = T2;
    avl_update_height(y);
    avl_update_height(x);
    //printf("[AVL] Right rotation on node ID=%d\n", y->id);
    return x;
}

AVLNode *avl_rotate_left(AVLNode *x) {
    AVLNode *y = x->right;
    AVLNode *T2 = y->left;
    y->left = x;
    x->right = T2;
    avl_update_height(x);
    avl_update_height(y);
    //printf("[AVL] Left rotation on node ID=%d\n", x->id);
    return y;
}

AVLNode *avl_insert(AVLNode *node, int id, int stock) {
    if (!node) {
        printf("[AVL] Inserted product ID=%d, stock=%d\n", id, stock);
        return avl_create_node(id, stock);
    }
    if (id == node->id) {
        printf("[AVL] Product ID=%d exists, updating stock from %d to %d\n",
               id, node->stock, stock);
        node->stock = stock;
        return node;
    } else if (id < node->id) {
        node->left = avl_insert(node->left, id, stock);
    } else {
        node->right = avl_insert(node->right, id, stock);
    }

    avl_update_height(node);
    int bf = avl_balance_factor(node);

    // Left Left
    if (bf > 1 && id < node->left->id) return avl_rotate_right(node);
    // Right Right
    if (bf < -1 && id > node->right->id) return avl_rotate_left(node);
    // Left Right
    if (bf > 1 && id > node->left->id) {
        node->left = avl_rotate_left(node->left);
        return avl_rotate_right(node);
    }
    // Right Left
    if (bf < -1 && id < node->right->id) {
        node->right = avl_rotate_right(node->right);
        return avl_rotate_left(node);
    }
    return node;
}

AVLNode *avl_search(AVLNode *root, int id) {
    if (!root) return NULL;
    if (id == root->id) return root;
    if (id < root->id) return avl_search(root->left, id);
    return avl_search(root->right, id);
}

void avl_update_stock(AVLNode *root, int id, int delta) {
    AVLNode *n = avl_search(root, id);
    if (!n) {
        printf("[AVL] Product ID=%d not found.\n", id);
        return;
    }
    int old = n->stock;
    n->stock += delta;
    if (n->stock < 0) n->stock = 0;
    printf("[AVL] Updated product ID=%d stock: %d -> %d (delta %d)\n",
           id, old, n->stock, delta);
}

void avl_inorder(AVLNode *root) {
    if (!root) return;
    avl_inorder(root->left);
    printf("ID=%d, stock=%d\n", root->id, root->stock);
    avl_inorder(root->right);
}

void avl_free(AVLNode *root) {
    if (!root) return;
    avl_free(root->left);
    avl_free(root->right);
    free(root);
}

 // Utilities

int get_int_input(const char *prompt) {
    int x;
    printf("%s", prompt);
    if (scanf("%d", &x) != 1) {
        // clear bad input
        int c;
        while ((c = getchar()) != EOF && c != '\n');
        return 0;
    }
    return x;
}

/* Bulk random insert helper:
   We attempt to insert 'count' unique IDs; duplicates are skipped.
  */
void bst_bulk_insert(BSTNode **root, int count, int max_id_range) {
    int inserted = 0;
    int tries = 0;
    while (inserted < count && tries < count * 10) {
        int id = 1 + rand() % max_id_range;
        int stock = rand() % 500; // random stock 0..499
        if (bst_search(*root, id) == NULL) {
            *root = bst_insert(*root, id, stock);
            inserted++;
        }
        tries++;
    }
    printf("[BST] Bulk inserted %d products (attempted %d tries)\n", inserted, tries);
}

void avl_bulk_insert(AVLNode **root, int count, int max_id_range) {
    int inserted = 0;
    int tries = 0;
    while (inserted < count && tries < count * 10) {
        int id = 1 + rand() % max_id_range;
        int stock = rand() % 500;
        if (avl_search(*root, id) == NULL) {
            *root = avl_insert(*root, id, stock);
            inserted++;
        }
        tries++;
    }
    printf("[AVL] Bulk inserted %d products (attempted %d tries)\n", inserted, tries);
}

//  Main interactive menus

void bst_menu() {
    BSTNode *root = NULL;
    int choice;
    while (1) {
        printf("\n=== Inventory (BST mode) ===\n");
        printf("1. Insert product\n");
        printf("2. Search product\n");
        printf("3. Update stock (add/remove)\n");
        printf("4. Bulk random insert (simulate large inventory)\n");
        printf("5. Print in-order listing\n");
        printf("6. Back to main menu\n");
        choice = get_int_input("Choose: ");
        if (choice == 1) {
            int id = get_int_input("Product ID to insert: ");
            int stock = get_int_input("Stock: ");
            root = bst_insert(root, id, stock);
        } else if (choice == 2) {
            int id = get_int_input("Product ID to search: ");
            BSTNode *n = bst_search(root, id);
            if (n) printf("[BST] Found ID=%d, stock=%d\n", n->id, n->stock);
            else printf("[BST] Product ID=%d not found\n", id);
        } else if (choice == 3) {
            int id = get_int_input("Product ID to update: ");
            int delta = get_int_input("Delta (positive to add, negative to remove): ");
            bst_update_stock(root, id, delta);
        } else if (choice == 4) {
            int count = get_int_input("How many random products to insert? ");
            int maxrange = get_int_input("Max ID range (e.g., 100000): ");
            if (count > 0 && maxrange > 0) bst_bulk_insert(&root, count, maxrange);
        } else if (choice == 5) {
            printf("[BST] In-order listing:\n");
            bst_inorder(root);
        } else if (choice == 6) {
            bst_free(root);
            return;
        } else {
            printf("Invalid choice.\n");
        }
    }
}

void avl_menu() {
    AVLNode *root = NULL;
    int choice;
    while (1) {
        printf("\n=== Inventory (AVL mode) ===\n");
        printf("1. Insert product\n");
        printf("2. Search product\n");
        printf("3. Update stock (add/remove)\n");
        printf("4. Bulk random insert (simulate large inventory)\n");
        printf("5. Print in-order listing\n");
        printf("6. Back to main menu\n");
        choice = get_int_input("Choose: ");
        if (choice == 1) {
            int id = get_int_input("Product ID to insert: ");
            int stock = get_int_input("Stock: ");
            root = avl_insert(root, id, stock);
        } else if (choice == 2) {
            int id = get_int_input("Product ID to search: ");
            AVLNode *n = avl_search(root, id);
            if (n) printf("[AVL] Found ID=%d, stock=%d\n", n->id, n->stock);
            else printf("[AVL] Product ID=%d not found\n", id);
        } else if (choice == 3) {
            int id = get_int_input("Product ID to update: ");
            int delta = get_int_input("Delta (positive to add, negative to remove): ");
            avl_update_stock(root, id, delta);
        } else if (choice == 4) {
            int count = get_int_input("How many random products to insert? ");
            int maxrange = get_int_input("Max ID range (e.g., 100000): ");
            if (count > 0 && maxrange > 0) avl_bulk_insert(&root, count, maxrange);
        } else if (choice == 5) {
            printf("[AVL] In-order listing:\n");
            avl_inorder(root);
        } else if (choice == 6) {
            avl_free(root);
            return;
        } else {
            printf("Invalid choice.\n");
        }
    }
}

int main(void) {
    srand((unsigned) time(NULL));
    int mode;
    while (1) {
        printf("\nMain menu\n");
        printf("1. Inventory (BST mode)\n");
        printf("2. Inventory (AVL mode)\n");
        printf("3. Exit\n");
        mode = get_int_input("Choose: ");
        if (mode == 1) bst_menu();
        else if (mode == 2) avl_menu();
        else if (mode == 3) {
            printf("Exiting.\n");
            break;
        } else {
            printf("Invalid choice.\n");
        }
    }
    return 0;
}
