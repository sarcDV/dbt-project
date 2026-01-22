#include "sampling.hpp"
#include <cmath>

float sampleVolumeNN(const Volume3D& vol, float x, float y, float z)
{
    float cx = (vol.nx - 1) * 0.5f;
    float cy = (vol.ny - 1) * 0.5f;
    float cz = (vol.nz - 1) * 0.5f;

    int ix = int(std::round(x / vol.dx + cx));
    int iy = int(std::round(y / vol.dy + cy));
    int iz = int(std::round(z / vol.dz + cz));

    if (ix < 0 || ix >= vol.nx ||
        iy < 0 || iy >= vol.ny ||
        iz < 0 || iz >= vol.nz)
        return 0.0f;

    return vol.at(ix, iy, iz);
}
