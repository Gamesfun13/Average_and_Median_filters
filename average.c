#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "average.h"

/** Task: Apply the Averaging Filter to an image

    For this task you will be implementing the averaging filter algorithm
    used in Digital Image Processing. You will be given a pointer to the
    source image (2D array of type unsigned char) along with the number
    of rows an columns in that image. You will be also given a pointer to
    the destination image. Your algorithm will scan the source image element
    by element (or pixel by pixel) and compute the average of all the neighbors
    of that pixel. This average value will be assigned to the corresponding
    pixel in the destination image.


*/

int filter_average(unsigned char *src, unsigned char *dst, int rows, int cols, int filter_size)
{
    for (int i = filter_size / 2; i < rows - (filter_size / 2); i++)
    {
        for (int j = filter_size / 2; j < cols - (filter_size / 2); j++)
        {
            int res = 0; 

            int help_arr[filter_size * filter_size]; // help_array
            int filter_start = (filter_size - 1) / 2;
            int h = 0, k = 0, m = 0; // indices for arrays traversing and storing
            for (h = -filter_start; h <= filter_start; h++)
            {
                for (k = -filter_start; k <= filter_start; k++)
                {
                    *(help_arr + m) = *(src + ((i + h) * cols) + (k + j));
                    m++;
                }
            }
            int mean = 0; // mean of array
            for (int z = 0; z < (filter_size * filter_size); z++)
            {
                mean += (*(help_arr + z));
            }
            mean = mean / (filter_size * filter_size); // mean calculated
            res = mean;                                // assigned to res

            *(dst + (i * cols) + j) = (unsigned char)res; 
        }
    }
    return (0);
}