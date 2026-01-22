#pragma once
#include "../core/projections.hpp"
#include "../core/volume.hpp"
#include <string>

// Save a single projection (angle ia) as an 8‑bit PGM
bool saveProjectionAsPGM(const Projections& proj,
                         int ia,
                         const std::string& filename);

// Save a single axial slice (z = iz) of a volume as an 8‑bit PGM
bool saveVolumeSliceAsPGM(const Volume3D& vol,
                          int iz,
                          const std::string& filename);
