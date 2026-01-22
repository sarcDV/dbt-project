#include "dbt_operator.hpp"
#include <cmath>

DbtOperator::DbtOperator(const std::vector<ProjectionGeometry>& geoms,
                         float step_mm)
    : geometries_(geoms), step_mm_(step_mm)
{
    det_u_ = geoms[0].det_u;
    det_v_ = geoms[0].det_v;
}

void DbtOperator::forward(const Volume3D& vol, Projections& proj) const
{
    for (int ia = 0; ia < geometries_.size(); ++ia)
        forwardSingleAngle(ia, vol, geometries_[ia], proj);
}

void DbtOperator::forwardSingleAngle(int ia,
                                     const Volume3D& vol,
                                     const ProjectionGeometry& geom,
                                     Projections& proj) const
{
    RayFrame rf = buildRayFrame(geom);

    float maxLength = geom.source_radius + geom.det_radius + 50.0f;
    int nSteps = int(maxLength / step_mm_);

    for (int iv = 0; iv < geom.det_v; ++iv) {
        for (int iu = 0; iu < geom.det_u; ++iu) {

            float cu = iu - (geom.det_u - 1) * 0.5f;
            float cv = iv - (geom.det_v - 1) * 0.5f;

            float Dx = rf.Dx0 + cu * rf.ux + cv * rf.vx;
            float Dy = rf.Dy0 + cu * rf.uy + cv * rf.vy;
            float Dz = rf.Dz0 + cu * rf.uz + cv * rf.vz;

            float rx = Dx - rf.Sx;
            float ry = Dy - rf.Sy;
            float rz = Dz - rf.Sz;

            float L = std::sqrt(rx*rx + ry*ry + rz*rz);
            if (L < 1e-6f) {
                proj.at(ia, iv, iu) = 0.0f;
                continue;
            }

            rx /= L; ry /= L; rz /= L;

            float t = 0.0f;
            float integral = 0.0f;

            for (int s = 0; s < nSteps; ++s) {
                float x = rf.Sx + t * rx;
                float y = rf.Sy + t * ry;
                float z = rf.Sz + t * rz;

                integral += sampleVolumeNN(vol, x, y, z) * step_mm_;
                t += step_mm_;
            }

            proj.at(ia, iv, iu) = integral;
        }
    }
}

void DbtOperator::adjoint(const Projections& errorProj,
                          Volume3D& updateVol,
                          Volume3D& weightVol) const
{
    for (int ia = 0; ia < geometries_.size(); ++ia)
        backProjectErrorSingleAngle(ia, geometries_[ia],
                                    errorProj, updateVol, weightVol);
}

void DbtOperator::backProjectErrorSingleAngle(int ia,
                                              const ProjectionGeometry& geom,
                                              const Projections& errorProj,
                                              Volume3D& updateVol,
                                              Volume3D& weightVol) const
{
    RayFrame rf = buildRayFrame(geom);

    float maxLength = geom.source_radius + geom.det_radius + 50.0f;
    int nSteps = int(maxLength / step_mm_);

    for (int iv = 0; iv < geom.det_v; ++iv) {
        for (int iu = 0; iu < geom.det_u; ++iu) {

            float e_val = errorProj.at(ia, iv, iu);
            if (std::abs(e_val) < 1e-8f) continue;

            float cu = iu - (geom.det_u - 1) * 0.5f;
            float cv = iv - (geom.det_v - 1) * 0.5f;

            float Dx = rf.Dx0 + cu * rf.ux + cv * rf.vx;
            float Dy = rf.Dy0 + cu * rf.uy + cv * rf.vy;
            float Dz = rf.Dz0 + cu * rf.uz + cv * rf.vz;

            float rx = Dx - rf.Sx;
            float ry = Dy - rf.Sy;
            float rz = Dz - rf.Sz;

            float L = std::sqrt(rx*rx + ry*ry + rz*rz);
            if (L < 1e-6f) continue;

            rx /= L; ry /= L; rz /= L;

            float t = 0.0f;

            for (int s = 0; s < nSteps; ++s) {
                float x = rf.Sx + t * rx;
                float y = rf.Sy + t * ry;
                float z = rf.Sz + t * rz;

                float cx = (updateVol.nx - 1) * 0.5f;
                float cy = (updateVol.ny - 1) * 0.5f;
                float cz = (updateVol.nz - 1) * 0.5f;

                int ix = int(std::round(x / updateVol.dx + cx));
                int iy = int(std::round(y / updateVol.dy + cy));
                int iz = int(std::round(z / updateVol.dz + cz));

                if (ix >= 0 && ix < updateVol.nx &&
                    iy >= 0 && iy < updateVol.ny &&
                    iz >= 0 && iz < updateVol.nz)
                {
                    updateVol.at(ix, iy, iz) += e_val * step_mm_;
                    weightVol.at(ix, iy, iz) += step_mm_;
                }

                t += step_mm_;
            }
        }
    }
}
