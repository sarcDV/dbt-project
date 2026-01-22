#include "scatter.hpp"
#include <algorithm>

void boxBlur2D(std::vector<double>& img,
               int width,
               int height,
               int radius)
{
    if (radius <= 0) return;

    std::vector<double> tmp(img.size(), 0.0);

    for (int y = 0; y < height; ++y) {
        double sum = 0.0;
        int count = 0;
        int idx = y * width;

        for (int x = 0; x < width; ++x) {
            int x0 = x - radius;
            int x1 = x + radius;
            if (x0 < 0) x0 = 0;
            if (x1 >= width) x1 = width - 1;

            if (x == 0) {
                sum = 0.0;
                for (int k = x0; k <= x1; ++k)
                    sum += img[idx + k];
                count = x1 - x0 + 1;
            } else {
                int x_prev = x - radius - 1;
                int x_new  = x + radius;

                if (x_prev >= 0) {
                    sum -= img[idx + x_prev];
                    count--;
                }
                if (x_new < width) {
                    sum += img[idx + x_new];
                    count++;
                }
            }

            tmp[idx + x] = sum / std::max(count, 1);
        }
    }

    std::vector<double> out(img.size(), 0.0);

    for (int x = 0; x < width; ++x) {
        double sum = 0.0;
        int count = 0;

        for (int y = 0; y < height; ++y) {
            int y0 = y - radius;
            int y1 = y + radius;
            if (y0 < 0) y0 = 0;
            if (y1 >= height) y1 = height - 1;

            if (y == 0) {
                sum = 0.0;
                for (int k = y0; k <= y1; ++k)
                    sum += tmp[k * width + x];
                count = y1 - y0 + 1;
            } else {
                int y_prev = y - radius - 1;
                int y_new  = y + radius;

                if (y_prev >= 0) {
                    sum -= tmp[y_prev * width + x];
                    count--;
                }
                if (y_new < height) {
                    sum += tmp[y_new * width + x];
                    count++;
                }
            }

            out[y * width + x] = sum / std::max(count, 1);
        }
    }

    img.swap(out);
}
