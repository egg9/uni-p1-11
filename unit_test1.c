#include <unity.h>
#include <calculations.h>
#include "grid.h"
#include "input.h"
#include <stdbool.h>
#include <stdlib.h>
#include <errno.h>

#include "utils.h"
//
// Created by mulri on 01-12-2026.
// GitHub repo: https://github.com/ThrowTheSwitch/Unity.git
void setUp(void) {

}
void tearDown(void) {

}

void test_config(void) {
    int x_size = 0, y_size = 0;
    stats_t test_grid_stats = {0};
    stats_const_t test_grid_stats_const = {0};

    int result = load_config("config.txt", &x_size, &y_size, &test_grid_stats, &test_grid_stats_const);
    TEST_ASSERT_EQUAL_INT_MESSAGE(1, result, "load_config failed, check path");
    TEST_ASSERT_TRUE_MESSAGE(x_size > 0, "x_size was not read from config.txt");
    TEST_ASSERT_TRUE_MESSAGE(y_size > 0, "y_size was not read from config.txt");

}
void test_grid_1(void){
    int x_size = 0, y_size = 0;
    stats_t test_grid_stats = {0};
    stats_const_t test_grid_stats_const = {0};
    grid_t *test_grid;
    load_config("config.txt", &x_size, &y_size, &test_grid_stats, &test_grid_stats_const);
    test_grid = create_grid(x_size, y_size);

    int result = initialize_grid(test_grid, test_grid_stats, test_grid_stats_const);

    TEST_ASSERT_EQUAL_INT(1, result);

    free_grid(test_grid);
}

void test_string2ll_1(void) {
    char buffer[7] = "wefnew";
    bool value = true;

    long long result = str2ll(buffer, &value);

    TEST_ASSERT_TRUE(value);
    TEST_ASSERT_EQUAL_INT(0, result);
}

void test_string2ll_2(void) {
    char buffer[] = "12000";
    bool value = true;

    long long result = str2ll(buffer, &value);

    TEST_ASSERT_FALSE(value);
    TEST_ASSERT_EQUAL_INT(12000, result);
}

void test_string2int_1(void) {
    char buffer[] = "abc";
    bool value = true;

    long long result = str2ll(buffer, &value);

    TEST_ASSERT_TRUE(value);
    TEST_ASSERT_EQUAL_INT(0, result);
}

void test_string2int_2(void) {
    char buffer[] = "2324223";
    bool value = true;

    long long result = str2ll(buffer, &value);

    TEST_ASSERT_FALSE(value);
    TEST_ASSERT_EQUAL_INT(2324223, result);
}

void test_string2int_3(void) {
    char buffer[] = "232abc";
    bool value = false;

    long long result = str2ll(buffer, &value);

    TEST_ASSERT_FALSE(value);
    TEST_ASSERT_EQUAL_INT(232, result);
}

void test_string2double_1(void) {
    char buffer[] = "232.23";
    bool value = true;

    double result = str2double(buffer, &value);

    TEST_ASSERT_FALSE(value);
    TEST_ASSERT_DOUBLE_WITHIN(0.0001, 232.23, result);
}

void test_string2double_2(void) {
    char buffer[] = "232.23.22";
    bool value = true;

    double result = str2double(buffer, &value);

    TEST_ASSERT_FALSE(value);
    TEST_ASSERT_DOUBLE_WITHIN(0.0001, 232.23, result);
}



int main(void) {
    UNITY_BEGIN();
    RUN_TEST(test_grid_1);
    RUN_TEST(test_config);
    RUN_TEST(test_string2ll_1);
    RUN_TEST(test_string2ll_2);
    RUN_TEST(test_string2int_1);
    RUN_TEST(test_string2int_2);
    RUN_TEST(test_string2int_3);
    RUN_TEST(test_string2double_1);
    RUN_TEST(test_string2double_2);
    return UNITY_END();
}