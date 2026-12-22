set(SORT_TESTS
    bubble_sort_classic
    bubble_sort_no_swaped_opt
    bubble_sort_last_swap
    cocktail_sort
    cocktail_sort_last_swap
    odd_even_sort
    comb_sort
    selection_sort
    insertion_sort
    binary_insertion_sort
    shell_sort
    quick_sort
    merge_sort
    heap_sort
    introsort
    msd_radix_sort
    lsd_radix_sort
)

foreach(name IN LISTS SORT_TESTS)
    add_executable(test_${name} test_${name}.cpp)
    target_link_libraries(test_${name} PRIVATE sort_library GTest::gtest_main)
    add_test(NAME test_${name} COMMAND test_${name})
endforeach()
