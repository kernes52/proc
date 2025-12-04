#include <gtest/gtest.h>

extern "C" {
    #include "c_list.h"
}

// Тест створення списку
TEST(CListTest, CreateList) {
    c_list *list = create_list(2);
    ASSERT_NE(list, nullptr);
    EXPECT_EQ(list->get_size(list), 0);
    EXPECT_EQ(list->get_capacity(list), 2);
    list->free_list(list);
}

// Тест append
TEST(CListTest, AppendInt) {
    c_list *list = create_list(2);
    int val = 42;
    
    int result = list->append(list, &val, int_type);
    EXPECT_EQ(result, 0);
    EXPECT_EQ(list->get_size(list), 1);
    
    list->free_list(list);
}

// Тест append кількох елементів
TEST(CListTest, AppendMultiple) {
    c_list *list = create_list(2);
    
    int a = 1, b = 2, c = 3;
    list->append(list, &a, int_type);
    list->append(list, &b, int_type);
    list->append(list, &c, int_type);
    
    EXPECT_EQ(list->get_size(list), 3);
    EXPECT_GE(list->get_capacity(list), 3);
    
    list->free_list(list);
}

// Тест pop
TEST(CListTest, PopElement) {
    c_list *list = create_list(2);
    int val = 10;
    
    list->append(list, &val, int_type);
    EXPECT_EQ(list->get_size(list), 1);
    
    int result = list->pop(list);
    EXPECT_EQ(result, 0);
    EXPECT_EQ(list->get_size(list), 0);
    
    list->free_list(list);
}

// Тест pop з пустого списку
TEST(CListTest, PopFromEmpty) {
    c_list *list = create_list(2);
    
    int result = list->pop(list);
    EXPECT_EQ(result, -1);
    
    list->free_list(list);
}

// Тест remove_item для int
TEST(CListTest, RemoveItemInt) {
    c_list *list = create_list(2);
    
    int a = 1, b = 2, c = 3;
    list->append(list, &a, int_type);
    list->append(list, &b, int_type);
    list->append(list, &c, int_type);
    
    int to_remove = 2;
    list->remove_item(list, &to_remove, int_type);
    
    EXPECT_EQ(list->get_size(list), 2);
    
    list->free_list(list);
}

// Тест remove_item для string
TEST(CListTest, RemoveItemString) {
    c_list *list = create_list(2);
    
    char s1[] = "hello";
    char s2[] = "world";
    char s3[] = "test";
    
    list->append(list, s1, string_type);
    list->append(list, s2, string_type);
    list->append(list, s3, string_type);
    
    char to_remove[] = "world";
    list->remove_item(list, to_remove, string_type);
    
    EXPECT_EQ(list->get_size(list), 2);
    
    list->free_list(list);
}

// Тест remove_item якщо не знайдено
TEST(CListTest, RemoveItemNotFound) {
    c_list *list = create_list(2);
    
    int a = 1, b = 2;
    list->append(list, &a, int_type);
    list->append(list, &b, int_type);
    
    int to_remove = 99;
    list->remove_item(list, &to_remove, int_type);
    
    EXPECT_EQ(list->get_size(list), 2);
    
    list->free_list(list);
}

// Тест sort для int
TEST(CListTest, SortIntegers) {
    c_list *list = create_list(4);
    
    int a = 5, b = 2, c = 8, d = 1;
    list->append(list, &a, int_type);
    list->append(list, &b, int_type);
    list->append(list, &c, int_type);
    list->append(list, &d, int_type);
    
    list->sort(list);
    
    EXPECT_EQ(*(int*)list->data[0], 1);
    EXPECT_EQ(*(int*)list->data[1], 2);
    EXPECT_EQ(*(int*)list->data[2], 5);
    EXPECT_EQ(*(int*)list->data[3], 8);
    
    list->free_list(list);
}

// Тест sort для float
TEST(CListTest, SortFloats) {
    c_list *list = create_list(3);
    
    float a = 3.5f, b = 1.2f, c = 2.8f;
    list->append(list, &a, float_type);
    list->append(list, &b, float_type);
    list->append(list, &c, float_type);
    
    list->sort(list);
    
    EXPECT_FLOAT_EQ(*(float*)list->data[0], 1.2f);
    EXPECT_FLOAT_EQ(*(float*)list->data[1], 2.8f);
    EXPECT_FLOAT_EQ(*(float*)list->data[2], 3.5f);
    
    list->free_list(list);
}

// Тест sort для strings
TEST(CListTest, SortStrings) {
    c_list *list = create_list(3);
    
    char s1[] = "cherry";
    char s2[] = "apple";
    char s3[] = "banana";
    
    list->append(list, s1, string_type);
    list->append(list, s2, string_type);
    list->append(list, s3, string_type);
    
    list->sort(list);
    
    EXPECT_STREQ((char*)list->data[0], "apple");
    EXPECT_STREQ((char*)list->data[1], "banana");
    EXPECT_STREQ((char*)list->data[2], "cherry");
    
    list->free_list(list);
}

// Task 2: dump_list_to_file
TEST(CListFileTest, DumpToFile) {
    c_list *list = create_list(2);
    
    int i = 42;
    float f = 3.14f;
    char s[] = "hello";
    
    list->append(list, &i, int_type);
    list->append(list, &f, float_type);
    list->append(list, s, string_type);
    
    int result = dump_list_to_file(list, "test_output.txt");
    EXPECT_EQ(result, 0);
    
    list->free_list(list);
    remove("test_output.txt");
}

// Task 2: create_list_from_file
TEST(CListFileTest, CreateFromFile) {
    FILE *f = fopen("test_input.txt", "w");
    fprintf(f, "i:10\n");
    fprintf(f, "f:2.5\n");
    fprintf(f, "s:test\n");
    fclose(f);
    
    c_list *list = create_list_from_file("test_input.txt");
    ASSERT_NE(list, nullptr);
    EXPECT_EQ(list->get_size(list), 3);
    
    EXPECT_EQ(*(int*)list->data[0], 10);
    EXPECT_FLOAT_EQ(*(float*)list->data[1], 2.5f);
    EXPECT_STREQ((char*)list->data[2], "test");
    
    for (size_t i = 0; i < list->size; i++) {
        free(list->data[i]);
    }
    list->free_list(list);
    remove("test_input.txt");
}

// Task 2: round-trip test
TEST(CListFileTest, RoundTrip) {
    c_list *list1 = create_list(2);
    
    int *i = (int*)malloc(sizeof(int));
    *i = 100;
    float *f = (float*)malloc(sizeof(float));
    *f = 9.99f;
    char *s = (char*)malloc(6);
    strcpy(s, "world");
    
    list1->append(list1, i, int_type);
    list1->append(list1, f, float_type);
    list1->append(list1, s, string_type);
    
    dump_list_to_file(list1, "roundtrip.txt");
    
    c_list *list2 = create_list_from_file("roundtrip.txt");
    ASSERT_NE(list2, nullptr);
    EXPECT_EQ(list2->get_size(list2), 3);
    
    EXPECT_EQ(*(int*)list2->data[0], 100);
    EXPECT_FLOAT_EQ(*(float*)list2->data[1], 9.99f);
    EXPECT_STREQ((char*)list2->data[2], "world");
    
    free(i); free(f); free(s);
    list1->free_list(list1);
    
    for (size_t j = 0; j < list2->size; j++) {
        free(list2->data[j]);
    }
    list2->free_list(list2);
    remove("roundtrip.txt");
}

// Тест файл не існує
TEST(CListFileTest, FileNotFound) {
    c_list *list = create_list_from_file("does_not_exist.txt");
    EXPECT_EQ(list, nullptr);
}

int main(int argc, char **argv) {
    testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}