#include "detector_effects.hpp"
#include "scatter.hpp"
#include <cmath>

void applyDetectorEffects(const Projections& idealLineInt,
                          Projections& measuredProj,
                          double I0,
                          double gain_std,
                          double elec_sigma,
                          double scatter_alpha,
                          int scatter_radius,
                          std::mt19937& rng)
{
    int nAngles = idealLineInt.n_angles;
    int Nu = idealLineInt.det_u;
    int Nv = idealLineInt.det_v;

    std::normal_distribution<double> gain_dist(1.0, gain_std);
    std::normal_distribution<double> elec_dist(0.0, elec_sigma);

    for (int ia = 0; ia < nAngles; ++ia) {

        std::vector<double> counts(Nu * Nv, 0.0);

        for (int iv = 0; iv < Nv; ++iv) {
            for (int iu = 0; iu < Nu; ++iu) {

                float L = idealLineInt.at(ia, iv, iu);
                double I_ideal = I0 * std::exp(-double(L));
                if (I_ideal < 0.0) I_ideal = 0.0;

                std::poisson_distribution<int> pois(I_ideal);
                int k = pois(rng);
                double I_poiss = double(k);

                double g = gain_dist(rng);
                double I_gain = I_poiss * g;

                double I_elec = I_gain + elec_dist(rng);
                if (I_elec < 0.0) I_elec = 0.0;

                counts[iv * Nu + iu] = I_elec;
            }
        }

        std::vector<double> scatter = counts;
        boxBlur2D(scatter, Nu, Nv, scatter_radius);

        for (size_t idx = 0; idx < counts.size(); ++idx)
            counts[idx] += scatter_alpha * scatter[idx];

        for (int iv = 0; iv < Nv; ++iv) {
            for (int iu = 0; iu < Nu; ++iu) {
                double I_meas = counts[iv * Nu + iu];
                if (I_meas < 1.0) I_meas = 1.0;
                double L_meas = -std::log(I_meas / I0);
                measuredProj.at(ia, iv, iu) = float(L_meas);
            }
        }
    }
}
