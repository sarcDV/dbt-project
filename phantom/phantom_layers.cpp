#include "phantom_layers.hpp"
#include <cmath>

void addLayeredBackground(Volume3D& vol,
                          float mu_adipose,
                          float mu_gland)
{
    int nx = vol.nx, ny = vol.ny, nz = vol.nz;
    float cz = (nz - 1) * 0.5f;

    for (int iz = 0; iz < nz; ++iz) {
        float z_rel = (iz - cz) / float(nz);
        float base = (std::abs(z_rel) < 0.15f) ? mu_gland : mu_adipose;

        for (int iy = 0; iy < ny; ++iy)
            for (int ix = 0; ix < nx; ++ix)
                vol.at(ix, iy, iz) = base;
    }
}
