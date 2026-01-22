#pragma once
#include <vector>

struct ProjectionGeometry {
    float angle_rad;
    float source_radius;
    float det_radius;

    int det_u, det_v;
    float du, dv;

    float det_tilt_x;
    float det_tilt_z;

    float det_offset_u;
    float det_offset_v;
};

struct Projections {
    int n_angles;
    int det_u, det_v;
    std::vector<float> data;

    Projections(int n_angles_, int det_u_, int det_v_)
        : n_angles(n_angles_), det_u(det_u_), det_v(det_v_),
          data(n_angles_ * det_v_ * det_u_, 0.0f) {}

    inline float& at(int ia, int iv, int iu) {
        return data[(ia * det_v + iv) * det_u + iu];
    }

    inline const float& at(int ia, int iv, int iu) const {
        return data[(ia * det_v + iv) * det_u + iu];
    }
};
