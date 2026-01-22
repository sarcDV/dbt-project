#pragma once
#include <vector>

// Simple 2D box blur used to simulate scatter
void boxBlur2D(std::vector<double>& img,
               int width,
               int height,
               int radius);
