#pragma once
#include "../core/projections.hpp"

// RayFrame: fully describes the source and detector coordinate frame
struct RayFrame {
    float Sx, Sy, Sz;       // source position
    float Dx0, Dy0, Dz0;    // detector center
    float ux, uy, uz;       // detector u-axis (scaled by du)
    float vx, vy, vz;       // detector v-axis (scaled by dv)
};

// Build the ray frame for a given projection geometry
RayFrame buildRayFrame(const ProjectionGeometry& geom);
