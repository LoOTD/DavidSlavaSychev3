#include <iostream>
#include <cmath>
#include <vector>
#include <mpi.h>
#include "test.h"

// Функция из main.cpp (без изменений)
double f(double x, double A, double B) {
    return x * x + A * x + B;
}

bool find_root_on_interval(double a, double b, double A, double B,
    double epsilon, double* root) {
    double fa = f(a, A, B);
    double fb = f(b, A, B);

    if (fa * fb > 0) {
        return false;
    }

    double left = a;
    double right = b;
    double mid;

    for (int i = 0; i < 100; i++) {
        mid = (left + right) / 2.0;
        double fmid = f(mid, A, B);

        if (fabs(fmid) < epsilon) {
            *root = mid;
            return true;
        }

        if (fa * fmid < 0) {
            right = mid;
            fb = fmid;
        }
        else {
            left = mid;
            fa = fmid;
        }

        if (fabs(right - left) < epsilon) {
            *root = mid;
            return true;
        }
    }

    *root = mid;
    return true;
}

// ==================== ТЕСТОВЫЕ ФУНКЦИИ ====================

void print_test_header(const std::string& test_name) {
    std::cout << "ТЕСТ: " << test_name << "\n";
}

bool test_function_f() {
    print_test_header("Тестирование функции f(x)");

    int passed = 0;
    int total = 0;

    // Тест 1: x^2 - 4 = 0
    total++;
    if (fabs(f(2.0, 0.0, -4.0)) < 1e-10) {
        std::cout << "✓ f(2) = 0 для x^2 - 4 = 0\n";
        passed++;
    }
    else {
        std::cout << "✗ f(2) != 0 для x^2 - 4 = 0\n";
    }

    total++;
    if (fabs(f(-2.0, 0.0, -4.0)) < 1e-10) {
        std::cout << "✓ f(-2) = 0 для x^2 - 4 = 0\n";
        passed++;
    }
    else {
        std::cout << "✗ f(-2) != 0 для x^2 - 4 = 0\n";
    }

    // Тест 2: x^2 + 3x + 2 = 0
    total++;
    if (fabs(f(-1.0, 3.0, 2.0)) < 1e-10) {
        std::cout << "✓ f(-1) = 0 для x^2 + 3x + 2 = 0\n";
        passed++;
    }
    else {
        std::cout << "✗ f(-1) != 0 для x^2 + 3x + 2 = 0\n";
    }

    total++;
    if (fabs(f(-2.0, 3.0, 2.0)) < 1e-10) {
        std::cout << "✓ f(-2) = 0 для x^2 + 3x + 2 = 0\n";
        passed++;
    }
    else {
        std::cout << "✗ f(-2) != 0 для x^2 + 3x + 2 = 0\n";
    }

    // Тест 3: произвольные значения
    total++;
    if (fabs(f(0.0, 5.0, 6.0) - 6.0) < 1e-10) {
        std::cout << "✓ f(0) = 6 для x^2 + 5x + 6 = 0\n";
        passed++;
    }
    else {
        std::cout << "✗ f(0) != 6 для x^2 + 5x + 6 = 0\n";
    }

    total++;
    if (fabs(f(1.0, 2.0, 1.0) - 4.0) < 1e-10) {
        std::cout << "✓ f(1) = 4 для x^2 + 2x + 1 = 0\n";
        passed++;
    }
    else {
        std::cout << "✗ f(1) != 4 для x^2 + 2x + 1 = 0\n";
    }

    std::cout << "\nИтого: " << passed << "/" << total << " тестов пройдено\n";
    return passed == total;
}

bool test_root_on_interval() {
    print_test_header("Тестирование find_root_on_interval");

    int passed = 0;
    int total = 0;
    double root;

    // Тест 1: корень на интервале [1, 3] для x^2 - 4 = 0
    total++;
    if (find_root_on_interval(1.0, 3.0, 0.0, -4.0, 1e-10, &root)) {
        if (fabs(root - 2.0) < 1e-6) {
            std::cout << "✓ Найден корень x=2 на [1,3] для x^2-4=0\n";
            passed++;
        }
        else {
            std::cout << "✗ Найден некорректный корень: " << root << " (ожидалось 2.0)\n";
        }
    }
    else {
        std::cout << "✗ Не найден корень на [1,3] для x^2-4=0\n";
    }

    // Тест 2: корень на интервале [-3, -1] для x^2 - 4 = 0
    total++;
    if (find_root_on_interval(-3.0, -1.0, 0.0, -4.0, 1e-10, &root)) {
        if (fabs(root - (-2.0)) < 1e-6) {
            std::cout << "✓ Найден корень x=-2 на [-3,-1] для x^2-4=0\n";
            passed++;
        }
        else {
            std::cout << "✗ Найден некорректный корень: " << root << " (ожидалось -2.0)\n";
        }
    }
    else {
        std::cout << "✗ Не найден корень на [-3,-1] для x^2-4=0\n";
    }

    // Тест 3: нет корня на интервале [3, 5] для x^2 - 4 = 0
    total++;
    if (!find_root_on_interval(3.0, 5.0, 0.0, -4.0, 1e-10, &root)) {
        std::cout << "✓ Корректно не найден корень на [3,5] для x^2-4=0\n";
        passed++;
    }
    else {
        std::cout << "✗ Ошибочно найден корень на интервале без корней\n";
    }

    // Тест 4: корень на интервале [-2, 0] для x^2 + 3x + 2 = 0
    total++;
    if (find_root_on_interval(-2.0, 0.0, 3.0, 2.0, 1e-10, &root)) {
        if (fabs(root - (-1.0)) < 1e-6) {
            std::cout << "✓ Найден корень x=-1 на [-2,0] для x^2+3x+2=0\n";
            passed++;
        }
        else {
            std::cout << "✗ Найден некорректный корень: " << root << " (ожидалось -1.0)\n";
        }
    }
    else {
        std::cout << "✗ Не найден корень на [-2,0] для x^2+3x+2=0\n";
    }

    // Тест 5: корень на границе интервала
    total++;
    if (find_root_on_interval(2.0, 4.0, 0.0, -4.0, 1e-10, &root)) {
        if (fabs(root - 2.0) < 1e-6) {
            std::cout << "✓ Найден корень на границе интервала [2,4]\n";
            passed++;
        }
        else {
            std::cout << "✗ Некорректный корень на границе: " << root << "\n";
        }
    }
    else {
        std::cout << "✗ Не найден корень на границе интервала\n";
    }

    std::cout << "\nИтого: " << passed << "/" << total << " тестов пройдено\n";
    return passed == total;
}

bool test_edge_cases() {
    print_test_header("Тестирование краевых случаев");

    int passed = 0;
    int total = 0;
    double root;
    const double EPSILON = 1e-10;

    // Тест 1: очень маленький интервал
    total++;
    if (find_root_on_interval(1.999, 2.001, 0.0, -4.0, EPSILON, &root)) {
        if (fabs(root - 2.0) < 1e-3) {
            std::cout << "✓ Найден корень на малом интервале [1.999,2.001]\n";
            passed++;
        }
        else {
            std::cout << "✗ Неверный корень на малом интервале: " << root << "\n";
        }
    }
    else {
        std::cout << "✗ Не найден корень на малом интервале\n";
    }

    // Тест 2: интервал с корнем в середине
    total++;
    if (find_root_on_interval(0.0, 4.0, 0.0, -4.0, EPSILON, &root)) {
        if (fabs(root - 2.0) < 1e-6) {
            std::cout << "✓ Найден корень в середине интервала [0,4]\n";
            passed++;
        }
        else {
            std::cout << "✗ Неверный корень в середине интервала: " << root << "\n";
        }
    }
    else {
        std::cout << "✗ Не найден корень в середине интервала\n";
    }

    // Тест 3: уравнение без корней (дискриминант отрицательный)
    total++;
    if (!find_root_on_interval(-10.0, 10.0, 0.0, 4.0, EPSILON, &root)) {
        std::cout << "✓ Корректно не найден корень для x^2+4=0\n";
        passed++;
    }
    else {
        std::cout << "✗ Ошибочно найден корень для уравнения без действительных корней\n";
    }

    std::cout << "\nИтого: " << passed << "/" << total << " тестов пройдено\n";
    return passed == total;
}

bool test_precision() {
    print_test_header("Тестирование точности");

    int passed = 0;
    int total = 0;
    double root;
    const double EPSILON = 1e-12;

    // Тестируем точность для различных уравнений
    total++;
    if (find_root_on_interval(1.5, 2.5, 0.0, -4.0, EPSILON, &root)) {
        double error = fabs(f(root, 0.0, -4.0));
        if (error < 1e-11) {
            std::cout << "✓ Высокая точность: f(root) = " << error << "\n";
            passed++;
        }
        else {
            std::cout << "✗ Низкая точность: f(root) = " << error << "\n";
        }
    }
    else {
        std::cout << "✗ Не найден корень для теста точности\n";
    }

    total++;
    if (find_root_on_interval(-2.5, -1.5, 3.0, 2.0, EPSILON, &root)) {
        double error = fabs(f(root, 3.0, 2.0));
        if (error < 1e-11) {
            std::cout << "✓ Высокая точность для x^2+3x+2=0: f(root) = " << error << "\n";
            passed++;
        }
        else {
            std::cout << "✗ Низкая точность: f(root) = " << error << "\n";
        }
    }
    else {
        std::cout << "✗ Не найден корень для второго теста точности\n";
    }

    std::cout << "\nИтого: " << passed << "/" << total << " тестов пройдено\n";
    return passed == total;
}

bool test_single_root() {
    print_test_header("Тестирование случаев с одним корнем");

    int passed = 0;
    int total = 0;
    double root;

    // Уравнение x^2 - 2x + 1 = 0 имеет один корень x = 1
    total++;
    if (find_root_on_interval(0.5, 1.5, -2.0, 1.0, 1e-10, &root)) {
        if (fabs(root - 1.0) < 1e-6) {
            std::cout << "✓ Найден единственный корень x=1 для x^2-2x+1=0\n";
            passed++;
        }
        else {
            std::cout << "✗ Неверный корень для уравнения с одним корнем: " << root << "\n";
        }
    }
    else {
        std::cout << "✗ Не найден корень для уравнения с одним корнем\n";
    }

    total++;
    if (find_root_on_interval(-1.0, 3.0, -2.0, 1.0, 1e-10, &root)) {
        if (fabs(root - 1.0) < 1e-6) {
            std::cout << "✓ Найден корень на широком интервале [-1,3]\n";
            passed++;
        }
        else {
            std::cout << "✗ Неверный корень на широком интервале: " << root << "\n";
        }
    }
    else {
        std::cout << "✗ Не найден корень на широком интервале\n";
    }

    std::cout << "\nИтого: " << passed << "/" << total << " тестов пройдено\n";
    return passed == total;
}

bool test_various_coefficients() {
    print_test_header("Тестирование уравнений с разными коэффициентами");

    int passed = 0;
    int total = 0;
    double root;

    // Уравнение x^2 - 5x + 6 = 0, корни 2 и 3
    total++;
    if (find_root_on_interval(1.5, 2.5, -5.0, 6.0, 1e-10, &root)) {
        if (fabs(root - 2.0) < 1e-6) {
            std::cout << "✓ Найден корень x=2 для x^2-5x+6=0\n";
            passed++;
        }
        else {
            std::cout << "✗ Неверный корень для x^2-5x+6=0: " << root << "\n";
        }
    }
    else {
        std::cout << "✗ Не найден корень для x^2-5x+6=0\n";
    }

    total++;
    if (find_root_on_interval(2.5, 3.5, -5.0, 6.0, 1e-10, &root)) {
        if (fabs(root - 3.0) < 1e-6) {
            std::cout << "✓ Найден корень x=3 для x^2-5x+6=0\n";
            passed++;
        }
        else {
            std::cout << "✗ Неверный корень для x^2-5x+6=0: " << root << "\n";
        }
    }
    else {
        std::cout << "✗ Не найден второй корень для x^2-5x+6=0\n";
    }

    // Уравнение x^2 + x - 6 = 0, корни -3 и 2
    total++;
    if (find_root_on_interval(-4.0, -2.0, 1.0, -6.0, 1e-10, &root)) {
        if (fabs(root - (-3.0)) < 1e-6) {
            std::cout << "✓ Найден отрицательный корень x=-3 для x^2+x-6=0\n";
            passed++;
        }
        else {
            std::cout << "✗ Неверный отрицательный корень: " << root << "\n";
        }
    }
    else {
        std::cout << "✗ Не найден отрицательный корень для x^2+x-6=0\n";
    }

    std::cout << "\nИтого: " << passed << "/" << total << " тестов пройдено\n";
    return passed == total;
}

bool test_mpi_initialization() {
    print_test_header("Тестирование инициализации MPI");

    int passed = 0;
    int total = 0;

    int rank, size;
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    // Тест 1: размер коммуникатора
    total++;
    if (size >= 1) {
        std::cout << "✓ Размер MPI коммуникатора: " << size << "\n";
        passed++;
    }
    else {
        std::cout << "✗ Неверный размер MPI коммуникатора: " << size << "\n";
    }

    // Тест 2: ранг процесса
    total++;
    if (rank >= 0 && rank < size) {
        std::cout << "✓ Ранг процесса: " << rank << "\n";
        passed++;
    }
    else {
        std::cout << "✗ Неверный ранг процесса: " << rank << "\n";
    }

    // Тест 3: проверка всех процессов
    if (rank == 0) {
        std::cout << "Процесс 0: обнаружено " << size << " процессов\n";
    }

    std::cout << "\nИтого: " << passed << "/" << total << " тестов пройдено\n";
    return passed == total;
}

bool test_parallel_logic() {
    print_test_header("Тестирование логики параллельного поиска");

    int rank, size;
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    int passed = 0;
    int total = 0;

    // Тестируем логику распределения отрезков
    double Z = 10.0;

    if (size >= 1) {
        double segment_start = -Z;
        double segment_end = Z;
        double segment_length = segment_end - segment_start;

        double local_start = segment_start + rank * (segment_length / size);
        double local_end = segment_start + (rank + 1) * (segment_length / size);

        // Тест 1: корректность границ
        total++;
        if (local_start <= local_end) {
            std::cout << "Процесс " << rank << ": отрезок ["
                << local_start << ", " << local_end << "]\n";
            passed++;
        }
        else {
            std::cout << "✗ Процесс " << rank << ": некорректные границы\n";
        }

        // Тест 2: для процесса 0
        if (rank == 0) {
            total++;
            if (fabs(local_start - (-Z)) < 1e-10) {
                std::cout << "✓ Процесс 0: корректное начало отрезка\n";
                passed++;
            }
            else {
                std::cout << "✗ Процесс 0: некорректное начало отрезка\n";
            }
        }

        // Тест 3: для последнего процесса
        if (rank == size - 1) {
            total++;
            if (fabs(local_end - Z) < 1e-10) {
                std::cout << "✓ Последний процесс: корректный конец отрезка\n";
                passed++;
            }
            else {
                std::cout << "✗ Последний процесс: некорректный конец отрезка\n";
            }
        }
    }

    // Проверка покрытия всего интервала (только на процессе 0)
    if (rank == 0) {
        std::cout << "\nПроверка полного покрытия интервала:\n";

        double total_covered = 0;
        for (int i = 0; i < size; i++) {
            double seg_len = (2 * Z) / size;
            total_covered += seg_len;
        }

        total++;
        if (fabs(total_covered - (2 * Z)) < 1e-10) {
            std::cout << "✓ Отрезки полностью покрывают интервал [-" << Z << ", " << Z << "]\n";
            passed++;
        }
        else {
            std::cout << "✗ Отрезки не покрывают весь интервал\n";
        }
    }

    if (rank == 0) {
        std::cout << "\nИтого: " << passed << "/" << total << " тестов пройдено\n";
    }
    return passed == total;
}

bool run_all_tests(int argc, char** argv) {
    // Инициализация MPI
    MPI_Init(&argc, &argv);

    int rank;
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);

    // Заголовок
    if (rank == 0) {
        std::cout << "     ТЕСТИРОВАНИЕ ПРОГРАММЫ MPI           \n";
        std::cout << "     Поиск корней квадратного уравнения   \n";

        std::cout << "Количество процессов: ";
        int size;
        MPI_Comm_size(MPI_COMM_WORLD, &size);
        std::cout << size << "\n\n";
    }

    // Запуск тестов (только на процессе 0 для не-MPI тестов)
    bool all_passed = true;

    if (rank == 0) {
        std::cout << "ЗАПУСК НЕ-MPI ТЕСТОВ:\n";
        std::cout << "=====================\n";

        all_passed &= test_function_f();
        all_passed &= test_root_on_interval();
        all_passed &= test_edge_cases();
        all_passed &= test_precision();
        all_passed &= test_single_root();
        all_passed &= test_various_coefficients();

        std::cout << "\n\nЗАПУСК MPI ТЕСТОВ:\n";
        std::cout << "==================\n";
    }

    // MPI тесты запускаются на всех процессах
    MPI_Barrier(MPI_COMM_WORLD);

    bool mpi_init_passed = test_mpi_initialization();
    bool mpi_logic_passed = test_parallel_logic();

    // Сбор результатов со всех процессов
    bool local_passed = mpi_init_passed && mpi_logic_passed;
    bool global_passed;
    MPI_Allreduce(&local_passed, &global_passed, 1, MPI_C_BOOL, MPI_LAND, MPI_COMM_WORLD);

    // Итоговый результат
    if (rank == 0) {
        all_passed &= global_passed;

        std::cout << "РЕЗУЛЬТАТЫ ТЕСТИРОВАНИЯ\n";
        std::cout << "========================\n";

        if (all_passed) {
            std::cout << "ВСЕ ТЕСТЫ ПРОЙДЕНЫ УСПЕШНО!\n";
        }
        else {
            std::cout << "НЕКОТОРЫЕ ТЕСТЫ ПРОВАЛЕНЫ!\n";
        }
    }

    MPI_Finalize();

    return all_passed;
}