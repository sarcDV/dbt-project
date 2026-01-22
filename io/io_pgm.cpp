#include "io_pgm.hpp"
#include <fstream>
#include <limits>
#include <algorithm>

bool saveProjectionAsPGM(const Projections& proj,
                         int ia,
                         const std::string& filename)
{
    int Nu = proj.det_u;
    int Nv = proj.det_v;

    float minVal = std::numeric_limits<float>::max();
    float maxVal = std::numeric_limits<float>::lowest();

    for (int iv = 0; iv < Nv; ++iv)
        for (int iu = 0; iu < Nu; ++iu) {
            float v = proj.at(ia, iv, iu);
            minVal = std::min(minVal, v);
            maxVal = std::max(maxVal, v);
        }

    if (maxVal <= minVal) {
        minVal = 0.0f;
        maxVal = 1.0f;
    }

    std::ofstream ofs(filename, std::ios::binary);
    if (!ofs) return false;

    ofs << "P5\n" << Nu << " " << Nv << "\n255\n";

    for (int iv = 0; iv < Nv; ++iv)
        for (int iu = 0; iu < Nu; ++iu) {
            float v = proj.at(ia, iv, iu);
            float norm = (v - minVal) / (maxVal - minVal);
            norm = std::clamp(norm, 0.0f, 1.0f);
            unsigned char px = static_cast<unsigned char>(norm * 255.0f + 0.5f);
            ofs.write(reinterpret_cast<char*>(&px), 1);
        }

    return true;
}

bool saveVolumeSliceAsPGM(const Volume3D& vol,
                          int iz,
                          const std::string& filename)
{
    if (iz < 0 || iz >= vol.nz)
        return false;

    int Nx = vol.nx;
    int Ny = vol.ny;

    float minVal = std::numeric_limits<float>::max();
    float maxVal = std::numeric_limits<float>::lowest();

    for (int iy = 0; iy < Ny; ++iy)
        for (int ix = 0; ix < Nx; ++ix) {
            float v = vol.at(ix, iy, iz);
            minVal = std::min(minVal, v);
            maxVal = std::max(maxVal, v);
        }

    if (maxVal <= minVal) {
        minVal = 0.0f;
        maxVal = 1.0f;
    }

    std::ofstream ofs(filename, std::ios::binary);
    if (!ofs) return false;

    ofs << "P5\n" << Nx << " " << Ny << "\n255\n";

    for (int iy = 0; iy < Ny; ++iy)
        for (int ix = 0; ix < Nx; ++ix) {
            float v = vol.at(ix, iy, iz);
            float norm = (v - minVal) / (maxVal - minVal);
            norm = std::clamp(norm, 0.0f, 1.0f);
            unsigned char px = static_cast<unsigned char>(norm * 255.0f + 0.5f);
            ofs.write(reinterpret_cast<char*>(&px), 1);
        }

    return true;
}
