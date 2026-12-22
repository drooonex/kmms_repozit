#pragma once

namespace biv {
    void bubble_sort_classic(int* arr, const int size);
    void bubble_sort_no_swaped_opt(int* arr, const int size);
    void bubble_sort_last_swap(int* arr, const int size);
    void cocktail_sort(int* arr, const int size);
    void cocktail_sort_last_swap(int* arr, const int size);
    void odd_even_sort(int* arr, const int size);
    void comb_sort(int* arr, const int size);
    void selection_sort(int* arr, const int size);
    void insertion_sort(int* arr, const int size);
    void binary_insertion_sort(int* arr, const int size);
    void shell_sort(int* arr, const int size);
    void quick_sort(int* arr, const int size);
    void merge_sort(int* arr, const int size);
    void heap_sort(int* arr, const int size);
    void introsort(int* arr, const int size);
    void msd_radix_sort(int* arr, const int size);
    void lsd_radix_sort(int* arr, const int size);
}
