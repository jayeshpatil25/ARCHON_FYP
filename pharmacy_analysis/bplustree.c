#include "bplustree.h"
#include <assert.h>

// ==================== NODE CREATION ====================

static BPlusNode *create_node(int order, NodeType type) {
    BPlusNode *node = (BPlusNode *)malloc(sizeof(BPlusNode));
    assert(node != NULL);
    
    node->type = type;
    node->num_keys = 0;
    node->max_keys = (type == NODE_LEAF) ? order - 1 : order - 1;
    node->keys = (uint64_t *)calloc(order, sizeof(uint64_t));
    node->values = (void **)calloc(order, sizeof(void *));
    node->next = NULL;
    node->parent = NULL;
    
    assert(node->keys != NULL && node->values != NULL);
    return node;
}

static void free_node(BPlusNode *node, void (*free_data)(void*)) {
    if (!node) return;
    
    if (node->type == NODE_LEAF && free_data) {
        for (int i = 0; i < node->num_keys; i++) {
            if (node->values[i]) {
                free_data(node->values[i]);
            }
        }
    }
    
    free(node->keys);
    free(node->values);
    free(node);
}

// ==================== COMPARISON FUNCTIONS ====================

int uint64_compare(uint64_t a, uint64_t b) {
    if (a < b) return -1;
    if (a > b) return 1;
    return 0;
}

int string_key_compare(uint64_t a, uint64_t b) {
    // Assuming keys are pointers to strings casted to uint64_t
    return strcmp((char *)a, (char *)b);
}

// ==================== TREE CREATION ====================

BPlusTree *bplus_create(int order, int (*cmp)(uint64_t, uint64_t), void (*free_fn)(void*)) {
    if (order < 3) {
        fprintf(stderr, "B+ Tree order must be at least 3\n");
        return NULL;
    }
    
    BPlusTree *tree = (BPlusTree *)malloc(sizeof(BPlusTree));
    assert(tree != NULL);
    
    tree->root = create_node(order, NODE_LEAF);
    tree->order = order;
    tree->compare = cmp ? cmp : uint64_compare;
    tree->free_data = free_fn;
    tree->size = 0;
    
    return tree;
}

// ==================== SEARCH OPERATIONS ====================

static BPlusNode *find_leaf(BPlusTree *tree, uint64_t key) {
    BPlusNode *node = tree->root;
    
    while (node->type != NODE_LEAF) {
        int i = 0;
        while (i < node->num_keys && tree->compare(key, node->keys[i]) >= 0) {
            i++;
        }
        node = (BPlusNode *)node->values[i];
    }
    
    return node;
}

void *bplus_search(BPlusTree *tree, uint64_t key) {
    if (!tree || !tree->root) return NULL;
    
    BPlusNode *leaf = find_leaf(tree, key);
    
    // Binary search in leaf node
    int left = 0, right = leaf->num_keys - 1;
    while (left <= right) {
        int mid = left + (right - left) / 2;
        int cmp = tree->compare(key, leaf->keys[mid]);
        
        if (cmp == 0) {
            return leaf->values[mid];
        } else if (cmp < 0) {
            right = mid - 1;
        } else {
            left = mid + 1;
        }
    }
    
    return NULL;
}

// ==================== INSERTION OPERATIONS ====================

static void insert_in_leaf(BPlusNode *leaf, uint64_t key, void *value, int (*cmp)(uint64_t, uint64_t)) {
    int i = leaf->num_keys - 1;
    
    // Find insertion position and shift elements
    while (i >= 0 && cmp(key, leaf->keys[i]) < 0) {
        leaf->keys[i + 1] = leaf->keys[i];
        leaf->values[i + 1] = leaf->values[i];
        i--;
    }
    
    leaf->keys[i + 1] = key;
    leaf->values[i + 1] = value;
    leaf->num_keys++;
}

static void split_leaf(BPlusTree *tree, BPlusNode *leaf, uint64_t *split_key) {
    int mid = (tree->order) / 2;
    
    // Create new leaf node
    BPlusNode *new_leaf = create_node(tree->order, NODE_LEAF);
    
    // Copy upper half to new leaf
    new_leaf->num_keys = leaf->num_keys - mid;
    for (int i = 0; i < new_leaf->num_keys; i++) {
        new_leaf->keys[i] = leaf->keys[mid + i];
        new_leaf->values[i] = leaf->values[mid + i];
    }
    
    // Update old leaf
    leaf->num_keys = mid;
    
    // Link leaves
    new_leaf->next = leaf->next;
    leaf->next = new_leaf;
    
    // Set split key
    *split_key = new_leaf->keys[0];
    new_leaf->parent = leaf->parent;
}

static void insert_in_parent(BPlusTree *tree, BPlusNode *left, uint64_t key, BPlusNode *right);

static void split_internal(BPlusTree *tree, BPlusNode *node, uint64_t *split_key) {
    int mid = tree->order / 2;
    
    BPlusNode *new_node = create_node(tree->order, NODE_INTERNAL);
    
    // Copy upper half to new node
    new_node->num_keys = node->num_keys - mid - 1;
    for (int i = 0; i < new_node->num_keys; i++) {
        new_node->keys[i] = node->keys[mid + 1 + i];
        new_node->values[i + 1] = node->values[mid + 1 + i];
        ((BPlusNode *)new_node->values[i + 1])->parent = new_node;
    }
    new_node->values[0] = node->values[mid + 1];
    ((BPlusNode *)new_node->values[0])->parent = new_node;
    
    // Set split key
    *split_key = node->keys[mid];
    
    // Update old node
    node->num_keys = mid;
    new_node->parent = node->parent;
}

static void insert_in_internal(BPlusNode *node, uint64_t key, void *child, int (*cmp)(uint64_t, uint64_t)) {
    int i = node->num_keys - 1;
    
    // Find insertion position
    while (i >= 0 && cmp(key, node->keys[i]) < 0) {
        node->keys[i + 1] = node->keys[i];
        node->values[i + 2] = node->values[i + 1];
        i--;
    }
    
    node->keys[i + 1] = key;
    node->values[i + 2] = child;
    node->num_keys++;
}

static void insert_in_parent(BPlusTree *tree, BPlusNode *left, uint64_t key, BPlusNode *right) {
    if (left == tree->root) {
        // Create new root
        BPlusNode *new_root = create_node(tree->order, NODE_INTERNAL);
        new_root->keys[0] = key;
        new_root->values[0] = left;
        new_root->values[1] = right;
        new_root->num_keys = 1;
        
        left->parent = new_root;
        right->parent = new_root;
        tree->root = new_root;
        return;
    }
    
    BPlusNode *parent = left->parent;
    
    // Insert in parent
    if (parent->num_keys < parent->max_keys) {
        insert_in_internal(parent, key, right, tree->compare);
        right->parent = parent;
    } else {
        // Parent is full, need to split
        insert_in_internal(parent, key, right, tree->compare);
        right->parent = parent;
        
        uint64_t split_key;
        BPlusNode *new_parent = create_node(tree->order, NODE_INTERNAL);
        split_internal(tree, parent, &split_key);
        
        // Determine which parent contains the new child
        bool in_left = false;
        for (int i = 0; i <= parent->num_keys; i++) {
            if (parent->values[i] == right) {
                in_left = true;
                break;
            }
        }
        
        if (!in_left) {
            // Move new_parent content
            new_parent->num_keys = parent->num_keys - (tree->order / 2);
            int start = tree->order / 2 + 1;
            for (int i = 0; i < new_parent->num_keys; i++) {
                new_parent->keys[i] = parent->keys[start + i];
                new_parent->values[i + 1] = parent->values[start + i];
                ((BPlusNode *)new_parent->values[i + 1])->parent = new_parent;
            }
            new_parent->values[0] = parent->values[start];
            ((BPlusNode *)new_parent->values[0])->parent = new_parent;
            parent->num_keys = tree->order / 2;
        }
        
        insert_in_parent(tree, parent, split_key, new_parent);
    }
}

void bplus_insert(BPlusTree *tree, uint64_t key, void *value) {
    if (!tree || !value) return;
    
    BPlusNode *leaf = find_leaf(tree, key);
    
    // Check if key already exists (update)
    for (int i = 0; i < leaf->num_keys; i++) {
        if (tree->compare(key, leaf->keys[i]) == 0) {
            if (tree->free_data) {
                tree->free_data(leaf->values[i]);
            }
            leaf->values[i] = value;
            return;
        }
    }
    
    // Check if leaf has space
    if (leaf->num_keys < leaf->max_keys) {
        insert_in_leaf(leaf, key, value, tree->compare);
        tree->size++;
    } else {
        // Leaf is full, need to split
        insert_in_leaf(leaf, key, value, tree->compare);
        
        uint64_t split_key;
        BPlusNode *new_leaf = create_node(tree->order, NODE_LEAF);
        split_leaf(tree, leaf, &split_key);
        
        // Move upper half to new leaf
        new_leaf->num_keys = leaf->num_keys - (tree->order / 2);
        for (int i = 0; i < new_leaf->num_keys; i++) {
            new_leaf->keys[i] = leaf->keys[tree->order / 2 + i];
            new_leaf->values[i] = leaf->values[tree->order / 2 + i];
        }
        leaf->num_keys = tree->order / 2;
        
        new_leaf->next = leaf->next;
        leaf->next = new_leaf;
        split_key = new_leaf->keys[0];
        
        insert_in_parent(tree, leaf, split_key, new_leaf);
        tree->size++;
    }
}

// ==================== DELETION OPERATIONS ====================

bool bplus_delete(BPlusTree *tree, uint64_t key) {
    if (!tree || !tree->root) return false;
    
    BPlusNode *leaf = find_leaf(tree, key);
    
    // Find key in leaf
    int index = -1;
    for (int i = 0; i < leaf->num_keys; i++) {
        if (tree->compare(key, leaf->keys[i]) == 0) {
            index = i;
            break;
        }
    }
    
    if (index == -1) return false; // Key not found
    
    // Free data
    if (tree->free_data) {
        tree->free_data(leaf->values[index]);
    }
    
    // Shift elements
    for (int i = index; i < leaf->num_keys - 1; i++) {
        leaf->keys[i] = leaf->keys[i + 1];
        leaf->values[i] = leaf->values[i + 1];
    }
    leaf->num_keys--;
    tree->size--;
    
    // For simplicity, we're not handling underflow/merging in this implementation
    // A complete implementation would handle redistribution and merging
    
    return true;
}

// ==================== RANGE QUERY OPERATIONS ====================

BPlusTreeIterator *bplus_range_search(BPlusTree *tree, uint64_t start_key, uint64_t end_key) {
    if (!tree || !tree->root) return NULL;
    
    BPlusTreeIterator *iter = (BPlusTreeIterator *)malloc(sizeof(BPlusTreeIterator));
    assert(iter != NULL);
    
    iter->current_node = find_leaf(tree, start_key);
    iter->current_index = 0;
    iter->end_key = end_key;
    iter->has_end = true;
    
    // Find starting position
    while (iter->current_index < iter->current_node->num_keys &&
           tree->compare(iter->current_node->keys[iter->current_index], start_key) < 0) {
        iter->current_index++;
    }
    
    return iter;
}

void *bplus_iterator_next(BPlusTreeIterator *iter) {
    if (!iter || !iter->current_node) return NULL;
    
    // Check if we've exceeded end key
    if (iter->has_end && iter->current_index < iter->current_node->num_keys) {
        if (uint64_compare(iter->current_node->keys[iter->current_index], iter->end_key) > 0) {
            return NULL;
        }
    }
    
    // Check if current node is exhausted
    if (iter->current_index >= iter->current_node->num_keys) {
        iter->current_node = iter->current_node->next;
        iter->current_index = 0;
        
        if (!iter->current_node) return NULL;
    }
    
    void *value = iter->current_node->values[iter->current_index];
    iter->current_index++;
    
    return value;
}

void bplus_iterator_free(BPlusTreeIterator *iter) {
    if (iter) free(iter);
}

// ==================== TRAVERSAL ====================

void bplus_traverse_inorder(BPlusTree *tree, void (*callback)(uint64_t key, void *value)) {
    if (!tree || !tree->root || !callback) return;
    
    // Find leftmost leaf
    BPlusNode *leaf = tree->root;
    while (leaf->type != NODE_LEAF) {
        leaf = (BPlusNode *)leaf->values[0];
    }
    
    // Traverse all leaves
    while (leaf) {
        for (int i = 0; i < leaf->num_keys; i++) {
            callback(leaf->keys[i], leaf->values[i]);
        }
        leaf = leaf->next;
    }
}

uint64_t bplus_get_min_key(BPlusTree *tree) {
    if (!tree || !tree->root || tree->size == 0) return 0;
    
    BPlusNode *node = tree->root;
    while (node->type != NODE_LEAF) {
        node = (BPlusNode *)node->values[0];
    }
    
    return node->keys[0];
}

uint64_t bplus_get_max_key(BPlusTree *tree) {
    if (!tree || !tree->root || tree->size == 0) return 0;
    
    BPlusNode *node = tree->root;
    while (node->type != NODE_LEAF) {
        node = (BPlusNode *)node->values[node->num_keys];
    }
    
    return node->keys[node->num_keys - 1];
}

// ==================== UTILITY FUNCTIONS ====================

static void free_tree_recursive(BPlusNode *node, void (*free_data)(void*)) {
    if (!node) return;
    
    if (node->type == NODE_INTERNAL) {
        for (int i = 0; i <= node->num_keys; i++) {
            free_tree_recursive((BPlusNode *)node->values[i], free_data);
        }
    }
    
    free_node(node, (node->type == NODE_LEAF) ? free_data : NULL);
}

void bplus_free(BPlusTree *tree) {
    if (!tree) return;
    
    free_tree_recursive(tree->root, tree->free_data);
    free(tree);
}

static int get_height_recursive(BPlusNode *node) {
    if (!node) return 0;
    
    if (node->type == NODE_LEAF) return 1;
    
    return 1 + get_height_recursive((BPlusNode *)node->values[0]);
}

int bplus_get_height(BPlusTree *tree) {
    if (!tree || !tree->root) return 0;
    return get_height_recursive(tree->root);
}

uint64_t bplus_get_size(BPlusTree *tree) {
    return tree ? tree->size : 0;
}

// ==================== DEBUGGING ====================

static void print_node(BPlusNode *node, int level) {
    if (!node) return;
    
    for (int i = 0; i < level; i++) printf("  ");
    
    printf("[%s] Keys: ", (node->type == NODE_LEAF) ? "LEAF" : "INT ");
    for (int i = 0; i < node->num_keys; i++) {
        printf("%lu ", node->keys[i]);
    }
    printf("\n");
    
    if (node->type == NODE_INTERNAL) {
        for (int i = 0; i <= node->num_keys; i++) {
            print_node((BPlusNode *)node->values[i], level + 1);
        }
    }
}

void bplus_print_tree(BPlusTree *tree) {
    if (!tree || !tree->root) {
        printf("Empty tree\n");
        return;
    }
    
    printf("\n========== B+ Tree Structure ==========\n");
    print_node(tree->root, 0);
    printf("=======================================\n\n");
}

void bplus_print_statistics(BPlusTree *tree) {
    if (!tree) {
        printf("NULL tree\n");
        return;
    }
    
    printf("\n========== B+ Tree Statistics ==========\n");
    printf("Order: %d\n", tree->order);
    printf("Size: %lu elements\n", tree->size);
    printf("Height: %d\n", bplus_get_height(tree));
    printf("=========================================\n\n");
}
