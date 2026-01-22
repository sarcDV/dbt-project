#pragma once
#include "../core/projections.hpp"
#include <random>
#include <vector>

// Apply Beer–Lambert, Poisson noise, gain variation,
// electronic noise, and scatter to ideal line integrals.
void applyDetectorEffects(const Projections& idealLineInt,
                          Projections& measuredProj,
                          double I0,
                          double gain_std,
                          double elec_sigma,
                          double scatter_alpha,
                          int scatter_radius,
                          std::mt19937& rng);
