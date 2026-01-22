#pragma once
#include "../core/volume.hpp"

// Add an ellipsoidal mass with increased attenuation
void addEllipticalMass(Volume3D& vol,
                       float cx_mm, float cy_mm, float cz_mm,
                       float rx_mm, float ry_mm, float rz_mm,
                       float delta_mu);
