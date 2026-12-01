#include "hog.h"
#include <math.h>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

void hog_gradient_central(
    unsigned char image[CELL_SIZE][CELL_SIZE],
    int x, int y,
    int *gx, int *gy
) 
{
    *gx = image[y][x + 1] - image[y][x - 1];
    *gy = image[y + 1][x] - image[y - 1][x];
}

void hog_gradient_sobel(
    unsigned char image[CELL_SIZE][CELL_SIZE],
    int x, int y,
    int *gx, int *gy
) 
{
    int left = image[y - 1][x - 1] + 2 * image[y][x - 1] + image[y + 1][x - 1];
    int right = image[y - 1][x + 1] + 2 * image[y][x + 1] + image[y + 1][x + 1];
    int top = image[y - 1][x - 1] + 2 * image[y - 1][x] + image[y - 1][x + 1];
    int bottom = image[y + 1][x - 1] + 2 * image[y + 1][x] + image[y + 1][x + 1];
    *gx = right - left;
    *gy = bottom - top;
}

void hog_cell_histogram(
    unsigned char image[CELL_SIZE][CELL_SIZE],
    double histogram[HOG_BINS],
    HogGradientOperator gradient_operator
)  
{
    int x, y, bin;

    for (bin = 0; bin < HOG_BINS; bin++) {
        histogram[bin] = 0;
    }

    // x：列，y：行
    // 先跳过最外圈，保证上下左右都有邻居
    for (y = 1; y < CELL_SIZE - 1; y++) {
        for (x = 1; x < CELL_SIZE - 1; x++) {
            
            /*
             * 参数说明：
             * - gx, gy: 像素点在x，y方向上的梯度
             * - lower, upper: 投票的上下限。因为最后的统计方向只有几个固定值，例如20°、40°等，
             *                 如果算出来是35°，那么幅度值的1/4贡献给20°，3/4贡献给40°
             * - magnitude：梯度幅度值，结合x和y方向
             * - angle：梯度方向，只取0~160°，不区分正负方向
             * - position：桶的序号
             * - fraction：梯度幅度值应该分配给upper的权重
             */ 
            int gx, gy, lower, upper;
            double magnitude, angle, position, fraction;

            gradient_operator(image, x, y, &gx, &gy);
            magnitude = sqrt((double) gx * gx + (double) gy * gy);

            if (magnitude == 0.0) {
                continue;
            }

            angle = atan2(gy, gx) * (180.0 / M_PI); // 将弧度转换为角度
            if (angle < 0) {
                angle += 180.0;
            }

            /* 方向桶的中心是0、20、40、...、160° */
            position = angle / 20.0;
            lower = (int) position;
            fraction = position - lower;
            lower = lower % HOG_BINS;
            upper = (lower + 1) % HOG_BINS;

            histogram[lower] += magnitude * (1.0 - fraction);
            histogram[upper] += magnitude * fraction;

        }
    }

}