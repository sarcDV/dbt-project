#pragma once
#include <vector>
#include "../core/volume.hpp"
#include "../core/projections.hpp"
#include "../core/sampling.hpp"
#include "../geometry/geometry.hpp"

class DbtOperator {
public:
    DbtOperator(const std::vector<ProjectionGeometry>& geoms,
                float step_mm = 0.5f);

    // Forward projection: A * x
    void forward(const Volume3D& vol, Projections& proj) const;

    // Forward projection for a single angle
    void forwardSingleAngle(int ia,
                            const Volume3D& vol,
                            const ProjectionGeometry& geom,
                            Projections& proj) const;

    // Backprojection: Aᵀ * e
    void adjoint(const Projections& errorProj,
                 Volume3D& updateVol,
                 Volume3D& weightVol) const;

    // Backprojection for a single angle
    void backProjectErrorSingleAngle(int ia,
                                     const ProjectionGeometry& geom,
                                     const Projections& errorProj,
                                     Volume3D& updateVol,
                                     Volume3D& weightVol) const;

private:
    std::vector<ProjectionGeometry> geometries_;
    float step_mm_;
    int det_u_, det_v_;
};
