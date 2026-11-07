#include <stdlib.h>
#include <string.h>

#include "../include/unity.h"
#include "../../include//huffman.h"


void setUp(void) {}
void tearDown(void) {}

// Test 1: Verify that null arguments return an error
void test_huffman_null_arguments(void) {
    HuffmanTree *tree = NULL;
    HuffmanCodeTable table;
    size_t frequencies[256] = {0};

    TEST_ASSERT_EQUAL_INT(1, huffman_tree_build(NULL, &tree));
    TEST_ASSERT_EQUAL_INT(1, huffman_tree_build(frequencies, NULL));
    TEST_ASSERT_EQUAL_INT(1, huffman_generate_codes(NULL, &table));
    TEST_ASSERT_EQUAL_INT(1, huffman_generate_codes(tree, NULL));
}

// Test 2: Empty file case (all frequencies are 0)
void test_huffman_empty_data(void) {
    HuffmanTree *tree = NULL;
    size_t frequencies[256] = {0};

    TEST_ASSERT_EQUAL_INT(0, huffman_tree_build(frequencies, &tree));
    TEST_ASSERT_NOT_NULL(tree);
    TEST_ASSERT_NULL(tree->root);

    huffman_tree_free(tree);
}

// Test 3: Edge case with a single distinct character
void test_huffman_single_character(void) {
    HuffmanTree *tree = NULL;
    HuffmanCodeTable table;
    size_t frequencies[256] = {0};
    frequencies['A'] = 10;

    TEST_ASSERT_EQUAL_INT(0, huffman_tree_build(frequencies, &tree));
    TEST_ASSERT_NOT_NULL(tree);
    TEST_ASSERT_NOT_NULL(tree->root);

    TEST_ASSERT_EQUAL_INT(0, huffman_generate_codes(tree, &table));
    TEST_ASSERT_EQUAL_size_t(1, table.codes['A'].length);
    TEST_ASSERT_EQUAL_STRING("0", table.codes['A'].bits);

    huffman_tree_free(tree);
}

// Test 4: Multiple frequencies case (classic example)
void test_huffman_normal_distribution(void) {
    HuffmanTree *tree = NULL;
    HuffmanCodeTable table;
    size_t frequencies[256] = {0};

    // 'A': 5 times, 'B': 2 times, 'C': 1 time
    frequencies['A'] = 5;
    frequencies['B'] = 2;
    frequencies['C'] = 1;

    TEST_ASSERT_EQUAL_INT(0, huffman_tree_build(frequencies, &tree));
    TEST_ASSERT_NOT_NULL(tree);
    TEST_ASSERT_NOT_NULL(tree->root);
    TEST_ASSERT_EQUAL_size_t(8, tree->root->frequency);

    TEST_ASSERT_EQUAL_INT(0, huffman_generate_codes(tree, &table));

    // The most frequent character should have a shorter or equal code length
    TEST_ASSERT_TRUE(table.codes['A'].length <= table.codes['B'].length);
    TEST_ASSERT_TRUE(table.codes['B'].length <= table.codes['C'].length);

    huffman_tree_free(tree);
}

// Helper function to allocate a simple node for heap tests
static Node* create_test_node(unsigned char ch, size_t freq) {
    Node *node = malloc(sizeof(Node));
    if (node) {
        node->character = ch;
        node->frequency = freq;
        node->left = NULL;
        node->right = NULL;
    }
    return node;
}

void test_min_heap_insert_and_extract_order(void) {
    MinHeap *heap = NULL;
    TEST_ASSERT_EQUAL_INT(0, init_heap(10, &heap));

    // Insert nodes with unordered frequencies: 50, 10, 30, 5, 20
    insert_heap(heap, create_test_node('A', 50));
    insert_heap(heap, create_test_node('B', 10));
    insert_heap(heap, create_test_node('C', 30));
    insert_heap(heap, create_test_node('D', 5));
    insert_heap(heap, create_test_node('E', 20));

    Node *extracted = NULL;

    // Should extract in ascending order: 5, 10, 20, 30, 50
    TEST_ASSERT_EQUAL_INT(0, extract_min(heap, &extracted));
    TEST_ASSERT_EQUAL_size_t(5, extracted->frequency);
    free(extracted);

    TEST_ASSERT_EQUAL_INT(0, extract_min(heap, &extracted));
    TEST_ASSERT_EQUAL_size_t(10, extracted->frequency);
    free(extracted);

    TEST_ASSERT_EQUAL_INT(0, extract_min(heap, &extracted));
    TEST_ASSERT_EQUAL_size_t(20, extracted->frequency);
    free(extracted);

    TEST_ASSERT_EQUAL_INT(0, extract_min(heap, &extracted));
    TEST_ASSERT_EQUAL_size_t(30, extracted->frequency);
    free(extracted);

    TEST_ASSERT_EQUAL_INT(0, extract_min(heap, &extracted));
    TEST_ASSERT_EQUAL_size_t(50, extracted->frequency);
    free(extracted);

    free_heap(heap);
}

void test_min_heap_extract_from_empty_fails(void) {
    MinHeap *heap = NULL;
    TEST_ASSERT_EQUAL_INT(0, init_heap(5, &heap));

    Node *extracted = NULL;
    TEST_ASSERT_EQUAL_INT(1, extract_min(heap, &extracted));
    TEST_ASSERT_NULL(extracted);

    free_heap(heap);
}

void test_min_heap_auto_resize_on_overflow(void) {
    MinHeap *heap = NULL;
    // Initial capacity of 2
    TEST_ASSERT_EQUAL_INT(0, init_heap(2, &heap));

    // Insert 4 items (forces realloc resize)
    TEST_ASSERT_EQUAL_INT(0, insert_heap(heap, create_test_node('A', 40)));
    TEST_ASSERT_EQUAL_INT(0, insert_heap(heap, create_test_node('B', 10)));
    TEST_ASSERT_EQUAL_INT(0, insert_heap(heap, create_test_node('C', 20)));
    TEST_ASSERT_EQUAL_INT(0, insert_heap(heap, create_test_node('D', 30)));

    TEST_ASSERT_TRUE(heap->capacity >= 4);
    TEST_ASSERT_EQUAL_size_t(4, heap->size);

    Node *extracted = NULL;
    while (extract_min(heap, &extracted) == 0) {
        free(extracted);
    }

    free_heap(heap);
}

void test_min_heap_null_arguments_fail(void) {
    MinHeap *heap = NULL;
    Node *node = create_test_node('A', 1);

    TEST_ASSERT_EQUAL_INT(1, init_heap(0, &heap));
    TEST_ASSERT_EQUAL_INT(1, init_heap(10, NULL));

    TEST_ASSERT_EQUAL_INT(0, init_heap(10, &heap));
    TEST_ASSERT_EQUAL_INT(1, insert_heap(NULL, node));
    TEST_ASSERT_EQUAL_INT(1, insert_heap(heap, NULL));
    TEST_ASSERT_EQUAL_INT(1, extract_min(NULL, &node));
    TEST_ASSERT_EQUAL_INT(1, extract_min(heap, NULL));

    free(node);
    free_heap(heap);
}

void test_min_heap_top_operation(void) {
    MinHeap *heap = NULL;
    TEST_ASSERT_EQUAL_INT(0, init_heap(5, &heap));

    Node *node = NULL;
    // Top on empty heap must fail
    TEST_ASSERT_EQUAL_INT(1, top(heap, &node));

    insert_heap(heap, create_test_node('X', 15));
    insert_heap(heap, create_test_node('Y', 5));

    // Top should return minimum (5) without decreasing size
    TEST_ASSERT_EQUAL_INT(0, top(heap, &node));
    TEST_ASSERT_EQUAL_size_t(5, node->frequency);
    TEST_ASSERT_EQUAL_size_t(2, heap->size);

    while (extract_min(heap, &node) == 0) {
        free(node);
    }
    free_heap(heap);
}




int main(void) {
    UNITY_BEGIN();
    RUN_TEST(test_huffman_null_arguments);
    RUN_TEST(test_huffman_empty_data);
    RUN_TEST(test_huffman_single_character);
    RUN_TEST(test_huffman_normal_distribution);
    RUN_TEST(test_min_heap_insert_and_extract_order);
    RUN_TEST(test_min_heap_extract_from_empty_fails);
    RUN_TEST(test_min_heap_auto_resize_on_overflow);
    RUN_TEST(test_min_heap_null_arguments_fail);
    RUN_TEST(test_min_heap_top_operation);
    return UNITY_END();
}

