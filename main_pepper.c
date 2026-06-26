/***********************************************************************************
 * This program processes Pepper.bmp using Task 5 (Averaging Filter) and Task 6
 * (Median Filter) - Pure C implementation with BMP support.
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
#include "average.h"
#include "median.h"

char st_name[] = "Hamza Khan";
char st_reg_num[] = "FA19-BCE-075";

#define MAX_IMAGE_SIZE 1000

// Structure to hold grayscale image data
typedef struct {
    unsigned char *data;
    int width;
    int height;
} Image;

// Convert RGB to grayscale
unsigned char rgb_to_gray(unsigned char r, unsigned char g, unsigned char b) {
    return (unsigned char)(0.299 * r + 0.587 * g + 0.114 * b);
}

// Read BMP file and convert to grayscale
int read_bmp(const char *filename, Image *img) {
    FILE *fp = fopen(filename, "rb");
    if (!fp) {
        fprintf(stderr, "Error: cannot open file %s\n", filename);
        return -1;
    }

    unsigned char header[54];
    if (fread(header, 1, 54, fp) != 54) {
        fprintf(stderr, "Error: invalid BMP header\n");
        fclose(fp);
        return -1;
    }

    if (header[0] != 'B' || header[1] != 'M') {
        fprintf(stderr, "Error: not a BMP file\n");
        fclose(fp);
        return -1;
    }

    int data_offset = *(int *)&header[10];
    int width  = *(int *)&header[18];
    int height = *(int *)&header[22];
    short bpp  = *(short *)&header[28]; /* bits per pixel */

    if (bpp != 24) {
        fprintf(stderr, "Error: only 24-bit BMP supported (got %d-bit)\n", bpp);
        fclose(fp);
        return -1;
    }

    if (width > MAX_IMAGE_SIZE || height > MAX_IMAGE_SIZE) {
        fprintf(stderr, "Error: Image too large (max %dx%d)\n", MAX_IMAGE_SIZE, MAX_IMAGE_SIZE);
        fclose(fp);
        return -1;
    }

    img->width = width;
    img->height = height;
    img->data = (unsigned char *)malloc((size_t)width * (size_t)height * sizeof(unsigned char));
    if (!img->data) {
        fprintf(stderr, "Error: memory allocation failed\n");
        fclose(fp);
        return -1;
    }

    // Read 24-bit RGB and convert to grayscale
    fseek(fp, data_offset, SEEK_SET);
    int row_padded = (width * 3 + 3) & (~3);
    
    int y;
    for (y = 0; y < height; y++) {
        unsigned char row_buf[2000];
        if (fread(row_buf, 1, (size_t)row_padded, fp) != (size_t)row_padded) {
            fprintf(stderr, "Error: unexpected end of file\n");
            free(img->data);
            fclose(fp);
            return -1;
        }

        int dest_row = height - 1 - y;
        int x;
        for (x = 0; x < width; x++) {
            unsigned char b = row_buf[x * 3 + 0];
            unsigned char g = row_buf[x * 3 + 1];
            unsigned char r = row_buf[x * 3 + 2];
            int idx = dest_row * width + x;
            *(img->data + idx) = rgb_to_gray(r, g, b);
        }
    }
    
    fclose(fp);
    
    printf("Loaded %s: %dx%d pixels (converted to grayscale)\n", filename, width, height);
    return 0;
}

// Write a BMP file (24-bit RGB)
int write_bmp(const char *filename, Image *img) {
    FILE *fp = fopen(filename, "wb");
    if (!fp) {
        printf("Error: Cannot create file %s\n", filename);
        return -1;
    }

    int width = img->width;
    int height = img->height;
    int row_padded = (width * 3 + 3) & (~3);
    int data_size = row_padded * height;
    int file_size = 54 + data_size;

    unsigned char file_header[14] = {0};
    file_header[0] = 'B';
    file_header[1] = 'M';
    *(int *)&file_header[2] = file_size;
    *(int *)&file_header[10] = 54;

    unsigned char info_header[40] = {0};
    *(int *)&info_header[0] = 40;
    *(int *)&info_header[4] = width;
    *(int *)&info_header[8] = height;
    *(short *)&info_header[12] = 1;
    *(short *)&info_header[14] = 24;
    *(int *)&info_header[20] = data_size;

    fwrite(file_header, 1, 14, fp);
    fwrite(info_header, 1, 40, fp);

    // Write pixel data (bottom-to-top, convert grayscale to RGB)
    for (int y = height - 1; y >= 0; y--) {
        for (int x = 0; x < width; x++) {
            unsigned char gray = img->data[y * width + x];
            fputc(gray, fp);  // Blue
            fputc(gray, fp);  // Green
            fputc(gray, fp);  // Red
        }
        for (int p = width * 3; p < row_padded; p++) {
            fputc(0, fp);
        }
    }

    fclose(fp);
    printf("Saved %s: %dx%d pixels\n", filename, img->width, img->height);
    return 0;
}

void free_image(Image *img) {
    if (img) {
        free(img->data);
        free(img);
    }
}

int main(int argc, char *argv[]) {
    const char *filter = NULL;

    if (argc > 1) {
        filter = argv[1];
    }

    printf("Processing Pepper.bmp with Image Filters\n");
    printf("Student: %s\n", st_name);
    printf("Registration: %s\n\n", st_reg_num);

    Image *src_image = (Image *)malloc(sizeof(Image));
    if (!src_image) {
        printf("Error: Memory allocation failed\n");
        return 1;
    }

    int result = read_bmp("Pepper.bmp", src_image);
    if (result != 0) {
        printf("Error: Failed to load Pepper.bmp!\n");
        free(src_image);
        return 1;
    }

    Image *dst_avg = (Image *)malloc(sizeof(Image));
    Image *dst_med = (Image *)malloc(sizeof(Image));
    
    dst_avg->width = src_image->width;
    dst_avg->height = src_image->height;
    dst_avg->data = (unsigned char *)malloc(src_image->width * src_image->height * sizeof(unsigned char));

    dst_med->width = src_image->width;
    dst_med->height = src_image->height;
    dst_med->data = (unsigned char *)malloc(src_image->width * src_image->height * sizeof(unsigned char));

    // Copy source to destination FIRST
    memcpy(dst_avg->data, src_image->data, src_image->width * src_image->height);
    memcpy(dst_med->data, src_image->data, src_image->width * src_image->height);

    if (!filter || strcmp(filter, "average") == 0 || strcmp(filter, "avg") == 0) {
        // Apply averaging filter (Task 5)
        printf("\n--- Applying Averaging Filter (Task 5) ---\n");
        filter_average(src_image->data, dst_avg->data, src_image->height, src_image->width, 3);
        write_bmp("pepper_average.bmp", dst_avg);
        printf("Averaging filter applied successfully!\n");
    } else {
        printf("\n--- Skipping Averaging Filter ---\n");
    }

    if (!filter || strcmp(filter, "median") == 0 || strcmp(filter, "med") == 0) {
        // Apply median filter (Task 6)
        printf("\n--- Applying Median Filter (Task 6) ---\n");
        filter_median(src_image->data, dst_med->data, src_image->height, src_image->width, 3);
        write_bmp("pepper_median.bmp", dst_med);
        printf("Median filter applied successfully!\n");
    } else {
        printf("\n--- Skipping Median Filter ---\n");
    }

    free_image(src_image);
    free_image(dst_avg);
    free_image(dst_med);

    printf("\n--- Processing Complete ---\n");
    if (!filter) {
        printf("Output files: pepper_average.bmp, pepper_median.bmp\n");
    } else if (strcmp(filter, "average") == 0 || strcmp(filter, "avg") == 0) {
        printf("Output file: pepper_average.bmp\n");
    } else if (strcmp(filter, "median") == 0 || strcmp(filter, "med") == 0) {
        printf("Output file: pepper_median.bmp\n");
    }

    return 0;
}