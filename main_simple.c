/***********************************************************************************
 * This program demonstrates the usage of Task 5 (Averaging Filter) and Task 6
 * (Median Filter) for image processing with a simple test case.
 *
 * Task 5: Apply the Averaging Filter to an image
 * Task 6: Apply the 2D Median Filter to an image
 *
 * Authors:	Hamza Khan
 *
 * Date: 	13-07-2020
 * Revised: 14-07-2020
 *
 * ********************************************************************************/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "average.h"
#include "median.h"

char st_name[] = "Hamza Khan";
char st_reg_num[] = "FA19-BCE-075";

// Helper function to print a 2D image array
void print_image(unsigned char *img, int rows, int cols, const char *label) {
    printf("\n%s (%dx%d):\n", label, rows, cols);
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            printf("%3d ", *(img + (i * cols) + j));
        }
        printf("\n");
    }
}

int main() {
    printf("Demonstrating Task 5 (Averaging Filter) and Task 6 (Median Filter)\n");
    printf("Student: %s\n", st_name);
    printf("Registration: %s\n\n", st_reg_num);

    // Create a simple test image (5x5)
    int rows = 5;
    int cols = 5;
    int filter_size = 3;

    // Allocate memory for images
    unsigned char *src_image = (unsigned char *)malloc(rows * cols * sizeof(unsigned char));
    unsigned char *dst_avg = (unsigned char *)malloc(rows * cols * sizeof(unsigned char));
    unsigned char *dst_med = (unsigned char *)malloc(rows * cols * sizeof(unsigned char));

    if (!src_image || !dst_avg || !dst_med) {
        printf("Memory allocation failed!\n");
        return 1;
    }

    // Initialize source image with sample data
    // Using a pattern that will show the effect of filtering
    int sample_data[5][5] = {
        {10, 20, 30, 40, 50},
        {20, 30, 40, 50, 60},
        {30, 40, 150, 60, 70},  // 150 is an outlier
        {40, 50, 60, 70, 80},
        {50, 60, 70, 80, 90}
    };

    // Copy sample data to source image
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            *(src_image + (i * cols) + j) = (unsigned char)sample_data[i][j];
        }
    }

    // Print source image
    print_image(src_image, rows, cols, "Source Image");

    // Apply averaging filter (Task 5)
    printf("\n--- Applying Averaging Filter (Task 5) ---\n");
    int result_avg = filter_average(src_image, dst_avg, rows, cols, filter_size);
    if (result_avg == 0) {
        print_image(dst_avg, rows, cols, "After Averaging Filter");
        printf("Averaging filter applied successfully!\n");
    } else {
        printf("Error applying averaging filter!\n");
    }

    // Apply median filter (Task 6)
    printf("\n--- Applying Median Filter (Task 6) ---\n");
    int result_med = filter_median(src_image, dst_med, rows, cols, filter_size);
    if (result_med == 0) {
        print_image(dst_med, rows, cols, "After Median Filter");
        printf("Median filter applied successfully!\n");
    } else {
        printf("Error applying median filter!\n");
    }

    // Free allocated memory
    free(src_image);
    free(dst_avg);
    free(dst_med);

    printf("\n--- Demonstration Complete ---\n");
    return 0;
}