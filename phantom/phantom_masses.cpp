#include "phantom_masses.hpp"
#include <cmath>

void addEllipticalMass(Volume3D& vol,
                       float cx_mm, float cy_mm, float cz_mm,
                       float rx_mm, float ry_mm, float rz_mm,
                       float delta_mu)
{
    int nx = vol.nx, ny = vol.ny, nz = vol.nz;
    float cx = (nx - 1) * 0.5f;
    float cy = (ny - 1) * 0.5f;
    float cz = (nz - 1) * 0.5f;

    for (int iz = 0; iz < nz; ++iz)
        for (int iy = 0; iy < ny; ++iy)
            for (int ix = 0; ix < nx; ++ix) {

                float x = (ix - cx) * vol.dx;
                float y = (iy - cy) * vol.dy;
                float z = (iz - cz) * vol.dz;

                float dx = (x - cx_mm) / rx_mm;
                float dy = (y - cy_mm) / ry_mm;
                float dz = (z - cz_mm) / rz_mm;

                if (dx*dx + dy*dy + dz*dz <= 1.0f)
                    vol.at(ix, iy, iz) += delta_mu;
            }
}
