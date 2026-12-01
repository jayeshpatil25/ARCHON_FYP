#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include "bplustree.h"

// Test data structures
typedef struct TestMedication {
    char id[16];
    char name[64];
    int quantity;
    float price;
} TestMedication;

// Linked list node for comparison
typedef struct ListNode {
    uint64_t key;
    void *data;
    struct ListNode *next;
} ListNode;

// Performance metrics
typedef struct PerformanceMetrics {
    double insert_time;
    double search_time;
    double delete_time;
    double range_query_time;
    int total_operations;
    size_t memory_used;
} PerformanceMetrics;

// ==================== LINKED LIST OPERATIONS ====================

ListNode *list_insert(ListNode *head, uint64_t key, void *data) {
    ListNode *new_node = (ListNode *)malloc(sizeof(ListNode));
    new_node->key = key;
    new_node->data = data;
    new_node->next = head;
    return new_node;
}

void *list_search(ListNode *head, uint64_t key) {
    while (head) {
        if (head->key == key) {
            return head->data;
        }
        head = head->next;
    }
    return NULL;
}

ListNode *list_delete(ListNode *head, uint64_t key) {
    if (!head) return NULL;
    
    if (head->key == key) {
        ListNode *temp = head->next;
        free(head);
        return temp;
    }
    
    ListNode *curr = head;
    while (curr->next) {
        if (curr->next->key == key) {
            ListNode *temp = curr->next;
            curr->next = temp->next;
            free(temp);
            break;
        }
        curr = curr->next;
    }
    return head;
}

void list_free(ListNode *head) {
    while (head) {
        ListNode *temp = head;
        head = head->next;
        free(temp->data);
        free(temp);
    }
}

size_t list_memory_usage(ListNode *head) {
    size_t size = 0;
    while (head) {
        size += sizeof(ListNode);
        head = head->next;
    }
    return size;
}

// ==================== TEST DATA GENERATION ====================

TestMedication *generate_medication(int index) {
    TestMedication *med = (TestMedication *)malloc(sizeof(TestMedication));
    sprintf(med->id, "MED%05d", index);
    sprintf(med->name, "Medication_%d", index);
    med->quantity = 100 + (rand() % 900);
    med->price = 10.0 + (rand() % 990) / 10.0;
    return med;
}

// ==================== PERFORMANCE TESTING ====================

void test_bplustree_insert(int num_elements, PerformanceMetrics *metrics) {
    printf("\n[B+ Tree] Testing INSERT with %d elements...\n", num_elements);
    
    BPlusTree *tree = bplus_create(MEDICATION_TREE_ORDER, uint64_compare, free);
    
    clock_t start = clock();
    
    for (int i = 0; i < num_elements; i++) {
        TestMedication *med = generate_medication(i);
        bplus_insert(tree, (uint64_t)i, med);
    }
    
    clock_t end = clock();
    metrics->insert_time = ((double)(end - start)) / CLOCKS_PER_SEC;
    metrics->total_operations = num_elements;
    
    // Estimate memory
    metrics->memory_used = sizeof(BPlusTree) + 
                          (bplus_get_height(tree) * sizeof(BPlusNode) * 50); // Rough estimate
    
    printf("  Time: %.6f seconds\n", metrics->insert_time);
    printf("  Ops/sec: %.2f\n", num_elements / metrics->insert_time);
    printf("  Memory: ~%zu KB\n", metrics->memory_used / 1024);
    
    bplus_free(tree);
}

void test_linkedlist_insert(int num_elements, PerformanceMetrics *metrics) {
    printf("\n[Linked List] Testing INSERT with %d elements...\n", num_elements);
    
    ListNode *head = NULL;
    
    clock_t start = clock();
    
    for (int i = 0; i < num_elements; i++) {
        TestMedication *med = generate_medication(i);
        head = list_insert(head, (uint64_t)i, med);
    }
    
    clock_t end = clock();
    metrics->insert_time = ((double)(end - start)) / CLOCKS_PER_SEC;
    metrics->total_operations = num_elements;
    metrics->memory_used = list_memory_usage(head);
    
    printf("  Time: %.6f seconds\n", metrics->insert_time);
    printf("  Ops/sec: %.2f\n", num_elements / metrics->insert_time);
    printf("  Memory: %zu KB\n", metrics->memory_used / 1024);
    
    list_free(head);
}

void test_bplustree_search(int num_elements, int num_searches, PerformanceMetrics *metrics) {
    printf("\n[B+ Tree] Testing SEARCH with %d elements, %d searches...\n", 
           num_elements, num_searches);
    
    BPlusTree *tree = bplus_create(MEDICATION_TREE_ORDER, uint64_compare, free);
    
    // Insert data
    for (int i = 0; i < num_elements; i++) {
        TestMedication *med = generate_medication(i);
        bplus_insert(tree, (uint64_t)i, med);
    }
    
    // Perform searches
    clock_t start = clock();
    int found = 0;
    
    for (int i = 0; i < num_searches; i++) {
        uint64_t key = rand() % num_elements;
        void *result = bplus_search(tree, key);
        if (result) found++;
    }
    
    clock_t end = clock();
    metrics->search_time = ((double)(end - start)) / CLOCKS_PER_SEC;
    metrics->total_operations = num_searches;
    
    printf("  Time: %.6f seconds\n", metrics->search_time);
    printf("  Ops/sec: %.2f\n", num_searches / metrics->search_time);
    printf("  Found: %d/%d\n", found, num_searches);
    
    bplus_free(tree);
}

void test_linkedlist_search(int num_elements, int num_searches, PerformanceMetrics *metrics) {
    printf("\n[Linked List] Testing SEARCH with %d elements, %d searches...\n", 
           num_elements, num_searches);
    
    ListNode *head = NULL;
    
    // Insert data
    for (int i = 0; i < num_elements; i++) {
        TestMedication *med = generate_medication(i);
        head = list_insert(head, (uint64_t)i, med);
    }
    
    // Perform searches
    clock_t start = clock();
    int found = 0;
    
    for (int i = 0; i < num_searches; i++) {
        uint64_t key = rand() % num_elements;
        void *result = list_search(head, key);
        if (result) found++;
    }
    
    clock_t end = clock();
    metrics->search_time = ((double)(end - start)) / CLOCKS_PER_SEC;
    metrics->total_operations = num_searches;
    
    printf("  Time: %.6f seconds\n", metrics->search_time);
    printf("  Ops/sec: %.2f\n", num_searches / metrics->search_time);
    printf("  Found: %d/%d\n", found, num_searches);
    
    list_free(head);
}

void test_range_query(int num_elements) {
    printf("\n[B+ Tree] Testing RANGE QUERY with %d elements...\n", num_elements);
    
    BPlusTree *tree = bplus_create(MEDICATION_TREE_ORDER, uint64_compare, free);
    
    // Insert data
    for (int i = 0; i < num_elements; i++) {
        TestMedication *med = generate_medication(i);
        bplus_insert(tree, (uint64_t)i, med);
    }
    
    // Perform range query
    uint64_t start_key = num_elements / 4;
    uint64_t end_key = (num_elements * 3) / 4;
    
    clock_t start = clock();
    
    BPlusTreeIterator *iter = bplus_range_search(tree, start_key, end_key);
    int count = 0;
    
    void *data;
    while ((data = bplus_iterator_next(iter)) != NULL) {
        count++;
    }
    
    clock_t end = clock();
    double time_taken = ((double)(end - start)) / CLOCKS_PER_SEC;
    
    printf("  Range: [%lu, %lu]\n", start_key, end_key);
    printf("  Results found: %d\n", count);
    printf("  Time: %.6f seconds\n", time_taken);
    
    bplus_iterator_free(iter);
    bplus_free(tree);
}

void print_comparison_table(PerformanceMetrics *bplus_metrics, 
                           PerformanceMetrics *list_metrics,
                           const char *operation) {
    printf("\n========== %s COMPARISON ==========\n", operation);
    printf("%-20s %-15s %-15s %-15s\n", "Data Structure", "Time (s)", "Ops/sec", "Speedup");
    printf("%-20s %-15.6f %-15.2f %-15s\n", 
           "B+ Tree", 
           bplus_metrics->insert_time,
           bplus_metrics->total_operations / bplus_metrics->insert_time,
           "1.00x");
    printf("%-20s %-15.6f %-15.2f %-15.2fx\n", 
           "Linked List", 
           list_metrics->insert_time,
           list_metrics->total_operations / list_metrics->insert_time,
           list_metrics->insert_time / bplus_metrics->insert_time);
    printf("========================================\n");
}

// ==================== MAIN TEST SUITE ====================

int main() {
    srand(time(NULL));
    
    printf("\n");
    printf("╔════════════════════════════════════════════════════════════╗\n");
    printf("║   PHARMACY MANAGEMENT SYSTEM - PERFORMANCE ANALYSIS        ║\n");
    printf("║   B+ Tree vs Linked List Comparison                        ║\n");
    printf("╚════════════════════════════════════════════════════════════╝\n");
    
    int test_sizes[] = {100, 1000, 5000, 10000};
    int num_test_sizes = sizeof(test_sizes) / sizeof(test_sizes[0]);
    
    for (int i = 0; i < num_test_sizes; i++) {
        int size = test_sizes[i];
        
        printf("\n\n");
        printf("═══════════════════════════════════════════════════════════\n");
        printf("  TEST SUITE: %d Elements\n", size);
        printf("═══════════════════════════════════════════════════════════\n");
        
        // Insert tests
        PerformanceMetrics bplus_insert, list_insert;
        test_bplustree_insert(size, &bplus_insert);
        test_linkedlist_insert(size, &list_insert);
        print_comparison_table(&bplus_insert, &list_insert, "INSERT");
        
        // Search tests
        int num_searches = size / 2;
        PerformanceMetrics bplus_search, list_search;
        test_bplustree_search(size, num_searches, &bplus_search);
        test_linkedlist_search(size, num_searches, &list_search);
        
        printf("\n========== SEARCH COMPARISON ==========\n");
        printf("%-20s %-15s %-15s %-15s\n", "Data Structure", "Time (s)", "Ops/sec", "Speedup");
        printf("%-20s %-15.6f %-15.2f %-15s\n", 
               "B+ Tree", 
               bplus_search.search_time,
               bplus_search.total_operations / bplus_search.search_time,
               "1.00x");
        printf("%-20s %-15.6f %-15.2f %-15.2fx\n", 
               "Linked List", 
               list_search.search_time,
               list_search.total_operations / list_search.search_time,
               list_search.search_time / bplus_search.search_time);
        printf("========================================\n");
        
        // Range query test (B+ Tree only)
        if (size >= 1000) {
            test_range_query(size);
        }
    }
    
    printf("\n\n");
    printf("╔════════════════════════════════════════════════════════════╗\n");
    printf("║   PERFORMANCE ANALYSIS COMPLETE                            ║\n");
    printf("╚════════════════════════════════════════════════════════════╝\n\n");
    
    return 0;
}
