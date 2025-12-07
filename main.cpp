#include <iostream>
#include <cmath>
#include <vector>
#include <mpi.h>
#include <windows.h>  // Для Windows

// Функция, корни которой ищем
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

int main(int argc, char** argv) {
    bool run_tests = false;
    for (int i = 1; i < argc; i++) {
        if (std::string(argv[i]) == "--test" || std::string(argv[i]) == "-t") {
            run_tests = true;
            break;
        }
    }

    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    MPI_Init(&argc, &argv);

    int world_size, world_rank;
    MPI_Comm_size(MPI_COMM_WORLD, &world_size);
    MPI_Comm_rank(MPI_COMM_WORLD, &world_rank);

    double A, B, Z;
    const double EPSILON = 1e-10;

    // Процесс 0 читает входные данные
    if (world_rank == 0) {
        std::cout << "========================================\n";
        std::cout << "ПОИСК КОРНЕЙ УРАВНЕНИЯ\n";
        std::cout << "========================================\n";
        std::cout << "Введите коэффициент A: ";
        std::cin >> A;
        std::cout << "Введите коэффициент B: ";
        std::cin >> B;
        std::cout << "Введите границу Z (поиск на отрезке [-Z; Z]): ";
        std::cin >> Z;
        std::cout << "\nУравнение: x^2 + " << A << "*x + " << B << " = 0\n";
        std::cout << "Отрезок поиска: [" << -Z << "; " << Z << "]\n";
        std::cout << "Количество процессов: " << world_size << "\n";
        std::cout << "========================================\n\n";
    }

    // Рассылаем входные данные всем процессам
    MPI_Bcast(&A, 1, MPI_DOUBLE, 0, MPI_COMM_WORLD);
    MPI_Bcast(&B, 1, MPI_DOUBLE, 0, MPI_COMM_WORLD);
    MPI_Bcast(&Z, 1, MPI_DOUBLE, 0, MPI_COMM_WORLD);

    // Определяем границы отрезка для каждого процесса
    double segment_start = -Z;
    double segment_end = Z;
    double segment_length = segment_end - segment_start;

    // Каждый процесс работает на своем подотрезке
    double local_start = segment_start + world_rank * (segment_length / world_size);
    double local_end = segment_start + (world_rank + 1) * (segment_length / world_size);

    // Информация о процессе (для отладки)
    std::cout << "Процесс " << world_rank << ": отрезок ["
        << local_start << "; " << local_end << "]" << std::endl;

    // Настраиваем точность поиска
    int local_points = 1000;
    double step = (local_end - local_start) / local_points;

    std::vector<double> local_roots;

    // Поиск корней на локальном отрезке
    for (int i = 0; i < local_points; i++) {
        double a = local_start + i * step;
        double b = a + step;
        double root;

        if (find_root_on_interval(a, b, A, B, EPSILON, &root)) {
            bool duplicate = false;
            for (double r : local_roots) {
                if (fabs(r - root) < 1e-5) {
                    duplicate = true;
                    break;
                }
            }
            if (!duplicate) {
                local_roots.push_back(root);
            }
        }
    }

    // Собираем информацию о количестве найденных корней
    int local_root_count = local_roots.size();
    std::vector<int> all_counts(world_size);

    MPI_Gather(&local_root_count, 1, MPI_INT,
        all_counts.data(), 1, MPI_INT,
        0, MPI_COMM_WORLD);

    // Процесс 0 вычисляет общее количество корней и смещения
    std::vector<int> displacements(world_size);
    int total_roots = 0;

    if (world_rank == 0) {
        for (int i = 0; i < world_size; i++) {
            displacements[i] = total_roots;
            total_roots += all_counts[i];
        }
    }

    // Рассылаем общее количество корней всем процессам
    MPI_Bcast(&total_roots, 1, MPI_INT, 0, MPI_COMM_WORLD);

    // Собираем все корни на процессе 0
    std::vector<double> all_roots(total_roots);

    MPI_Gatherv(local_roots.data(), local_root_count, MPI_DOUBLE,
        all_roots.data(), all_counts.data(), displacements.data(), MPI_DOUBLE,
        0, MPI_COMM_WORLD);

    // Процесс 0 выводит результаты
    if (world_rank == 0) {
        // Удаляем дубликаты
        std::vector<double> unique_roots;
        for (double root : all_roots) {
            bool duplicate = false;
            for (double ur : unique_roots) {
                if (fabs(ur - root) < 1e-5) {
                    duplicate = true;
                    break;
                }
            }
            if (!duplicate) {
                unique_roots.push_back(root);
            }
        }

        std::cout << "\n========================================\n";
        std::cout << "РЕЗУЛЬТАТЫ ПОИСКА\n";
        std::cout << "========================================\n";

        if (!unique_roots.empty()) {
            std::cout << "Найдено " << unique_roots.size() << " корней:\n";
            for (size_t i = 0; i < unique_roots.size(); i++) {
                std::cout << i + 1 << ". x = " << unique_roots[i]
                    << " (f(x) = " << f(unique_roots[i], A, B) << ")\n";
            }
        }
        else {
            std::cout << "Корней на заданном отрезке не найдено.\n";

            // Дополнительная информация
            double D = A * A - 4 * B;
            std::cout << "\nДополнительная информация:\n";
            std::cout << "Дискриминант D = " << D << "\n";

            if (D >= 0) {
                double sqrtD = sqrt(D);
                double x1 = (-A - sqrtD) / 2.0;
                double x2 = (-A + sqrtD) / 2.0;

                std::cout << "Аналитические корни уравнения:\n";
                std::cout << "x1 = " << x1 << "\n";
                std::cout << "x2 = " << x2 << "\n";

                if ((x1 < -Z || x1 > Z) && (x2 < -Z || x2 > Z)) {
                    std::cout << "Оба корня находятся вне заданного отрезка.\n";
                }
            }
            else {
                std::cout << "У уравнения нет действительных корней.\n";
            }
        }
        std::cout << "========================================\n";
    }

    MPI_Finalize();
    return 0;
}