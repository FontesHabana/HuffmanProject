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

int main(void) {
    UNITY_BEGIN();
    RUN_TEST(test_huffman_null_arguments);
    RUN_TEST(test_huffman_empty_data);
    RUN_TEST(test_huffman_single_character);
    RUN_TEST(test_huffman_normal_distribution);
    return UNITY_END();
}