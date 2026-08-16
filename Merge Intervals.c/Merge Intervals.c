/*Given an array of intervals where intervals[i] = [starti, endi], merge all overlapping intervals, and return an array of the non-overlapping intervals that cover all the intervals in the input.*/

#include <stdio.h>
#include <stdlib.h>
/**
 * Return an array of arrays of size *returnSize.
 * The sizes of the arrays are returned as *returnColumnSizes array.
 * Note: Both returned array and *columnSizes array must be malloced, assume caller calls free().
 */
int comp(const void* a, const void* b) {
    return (*(int**)a)[0] - (*(int**)b)[0];
}

int** merge(int** intervals, int intervalsSize, int* intervalsColSize, int* returnSize, int** returnColumnSizes) {


    // base case:
    if (intervalsSize == 0) {
        return NULL;
    }

    //sort the given array of arrays:
    qsort(intervals, intervalsSize, sizeof(int*), comp);

    //aloccate memory:
    int** ret_arr = malloc(intervalsSize * sizeof(int*));
    *returnColumnSizes = malloc(intervalsSize * sizeof(int));
    int count = 0; // Tracks the current number of merged intervals
    ret_arr[count] = malloc(2 * sizeof(int));
    ret_arr[count][0] = intervals[0][0];
    ret_arr[count][1] = intervals[0][1];
    (*returnColumnSizes)[count] = 2;
    count++; // We now have 1 valid interval in ret_arr

    for (int i = 1; i < intervalsSize; i++) {
        // Look at the LAST merged interval in our return array
        int* last_merged = ret_arr[count - 1];

        // Check for overlap: does the current interval start before the last one ends?
        if (intervals[i][0] <= last_merged[1]) {
            // Overlap found. Extend the end bound ONLY if the current interval ends later.
            if (intervals[i][1] > last_merged[1]) {
                last_merged[1] = intervals[i][1];
            }
        }
        else {
            // No overlap. Add this interval as a completely new entry.
            ret_arr[count] = malloc(2 * sizeof(int));
            ret_arr[count][0] = intervals[i][0];
            ret_arr[count][1] = intervals[i][1];
            (*returnColumnSizes)[count] = 2;
            count++; // Increment our tracker
        }
    }

    // 6. Set the actual final size for the caller
    *returnSize = count;

    return ret_arr;
}


