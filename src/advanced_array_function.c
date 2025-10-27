#include "../include/advanced_array_function.h"

#include <stdio.h>
#include <stdlib.h>

static int max_int(int a, int b) {
    return a > b ? a : b;
}

int max_subarray_sum(int* nums, int size) {
    if (size == 0) {
        return 0;
    }

    int max_so_far = nums[0];
    int current_max = nums[0];

    for (int i = 1; i < size; i++) {
        current_max = max_int(nums[i], current_max + nums[i]);
        max_so_far = max_int(max_so_far, current_max);
    }

    return max_so_far;
}



int length_of_lis(int* nums, int numsSize) {
    if (numsSize == 0) {
        return 0;
    }
    if (numsSize == 1) {
        return 1;
    }

    int max_len = 1;
    int current_len = 1;

    for (int i = 1; i < numsSize; i++) {
        if (nums[i] > nums[i-1]) {
            current_len++;
        } else {
            current_len = 1; 
        }
        max_len = max_int(max_len, current_len);
    }

    return max_len;
}

typedef struct {
    int start;
    int end;
} Interval;


int compareIntervals(const void* a, const void* b) {
    Interval* ia = (Interval*)a;
    Interval* ib = (Interval*)b;
    if (ia->start != ib->start) {
        return ia->start - ib->start;
    }
    return ia->end - ib->end;
}

int* merge(int* intervals_flat, int intervalsSize, int* returnSize) {
    if (intervalsSize == 0) {
        *returnSize = 0;
        return NULL;
    }

 
    Interval* intervals_struct_arr = (Interval*)malloc(intervalsSize * sizeof(Interval));
    if (intervals_struct_arr == NULL) {
        *returnSize = 0;
        return NULL; 
    }

    for (int i = 0; i < intervalsSize; i++) {
        intervals_struct_arr[i].start = intervals_flat[2 * i];
        intervals_struct_arr[i].end = intervals_flat[2 * i + 1];
    }


    qsort(intervals_struct_arr, intervalsSize, sizeof(Interval), compareIntervals);


    Interval* merged_intervals_result = (Interval*)malloc(intervalsSize * sizeof(Interval));
    if (merged_intervals_result == NULL) {
        free(intervals_struct_arr);
        *returnSize = 0;
        return NULL; 

    int current_merged_count = 0;

    merged_intervals_result[current_merged_count] = intervals_struct_arr[0]; 

    for (int i = 1; i < intervalsSize; i++) {
        Interval last_merged = merged_intervals_result[current_merged_count];
        Interval current_interval = intervals_struct_arr[i];


        if (current_interval.start <= last_merged.end) {
        
            merged_intervals_result[current_merged_count].end = max_int(last_merged.end, current_interval.end);
        } else {
        
            current_merged_count++;
            merged_intervals_result[current_merged_count] = current_interval;
        }
    }


    *returnSize = current_merged_count + 1;

   
    int* result_flat = (int*)malloc((*returnSize) * 2 * sizeof(int));
    if (result_flat == NULL) {
        free(intervals_struct_arr);
        free(merged_intervals_result);
        *returnSize = 0;
        return NULL; 
    }

    for (int i = 0; i < *returnSize; i++) {
        result_flat[2 * i] = merged_intervals_result[i].start;
        result_flat[2 * i + 1] = merged_intervals_result[i].end;
    }

   
    free(intervals_struct_arr);
    free(merged_intervals_result);

    return result_flat;
}

