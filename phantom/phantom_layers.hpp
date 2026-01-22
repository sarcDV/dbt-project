#pragma once
#include "../core/volume.hpp"

// Add adipose + glandular layered background
void addLayeredBackground(Volume3D& vol,
                          float mu_adipose = 0.5f,
                          float mu_gland  = 0.9f);
