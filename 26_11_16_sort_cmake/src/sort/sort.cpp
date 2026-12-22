#include "sort.hpp"

#include <array>
#include <cstdint>
#include <limits>
#include <vector>

namespace {
    void swap_values(int& first, int& second) {
        int temp = first;
        first = second;
        second = temp;
    }

    void insert_range(int arr[], int left, int right) {
        for (int i = left + 1; i < right; i++) {
            int key = arr[i];
            int j = i - 1;
            while (j >= left && arr[j] > key) {
                arr[j + 1] = arr[j];
                j--;
            }
            arr[j + 1] = key;
        }
    }

    int median_of_three(int a, int b, int c) {
        if (a > b) swap_values(a, b);
        if (b > c) swap_values(b, c);
        if (a > b) swap_values(a, b);
        return b;
    }

    void partition_range(int arr[], int left, int right, int& less, int& greater) {
        int pivot = median_of_three(arr[left], arr[left + (right - left) / 2], arr[right - 1]);
        less = left;
        greater = right;
        int i = left;
        while (i < greater) {
            if (arr[i] < pivot) {
                swap_values(arr[i], arr[less]);
                i++;
                less++;
            } else if (arr[i] > pivot) {
                greater--;
                swap_values(arr[i], arr[greater]);
            } else {
                i++;
            }
        }
    }

    void quick_range(int arr[], int left, int right) {
        while (right - left > 1) {
            int less, greater;
            partition_range(arr, left, right, less, greater);
            if (less - left < right - greater) {
                quick_range(arr, left, less);
                left = greater;
            } else {
                quick_range(arr, greater, right);
                right = less;
            }
        }
    }

    void sift_down(int arr[], int size, int root) {
        while (root < size / 2) {
            int child = root * 2 + 1;
            if (child + 1 < size && arr[child + 1] > arr[child]) {
                child++;
            }
            if (arr[root] >= arr[child]) break;
            swap_values(arr[root], arr[child]);
            root = child;
        }
    }

    void heap_range(int arr[], int size) {
        for (int i = size / 2 - 1; i >= 0; i--) {
            sift_down(arr, size, i);
        }
        for (int end = size - 1; end > 0; end--) {
            swap_values(arr[0], arr[end]);
            sift_down(arr, end, 0);
        }
    }

    void intro_range(int arr[], int left, int right, int depth) {
        while (right - left > 16) {
            if (depth == 0) {
                heap_range(arr + left, right - left);
                return;
            }
            depth--;
            int less, greater;
            partition_range(arr, left, right, less, greater);
            if (less - left < right - greater) {
                intro_range(arr, left, less, depth);
                left = greater;
            } else {
                intro_range(arr, greater, right, depth);
                right = less;
            }
        }
        insert_range(arr, left, right);
    }

    void merge_range(int arr[], std::vector<int>& temp, int left, int right) {
        if (right - left < 2) return;

        int middle = left + (right - left) / 2;
        merge_range(arr, temp, left, middle);
        merge_range(arr, temp, middle, right);

        int i = left;
        int j = middle;
        int k = left;
        while (i < middle && j < right) {
            if (arr[i] <= arr[j]) {
                temp[k] = arr[i];
                i++;
            } else {
                temp[k] = arr[j];
                j++;
            }
            k++;
        }
        while (i < middle) {
            temp[k++] = arr[i++];
        }
        while (j < right) {
            temp[k++] = arr[j++];
        }
        for (int pos = left; pos < right; pos++) {
            arr[pos] = temp[pos];
        }
    }

    static_assert(sizeof(int) == 4 && std::numeric_limits<int>::is_signed,
                  "Radix sort requires 32-bit signed int");

    std::uint32_t radix_key(int value) {
        return static_cast<std::uint32_t>(value) ^ 0x80000000u;
    }

    int get_digit(int value, int shift) {
        return static_cast<int>((radix_key(value) >> shift) & 255u);
    }

    void radix_pass(int arr[], int size, int shift, std::vector<int>& temp,
                    std::array<int, 256>& starts) {
        std::array<int, 256> counts{};
        for (int i = 0; i < size; i++) {
            counts[get_digit(arr[i], shift)]++;
        }
        starts[0] = 0;
        for (int i = 1; i < 256; i++) {
            starts[i] = starts[i - 1] + counts[i - 1];
        }

        std::array<int, 256> next = starts;
        for (int i = 0; i < size; i++) {
            int digit = get_digit(arr[i], shift);
            temp[next[digit]] = arr[i];
            next[digit]++;
        }
        for (int i = 0; i < size; i++) {
            arr[i] = temp[i];
        }
    }

    void msd_range(int arr[], int size, int shift, std::vector<int>& temp) {
        if (size < 2 || shift < 0) return;

        std::array<int, 256> starts{};
        radix_pass(arr, size, shift, temp, starts);
        for (int i = 0; i < 256; i++) {
            int end = size;
            if (i < 255) end = starts[i + 1];
            int count = end - starts[i];
            if (count > 1) {
                msd_range(arr + starts[i], count, shift - 8, temp);
            }
        }
    }
}

namespace biv {
    void bubble_sort_classic(int arr[], const int size) {
        for (int i = 0; i < size - 1; i++) {
            for (int j = 0; j < size - 1 - i; j++) {
                if (arr[j] > arr[j + 1]) {
                    int temp = arr[j];
                    arr[j] = arr[j + 1];
                    arr[j + 1] = temp;
                }
            }
        }
    }

    void bubble_sort_no_swaped_opt(int arr[], const int size) {
        for (int i = 0; i < size - 1; i++) {
            bool swapped = false;
            for (int j = 0; j < size - 1 - i; j++) {
                if (arr[j] > arr[j + 1]) {
                    int temp = arr[j];
                    arr[j] = arr[j + 1];
                    arr[j + 1] = temp;
                    swapped = true;
                }
            }
            if (!swapped) break;
        }
    }

    void bubble_sort_last_swap(int arr[], const int size) {
        int right = size - 1;
        while (right > 0) {
            int last_swap = 0;
            for (int i = 0; i < right; i++) {
                if (arr[i] > arr[i + 1]) {
                    int temp = arr[i];
                    arr[i] = arr[i + 1];
                    arr[i + 1] = temp;
                    last_swap = i;
                }
            }
            right = last_swap;
        }
    }

    void cocktail_sort(int arr[], const int size) {
        int left = 0;
        int right = size - 1;
        while (left < right) {
            bool swapped = false;
            for (int i = left; i < right; i++) {
                if (arr[i] > arr[i + 1]) {
                    int temp = arr[i];
                    arr[i] = arr[i + 1];
                    arr[i + 1] = temp;
                    swapped = true;
                }
            }
            if (!swapped) break;
            right--;
            for (int i = right; i > left; i--) {
                if (arr[i - 1] > arr[i]) {
                    int temp = arr[i - 1];
                    arr[i - 1] = arr[i];
                    arr[i] = temp;
                }
            }
            left++;
        }
    }

    void cocktail_sort_last_swap(int arr[], const int size) {
        int left = 0;
        int right = size - 1;
        while (left < right) {
            int last_swap = left;
            for (int i = left; i < right; i++) {
                if (arr[i] > arr[i + 1]) {
                    int temp = arr[i];
                    arr[i] = arr[i + 1];
                    arr[i + 1] = temp;
                    last_swap = i;
                }
            }
            right = last_swap;
            if (left >= right) break;
            for (int i = right; i > left; i--) {
                if (arr[i - 1] > arr[i]) {
                    int temp = arr[i - 1];
                    arr[i - 1] = arr[i];
                    arr[i] = temp;
                }
            }
            left++;
        }
    }

    void odd_even_sort(int arr[], const int size) {
        bool sorted = false;
        while (!sorted) {
            sorted = true;
            for (int i = 1; i < size - 1; i += 2) {
                if (arr[i] > arr[i + 1]) {
                    int temp = arr[i];
                    arr[i] = arr[i + 1];
                    arr[i + 1] = temp;
                    sorted = false;
                }
            }
            for (int i = 0; i < size - 1; i += 2) {
                if (arr[i] > arr[i + 1]) {
                    int temp = arr[i];
                    arr[i] = arr[i + 1];
                    arr[i + 1] = temp;
                    sorted = false;
                }
            }
        }
    }

    void comb_sort(int arr[], const int size) {
        if (size < 2) return;
        const double factor = 1.25;
        int step = size - 1;
        bool swapped = true;
        while (step > 1 || swapped) {
            swapped = false;
            for (int i = 0; i < size - step; i++) {
                if (arr[i] > arr[i + step]) {
                    int temp = arr[i];
                    arr[i] = arr[i + step];
                    arr[i + step] = temp;
                    swapped = true;
                }
            }
            if (step > 1) {
                step = static_cast<int>(step / factor);
                if (step < 1) step = 1;
                swapped = true;
            }
        }
    }

    void selection_sort(int arr[], const int size) {
        for (int i = 0; i < size - 1; i++) {
            int min_idx = i;
            for (int j = i + 1; j < size; j++) {
                if (arr[j] < arr[min_idx]) {
                    min_idx = j;
                }
            }
            if (min_idx != i) {
                int temp = arr[i];
                arr[i] = arr[min_idx];
                arr[min_idx] = temp;
            }
        }
    }

    void insertion_sort(int arr[], const int size) {
        for (int i = 1; i < size; i++) {
            int key = arr[i];
            int j = i - 1;
            while (j >= 0 && arr[j] > key) {
                arr[j + 1] = arr[j];
                j--;
            }
            arr[j + 1] = key;
        }
    }

    void binary_insertion_sort(int arr[], const int size) {
        for (int i = 1; i < size; i++) {
            int key = arr[i];
            int left = 0;
            int right = i;
            while (left < right) {
                int middle = left + (right - left) / 2;
                if (key < arr[middle]) right = middle;
                else left = middle + 1;
            }
            for (int j = i; j > left; j--) {
                arr[j] = arr[j - 1];
            }
            arr[left] = key;
        }
    }

    void shell_sort(int arr[], const int size) {
        int step = size / 2;
        while (step > 0) {
            for (int i = step; i < size; i++) {
                int j = i;
                int key = arr[j];
                while (j >= step && arr[j - step] > key) {
                    arr[j] = arr[j - step];
                    j -= step;
                }
                arr[j] = key;
            }
            step /= 2;
        }
    }

    void quick_sort(int arr[], const int size) {
        quick_range(arr, 0, size);
    }

    void merge_sort(int arr[], const int size) {
        if (size < 2) return;
        std::vector<int> temp(size);
        merge_range(arr, temp, 0, size);
    }

    void heap_sort(int arr[], const int size) {
        if (size > 1) heap_range(arr, size);
    }

    void introsort(int arr[], const int size) {
        if (size < 2) return;
        int depth = 0;
        for (int n = size; n > 1; n /= 2) {
            depth++;
        }
        intro_range(arr, 0, size, 2 * depth);
    }

    void msd_radix_sort(int arr[], const int size) {
        if (size < 2) return;
        std::vector<int> temp(size);
        msd_range(arr, size, 24, temp);
    }

    void lsd_radix_sort(int arr[], const int size) {
        if (size < 2) return;
        std::vector<int> temp(size);
        std::array<int, 256> starts{};
        for (int shift = 0; shift < 32; shift += 8) {
            radix_pass(arr, size, shift, temp, starts);
        }
    }
}
