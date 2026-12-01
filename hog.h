#ifndef HOG_H
#define HOG_H

#define CELL_SIZE 8
#define HOG_BINS 9

/* 梯度算子 */
typedef void (*HogGradientOperator)(
    unsigned char image[CELL_SIZE][CELL_SIZE],
    int x, int y,
    int *gx, int *gy
);

void hog_gradient_central(
    unsigned char image[CELL_SIZE][CELL_SIZE],
    int x, int y,
    int *gx, int *gy
);

void hog_gradient_sobel(
    unsigned char image[CELL_SIZE][CELL_SIZE],
    int x, int y,
    int *gx, int *gy
);

/* 输出梯度直方图 */
void hog_cell_histogram(
    unsigned char image[CELL_SIZE][CELL_SIZE],
    double histogram[HOG_BINS],
    HogGradientOperator gradient_operator
);

#endif // HOG_H