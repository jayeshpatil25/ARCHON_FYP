#ifndef BPLUSTREE_H
#define BPLUSTREE_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <stdint.h>

// B+ Tree Configuration
#define MEDICATION_TREE_ORDER 64
#define BATCH_TREE_ORDER 128
#define SUPPLIER_TREE_ORDER 64

// B+ Tree Node Types
typedef enum {
    NODE_INTERNAL,
    NODE_LEAF
} NodeType;

// Generic B+ Tree Node
typedef struct BPlusNode {
    NodeType type;
    int num_keys;
    uint64_t *keys;           // Array of keys
    void **values;            // Array of pointers (data for leaf, children for internal)
    struct BPlusNode *next;   // Link to next leaf node (for leaf nodes only)
    struct BPlusNode *parent; // Parent node pointer
    int max_keys;             // Maximum keys this node can hold
} BPlusNode;

// B+ Tree Structure
typedef struct BPlusTree {
    BPlusNode *root;
    int order;                // Order of the tree (max children)
    int (*compare)(uint64_t, uint64_t);  // Key comparison function
    void (*free_data)(void*); // Function to free data stored in tree
    uint64_t size;            // Number of elements in tree
} BPlusTree;

// Iteration structure for range queries
typedef struct BPlusTreeIterator {
    BPlusNode *current_node;
    int current_index;
    uint64_t end_key;
    bool has_end;
} BPlusTreeIterator;

// Core B+ Tree Operations
BPlusTree *bplus_create(int order, int (*cmp)(uint64_t, uint64_t), void (*free_fn)(void*));
void bplus_insert(BPlusTree *tree, uint64_t key, void *value);
void *bplus_search(BPlusTree *tree, uint64_t key);
bool bplus_delete(BPlusTree *tree, uint64_t key);
void bplus_free(BPlusTree *tree);

// Advanced Operations
BPlusTreeIterator *bplus_range_search(BPlusTree *tree, uint64_t start_key, uint64_t end_key);
void *bplus_iterator_next(BPlusTreeIterator *iter);
void bplus_iterator_free(BPlusTreeIterator *iter);
void bplus_traverse_inorder(BPlusTree *tree, void (*callback)(uint64_t key, void *value));
uint64_t bplus_get_min_key(BPlusTree *tree);
uint64_t bplus_get_max_key(BPlusTree *tree);

// Statistics and Debugging
void bplus_print_tree(BPlusTree *tree);
void bplus_print_statistics(BPlusTree *tree);
int bplus_get_height(BPlusTree *tree);
uint64_t bplus_get_size(BPlusTree *tree);

// Helper comparison functions
int uint64_compare(uint64_t a, uint64_t b);
int string_key_compare(uint64_t a, uint64_t b); // For hash-based string keys

#endif // BPLUSTREE_H
