#include <stdio.h>
#include "hog.h"

int main(void) 
{
    /* 生成8*8的灰度图 */
    unsigned char image[CELL_SIZE][CELL_SIZE];
    double histogram[HOG_BINS];
    int x, y, bin;

    for (y = 0; y < CELL_SIZE; y++) {
        for (x = 0; x < CELL_SIZE; x++) {
            image[y][x] = (unsigned char) (10 * x);
        }
    }

    hog_cell_histogram(image, histogram, hog_gradient_central);

    for (bin = 0; bin < HOG_BINS; bin++) {
        printf("%3d deg: %.2f\n", bin * 20, histogram[bin]);
    }

    return 0;
}