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
//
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

    TEST_ASSERT_EQUAL_INT(0, result);
}

void test_string2ll_2(void) {
    char buffer[7] = "12000";
    bool value = true;

    long long result = str2ll(buffer, &value);

    TEST_ASSERT_EQUAL_INT(12000, result);
}

int main(void) {
    UNITY_BEGIN();
    RUN_TEST(test_grid_1);
    RUN_TEST(test_config);
    RUN_TEST(test_string2ll_1);
    RUN_TEST(test_string2ll_2);
    return UNITY_END();
}