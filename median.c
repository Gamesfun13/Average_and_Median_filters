#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "median.h"

/** Task: Apply the 2D Median Filter to an image

    For this task you will be implementing the median filter algorithm
    used in Digital Image Processing. It is very similar to the average
    filter that you have already implemented. You will be given a pointer
    to the source image (2D array of type unsigned char) along with the
    number of rows an columns in that image. You will be also given a
    pointer to the destination image. Your algorithm will scan the source
    image element by element (or pixel by pixel) and compute the median of
    all the neighbors of that pixel. This median value will be assigned
    to the corresponding pixel in the destination image.

    You are also given a function for computing the median of a 1D array.

        unsigned char median(unsigned char * ptr_array, int size);

    You may use this function when computing the median in a neighborhood
    around a desired pixel.

*/

unsigned char median(unsigned char *ptr_array, int size)
{
    // Simple bubble sort to find median
    unsigned char temp_arr[size];
    for (int i = 0; i < size; i++) {
        temp_arr[i] = ptr_array[i];
    }
    
    // Sort the array
    for (int i = 0; i < size - 1; i++) {
        for (int j = 0; j < size - i - 1; j++) {
            if (temp_arr[j] > temp_arr[j + 1]) {
                unsigned char temp = temp_arr[j];
                temp_arr[j] = temp_arr[j + 1];
                temp_arr[j + 1] = temp;
            }
        }
    }
    
    // Return median
    if (size % 2 == 0) {
        return (temp_arr[size / 2 - 1] + temp_arr[size / 2]) / 2;
    } else {
        return temp_arr[size / 2];
    }
}

int filter_median(unsigned char *src, unsigned char *dst, int rows, int cols, int filter_size)
{
    for (int i = filter_size / 2; i < rows - (filter_size / 2); i++)
    {
        for (int j = filter_size / 2; j < cols - (filter_size / 2); j++)
        {
            unsigned char med; /// Don't modify this line

            unsigned char help_arr[filter_size * filter_size]; // help_array
            int filter_start = (filter_size - 1) / 2;
            int h = 0, k = 0, m = 0; // indices for traversing array
            for (h = -filter_start; h <= filter_start; h++)
            {
                for (k = -filter_start; k <= filter_start; k++)
                {
                    *(help_arr + m) = *(src + ((i + h) * cols) + (k + j));
                    m++;
                }
            }
            unsigned char med_help = 0;
            med_help = median(help_arr, (filter_size * filter_size));
            med = med_help;

            *(dst + (i * cols) + j) = med; /// Don't modify this line
        }
    }
    return (0);
}