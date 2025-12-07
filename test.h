#ifndef TEST_H
#define TEST_H

#include <mpi.h>

// Объявления тестовых функций
bool test_function_f();
bool test_root_on_interval();
bool test_edge_cases();
bool test_precision();
bool test_single_root();
bool test_various_coefficients();
bool test_mpi_initialization();
bool test_parallel_logic();

// Функция для запуска всех тестов
bool run_all_tests(int argc, char** argv);

#endif // TEST_H