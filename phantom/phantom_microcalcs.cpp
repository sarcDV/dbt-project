#include "phantom_microcalcs.hpp"
#include <cmath>

void addMicrocalcCluster(Volume3D& vol,
                         float cx_mm, float cy_mm, float cz_mm,
                         float cluster_radius_mm,
                         int n_calcs,
                         float calc_radius_mm,
                         float delta_mu,
                         std::mt19937& rng)
{
    std::uniform_real_distribution<float> uni(-1.0f, 1.0f);

    int nx = vol.nx, ny = vol.ny, nz = vol.nz;
    float cx = (nx - 1) * 0.5f;
    float cy = (ny - 1) * 0.5f;
    float cz = (nz - 1) * 0.5f;

    for (int n = 0; n < n_calcs; ++n) {

        float rx, ry, rz;
        do {
            rx = uni(rng);
            ry = uni(rng);
            rz = uni(rng);
        } while (rx*rx + ry*ry + rz*rz > 1.0f);

        float px = cx_mm + rx * cluster_radius_mm;
        float py = cy_mm + ry * cluster_radius_mm;
        float pz = cz_mm + rz * cluster_radius_mm;

        float r2 = calc_radius_mm * calc_radius_mm;

        for (int iz = 0; iz < nz; ++iz)
            for (int iy = 0; iy < ny; ++iy)
                for (int ix = 0; ix < nx; ++ix) {

                    float x = (ix - cx) * vol.dx;
                    float y = (iy - cy) * vol.dy;
                    float z = (iz - cz) * vol.dz;

                    float dx = x - px;
                    float dy = y - py;
                    float dz = z - pz;

                    if (dx*dx + dy*dy + dz*dz <= r2)
                        vol.at(ix, iy, iz) += delta_mu;
                }
    }
}
