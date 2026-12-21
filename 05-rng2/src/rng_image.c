#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include "rng.h"

#define SAMPLE_COUNT (1 << 20)
//#define RAND_FUN pcg32_random_r(&pcg32_global)
// #define RAND_FUN rand()
#define RAND_FUN rand_u()

#define WIDTH 960
#define HEIGHT 540
#define DEPTH 3
#define BUFFER_LENTH (WIDTH * HEIGHT * DEPTH)

int main(void)
{
    uint8_t pix_buffer[BUFFER_LENTH] = {};
    double uint32_max_inv = 1.0f / (UINT32_MAX + 1.0);
    for (size_t i = 0; i < SAMPLE_COUNT; ++i)
    {
        uint32_t roll_a = RAND_FUN << 1;
        uint32_t roll_b = RAND_FUN << 1;
        size_t pixel_ix = roll_a * uint32_max_inv * WIDTH * HEIGHT;
        uint8_t *pixel = &pix_buffer[pixel_ix * DEPTH];        
        double pixle_val = roll_b * uint32_max_inv;
        uint32_t pixel_col = pixle_val * (1 << 24);
        memcpy(pixel, &pixel_col, DEPTH);
    }

    // Writing the pixels to an image here
    FILE *fp = fopen("image.ppm", "wb");
    if (fp == NULL)
    {
        printf("Error\n");
        return 1;
    }

    fprintf(fp, "P6\n");
    fprintf(fp, "%d %d\n", WIDTH, HEIGHT);
    fprintf(fp, "255\n");

    size_t pixle_written = fwrite(pix_buffer, DEPTH, WIDTH * HEIGHT, fp);
    printf("%zu pixles is written\n", pixle_written);
    fclose(fp);
}
