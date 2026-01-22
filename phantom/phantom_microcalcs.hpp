#pragma once
#include "../core/volume.hpp"
#include <random>

// Add a cluster of microcalcifications
void addMicrocalcCluster(Volume3D& vol,
                         float cx_mm, float cy_mm, float cz_mm,
                         float cluster_radius_mm,
                         int n_calcs,
                         float calc_radius_mm,
                         float delta_mu,
                         std::mt19937& rng);
