#include "sort.hpp"

#include <chrono>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <random>
#include <vector>

struct Algorithm {
    const char* name;
    void (*sort)(int*, int);
};

const Algorithm algorithms[] = {
    {"bubble_sort_classic", biv::bubble_sort_classic},
    {"bubble_sort_no_swaped_opt", biv::bubble_sort_no_swaped_opt},
    {"bubble_sort_last_swap", biv::bubble_sort_last_swap},
    {"cocktail_sort", biv::cocktail_sort},
    {"cocktail_sort_last_swap", biv::cocktail_sort_last_swap},
    {"odd_even_sort", biv::odd_even_sort},
    {"comb_sort", biv::comb_sort},
    {"selection_sort", biv::selection_sort},
    {"insertion_sort", biv::insertion_sort},
    {"binary_insertion_sort", biv::binary_insertion_sort},
    {"shell_sort", biv::shell_sort},
    {"quick_sort", biv::quick_sort},
    {"merge_sort", biv::merge_sort},
    {"heap_sort", biv::heap_sort},
    {"introsort", biv::introsort},
    {"msd_radix_sort", biv::msd_radix_sort},
    {"lsd_radix_sort", biv::lsd_radix_sort}
};

int main() {
    std::ofstream output("benchmark_results.md");
    if (!output) {
        std::cerr << "Cannot open benchmark_results.md\n";
        return 1;
    }

    output << "# Результаты замеров\n\n";
    output << "| Размер | Сортировка | Время, мс |\n";
    output << "| ---: | --- | ---: |\n";

    std::mt19937 generator(12345);
    std::uniform_int_distribution<int> distribution(-1000000, 1000000);

    for (int size : {10000, 100000}) {
        std::vector<int> original(size);
        for (int& value : original) {
            value = distribution(generator);
        }

        for (const auto& algorithm : algorithms) {
            std::vector<int> values = original;

            auto start = std::chrono::steady_clock::now();
            algorithm.sort(values.data(), size);
            auto end = std::chrono::steady_clock::now();

            double ms = std::chrono::duration<double, std::milli>(end - start).count();
            output << "| " << size << " | " << algorithm.name << " | "
                   << std::fixed << std::setprecision(3) << ms << " |\n";
            std::cout << algorithm.name << " (" << size << ") "
                      << std::fixed << std::setprecision(3) << ms << " ms\n";
        }
    }
}
