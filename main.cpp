#include <iostream>
#include <random>
#include <vector>

int main() {
    const int faces = 100;
    const int cycles = 10'000;
    const std::vector<int> luck_values = {1, 2, 3, 5, 10};

    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<int> dist(1, faces);

    std::cout << "Симуляция максимумов d" << faces << " для Luck = 1, 2, 3, 5, 10.\n";
    std::cout << "Для каждого значения Luck выполняем один эксперимент из "
              << cycles
              << " циклов; цикл = Luck бросков d100, из них берём максимальное значение.\n";
    std::cout << "Показываем средний максимум и распределение максимумов по диапазонам значений.\n\n";

    for (int luck : luck_values) {
        std::cout << "Luck = " << luck << ":\n";

        double sum_of_max = 0.0;
        std::vector<int> histogram(faces + 1, 0); // histogram[value] = сколько раз максимум был равен value

        for (int cycle = 0; cycle < cycles; ++cycle) {
            int cycle_max = 0;
            for (int roll_idx = 0; roll_idx < luck; ++roll_idx) {
                int roll = dist(gen);
                if (roll > cycle_max) {
                    cycle_max = roll;
                    if (cycle_max == faces) {
                        break; // максимум достигнут, досрочно выходим
                    }
                }
            }
            ++histogram[cycle_max];
            sum_of_max += static_cast<double>(cycle_max);
        }

        double average_max = sum_of_max / static_cast<double>(cycles);
        std::cout << "  Средний максимум = " << average_max << "\n";

        // Группируем распределение максимумов по диапазонам шириной 10 (1-10, 11-20, ... 91-100)
        std::vector<int> bucket(10, 0);
        for (int value = 1; value <= faces; ++value) {
            int idx = (value - 1) / 10;
            bucket[idx] += histogram[value];
        }

        std::cout << "  Распределение максимумов по диапазонам (проценты от 10 000 циклов):\n";
        for (int i = 0; i < 10; ++i) {
            int low = i * 10 + 1;
            int high = (i + 1) * 10;
            double percent = 100.0 * static_cast<double>(bucket[i]) / static_cast<double>(cycles);
            std::cout << "    " << low << "-" << high << ": " << percent << "%\n";
        }

        std::cout << "\n";
    }

    std::cout << "Чем больше N, тем выше ожидаемый максимум, но 100 не гарантируется из-за случайности.\n";
    return 0;
}
