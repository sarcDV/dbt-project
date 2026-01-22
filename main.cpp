#include <iostream>
#include <random>
#include <vector>
#include <cmath>

#include "core/volume.hpp"
#include "core/projections.hpp"
#include "operator/dbt_operator.hpp"

#include "phantom/phantom_layers.hpp"
#include "phantom/phantom_masses.hpp"
#include "phantom/phantom_microcalcs.hpp"

#include "detector/detector_effects.hpp"
#include "io/io_pgm.hpp"

int main()
{
    std::mt19937 rng(12345);

    int nx = 128, ny = 128, nz = 64;
    float dx = 0.4f, dy = 0.4f, dz = 0.4f;

    Volume3D trueVol(nx, ny, nz, dx, dy, dz);

    addLayeredBackground(trueVol, 0.5f, 0.9f);

    addEllipticalMass(trueVol,
                      0.0f, 0.0f, -2.0f,
                      8.0f, 8.0f, 4.0f,
                      0.6f);

    addMicrocalcCluster(trueVol,
                        15.0f, 5.0f, 2.0f,
                        3.0f,
                        8,
                        0.4f,
                        3.0f,
                        rng);

    int nAngles = 15;
    float startDeg = -7.5f;
    float endDeg   = +7.5f;

    int det_u = 256;
    int det_v = 128;
    float du = 0.4f;
    float dv = 0.4f;

    float source_radius = 650.0f;
    float det_radius    = 650.0f;

    std::vector<ProjectionGeometry> geoms;
    geoms.reserve(nAngles);

    for (int ia = 0; ia < nAngles; ++ia) {
        float alpha = startDeg + (endDeg - startDeg) * ia / (nAngles - 1);

        ProjectionGeometry g{
            alpha * float(M_PI) / 180.0f,
            source_radius,
            det_radius,
            det_u,
            det_v,
            du,
            dv,
            0.0f,
            0.0f,
            0.0f,
            0.0f
        };

        geoms.push_back(g);
    }

    DbtOperator A(geoms, 0.5f);

    Projections idealLineInt(nAngles, det_u, det_v);
    Projections measuredProj(nAngles, det_u, det_v);

    A.forward(trueVol, idealLineInt);

    applyDetectorEffects(idealLineInt,
                         measuredProj,
                         20000.0,
                         0.02,
                         5.0,
                         0.1,
                         8,
                         rng);

    for (int ia = 0; ia < nAngles; ++ia) {
        char buf[256];
        std::snprintf(buf, sizeof(buf), "measured_L_%02d.pgm", ia);
        saveProjectionAsPGM(measuredProj, ia, buf);
    }

    Volume3D recon(nx, ny, nz, dx, dy, dz);

    int nIter = 10;
    float relaxation = 0.5f;

    Projections syntheticProj(nAngles, det_u, det_v);
    Projections errorProj(nAngles, det_u, det_v);

    for (int it = 0; it < nIter; ++it) {

        Volume3D updateVol(nx, ny, nz, dx, dy, dz);
        Volume3D weightVol(nx, ny, nz, dx, dy, dz);

        for (int ia = 0; ia < nAngles; ++ia) {

            A.forwardSingleAngle(ia, recon, geoms[ia], syntheticProj);

            for (int iv = 0; iv < det_v; ++iv)
                for (int iu = 0; iu < det_u; ++iu)
                    errorProj.at(ia, iv, iu) =
                        measuredProj.at(ia, iv, iu) -
                        syntheticProj.at(ia, iv, iu);

            A.backProjectErrorSingleAngle(ia,
                                          geoms[ia],
                                          errorProj,
                                          updateVol,
                                          weightVol);
        }

        for (int iz = 0; iz < nz; ++iz)
            for (int iy = 0; iy < ny; ++iy)
                for (int ix = 0; ix < nx; ++ix) {
                    float w = weightVol.at(ix, iy, iz);
                    if (w > 1e-6f)
                        recon.at(ix, iy, iz) += relaxation *
                                                (updateVol.at(ix, iy, iz) / w);
                }

        for (auto& v : recon.data)
            if (v < 0.0f) v = 0.0f;

        char buf[256];
        std::snprintf(buf, sizeof(buf), "recon_iter%02d_mid.pgm", it + 1);
        saveVolumeSliceAsPGM(recon, nz / 2, buf);
    }

    return 0;
}

