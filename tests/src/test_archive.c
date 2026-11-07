#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "unity.h"
#include "archive.h"

static const char *TEST_IN = "tests/assets/temp_test_in.txt";
static const char *TEST_OUT = "tests/assets/temp_test_out.bin";

void setUp(void) {}

void tearDown(void) {
    remove(TEST_IN);
    remove(TEST_OUT);
}

static void create_dummy_file(const char *path, const char *content, size_t size) {
    FILE *f = fopen(path, "wb");
    TEST_ASSERT_NOT_NULL(f);
    if (size > 0 && content != NULL) {
        TEST_ASSERT_EQUAL_size_t(size, fwrite(content, 1, size, f));
    }
    fclose(f);
}

void test_archive_null_arguments(void) {
    TEST_ASSERT_EQUAL_INT(1, archive_file(NULL, TEST_OUT));
    TEST_ASSERT_EQUAL_INT(1, archive_file(TEST_IN, NULL));
    TEST_ASSERT_EQUAL_INT(1, archive_file(NULL, NULL));
}

void test_archive_nonexistent_input_file(void) {
    TEST_ASSERT_EQUAL_INT(1, archive_file("tests/assets/non_existent_file.xyz", TEST_OUT));
}

void test_archive_empty_file(void) {
    create_dummy_file(TEST_IN, "", 0);

    TEST_ASSERT_EQUAL_INT(0, archive_file(TEST_IN, TEST_OUT));

    FILE *out = fopen(TEST_OUT, "rb");
    TEST_ASSERT_NOT_NULL(out);
    fclose(out);
}

void test_archive_normal_file(void) {
    const char *text = "ABRACADABRA_TEST_FOR_HUFFMAN_COMPRESSION";
    create_dummy_file(TEST_IN, text, strlen(text));

    TEST_ASSERT_EQUAL_INT(0, archive_file(TEST_IN, TEST_OUT));

    // El archivo de salida debe existir y tener un tamaño mayor a 0
    FILE *out = fopen(TEST_OUT, "rb");
    TEST_ASSERT_NOT_NULL(out);
    fseek(out, 0, SEEK_END);
    long size = ftell(out);
    TEST_ASSERT_TRUE(size > 0);
    fclose(out);
}

int main(void) {
    UNITY_BEGIN();
    RUN_TEST(test_archive_null_arguments);
    RUN_TEST(test_archive_nonexistent_input_file);
    RUN_TEST(test_archive_empty_file);
    RUN_TEST(test_archive_normal_file);
    return UNITY_END();
}