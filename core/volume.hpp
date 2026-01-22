#pragma once
#include <vector>

struct Volume3D {
    int nx, ny, nz;
    float dx, dy, dz;
    std::vector<float> data;

    Volume3D(int nx_, int ny_, int nz_, float dx_, float dy_, float dz_)
        : nx(nx_), ny(ny_), nz(nz_), dx(dx_), dy(dy_), dz(dz_),
          data(nx_ * ny_ * nz_, 0.0f) {}

    inline float& at(int ix, int iy, int iz) {
        return data[(iz * ny + iy) * nx + ix];
    }

    inline const float& at(int ix, int iy, int iz) const {
        return data[(iz * ny + iy) * nx + ix];
    }
};
