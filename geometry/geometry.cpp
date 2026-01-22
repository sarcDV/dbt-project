#include "geometry.hpp"
#include <cmath>

RayFrame buildRayFrame(const ProjectionGeometry& geom)
{
    RayFrame rf;

    float theta = geom.angle_rad;
    float cosT = std::cos(theta);
    float sinT = std::sin(theta);

    // ---------------------------------------------------------
    // 1. Source position on the DBT arc
    // ---------------------------------------------------------
    rf.Sx = -geom.source_radius * sinT;
    rf.Sy =  0.0f;
    rf.Sz = -geom.source_radius * cosT;

    // ---------------------------------------------------------
    // 2. Detector center on opposite side of arc
    // ---------------------------------------------------------
    rf.Dx0 =  geom.det_radius * sinT;
    rf.Dy0 =  0.0f;
    rf.Dz0 =  geom.det_radius * cosT;

    // ---------------------------------------------------------
    // 3. Detector normal (from source to detector center)
    // ---------------------------------------------------------
    float nx = rf.Dx0 - rf.Sx;
    float ny = rf.Dy0 - rf.Sy;
    float nz = rf.Dz0 - rf.Sz;
    float nL = std::sqrt(nx*nx + ny*ny + nz*nz);
    nx /= nL; ny /= nL; nz /= nL;

    // ---------------------------------------------------------
    // 4. Base detector axes before tilt
    //    v-axis = +y direction
    //    u-axis = v × n
    // ---------------------------------------------------------
    float vx0 = 0.0f, vy0 = 1.0f, vz0 = 0.0f;

    float ux0 = vy0 * nz - vz0 * ny;
    float uy0 = vz0 * nx - vx0 * nz;
    float uz0 = vx0 * ny - vy0 * nx;

    float uL = std::sqrt(ux0*ux0 + uy0*uy0 + uz0*uz0);
    if (uL < 1e-6f) {
        // fallback if normal is too close to y-axis
        ux0 = 1.0f; uy0 = 0.0f; uz0 = 0.0f;
        uL = 1.0f;
    }
    ux0 /= uL; uy0 /= uL; uz0 /= uL;

    // Recompute v = n × u to ensure orthogonality
    vx0 = ny * uz0 - nz * uy0;
    vy0 = nz * ux0 - nx * uz0;
    vz0 = nx * uy0 - ny * ux0;

    // ---------------------------------------------------------
    // 5. Apply detector tilt (around x and z axes)
    // ---------------------------------------------------------
    float tx = geom.det_tilt_x;
    float tz = geom.det_tilt_z;

    auto rotateXZ = [&](float &x, float &y, float &z) {
        // rotate around x-axis
        if (std::abs(tx) > 1e-6f) {
            float c = std::cos(tx), s = std::sin(tx);
            float y2 = c*y - s*z;
            float z2 = s*y + c*z;
            y = y2; z = z2;
        }
        // rotate around z-axis
        if (std::abs(tz) > 1e-6f) {
            float c = std::cos(tz), s = std::sin(tz);
            float x2 = c*x - s*y;
            float y2 = s*x + c*y;
            x = x2; y = y2;
        }
    };

    rotateXZ(ux0, uy0, uz0);
    rotateXZ(vx0, vy0, vz0);

    // ---------------------------------------------------------
    // 6. Scale by pixel size
    // ---------------------------------------------------------
    rf.ux = ux0 * geom.du;
    rf.uy = uy0 * geom.du;
    rf.uz = uz0 * geom.du;

    rf.vx = vx0 * geom.dv;
    rf.vy = vy0 * geom.dv;
    rf.vz = vz0 * geom.dv;

    // ---------------------------------------------------------
    // 7. Apply in-plane detector offsets
    // ---------------------------------------------------------
    rf.Dx0 += geom.det_offset_u * ux0 + geom.det_offset_v * vx0;
    rf.Dy0 += geom.det_offset_u * uy0 + geom.det_offset_v * vy0;
    rf.Dz0 += geom.det_offset_u * uz0 + geom.det_offset_v * vz0;

    return rf;
}
