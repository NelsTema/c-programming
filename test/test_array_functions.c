    #include <stdio.h>    // Для printf
    #include <stddef.h>   // Для size_t
#include "../include/array_function.h"
    void print_array(const char* name, int* arr, size_t size) {
        printf("%s: {", name);
        for (size_t i = 0; i < size; ++i) {
            printf("%d", arr[i]);
            if (i < size - 1) {
                printf(", ");
            }
        }
        printf("}\n");
    }

    int main() {
        printf("--- Тестирование join_int_arrays ---\n");
        int src1_1[] = {1, 2, 3};
        size_t size_src1_1 = sizeof(src1_1) / sizeof(src1_1[0]);
        int src2_1[] = {2, 3, 4};
        size_t size_src2_1 = sizeof(src2_1) / sizeof(src2_1[0]);
        int dest_1[size_src1_1 + size_src2_1]; 

        join_int_arrays(src1_1, size_src1_1, src2_1, size_src2_1, dest_1);
        print_array("Result join_1", dest_1, size_src1_1 + size_src2_1);
        printf("\n");

        printf("--- Тестирование join_and_sort_int_arrays ---\n");
        int src1_2[] = {1, 3, 5};
        size_t size_src1_2 = sizeof(src1_2) / sizeof(src1_2[0]);
        int src2_2[] = {2, 4, 6};
        size_t size_src2_2 = sizeof(src2_2) / sizeof(src2_2[0]);
        int dest_2[size_src1_2 + size_src2_2];

        join_and_sort_int_arrays(src1_2, size_src1_2, src2_2, size_src2_2, dest_2);
        print_array("Result join_sort_1", dest_2, size_src1_2 + size_src2_2);
        printf("\n");

        
        int src1_3[] = {1, 2, 3};
        size_t size_src1_3 = sizeof(src1_3) / sizeof(src1_3[0]);
        int src2_3[] = {2, 3, 4};
        size_t size_src2_3 = sizeof(src2_3) / sizeof(src2_3[0]);
        int dest_3[size_src1_3 + size_src2_3];

        join_and_sort_int_arrays(src1_3, size_src1_3, src2_3, size_src2_3, dest_3);
        print_array("Result join_sort_2", dest_3, size_src1_3 + size_src2_3);
        printf("\n");


        printf("--- Тестирование get_min_and_max_from_int_array ---\n");
        int src_minmax[] = {5, 1, 9, -3, 7, 0, 10};
        size_t size_minmax = sizeof(src_minmax) / sizeof(src_minmax[0]);
        int min_val, max_val;

        get_min_and_max_from_int_array(src_minmax, size_minmax, &min_val, &max_val);
        print_array("Array", src_minmax, size_minmax);
        printf("Min: %d, Max: %d\n", min_val, max_val);
        printf("\n");

      
        int src_one_elem[] = {42};
        size_t size_one_elem = sizeof(src_one_elem) / sizeof(src_one_elem[0]);
        int min_one, max_one;
        get_min_and_max_from_int_array(src_one_elem, size_one_elem, &min_one, &max_one);
        print_array("Array (one elem)", src_one_elem, size_one_elem);
        printf("Min: %d, Max: %d\n", min_one, max_one);

        return 0;
    }