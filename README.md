# Digital Breast Tomosynthesis (DBT) Simulator & SART Reconstructor  
*A modular C++17 project for forward/adjoint operators, phantom generation, detector physics, and iterative reconstruction.*

---

## Overview

This project implements a **fully modular Digital Breast Tomosynthesis (DBT)** simulation and reconstruction pipeline in modern C++17.  
It is designed for clarity, extensibility, and research‑grade experimentation, following an operator‑based structure similar to MRI reconstruction frameworks.

The codebase includes:

- A **3D volume model** with configurable voxel geometry  
- A **DBT forward projector** (line‑integral ray‑driven)  
- A **DBT backprojector** (adjoint of the forward model)  
- A **SART iterative reconstruction loop**  
- A **layered breast phantom**, **ellipsoidal masses**, and **microcalcification clusters**  
- A **detector model** including Beer–Lambert, Poisson noise, gain variation, electronic noise, and scatter  
- Simple **PGM output** for projections and reconstructed slices  
- A clean, research‑friendly **modular folder structure**

---

## Folder Structure

```
dbt_project/
│
├── core/          # Volume, projections, sampling
├── geometry/      # Ray-frame construction
├── operator/      # Forward and adjoint operators
├── phantom/       # Layered background, masses, microcalcs
├── detector/      # Detector effects + scatter
├── io/            # PGM writers
└── main.cpp       # Full simulation + SART reconstruction
```

Each module is self‑contained and easy to extend.

---

## Features

### Forward Model
- Ray‑driven line‑integral projector  
- Arbitrary number of projection angles  
- Detector tilt and in‑plane offsets  
- Pixel‑size‑aware detector basis vectors  
- Modular geometry description

### Detector Physics
- Beer–Lambert exponential attenuation  
- Poisson quantum noise  
- Gain variation  
- Electronic readout noise  
- Scatter via 2D box blur  

### Phantom Generation
- Adipose/glandular layered background  
- Ellipsoidal masses  
- Randomized microcalcification clusters  

### Reconstruction
- SART iterative algorithm  
- Per‑angle forward + backprojection  
- Voxel‑wise normalization  
- Positivity enforcement  
- Slice export at each iteration

---

## Build Instructions

### Requirements
- C++17 compiler (GCC, Clang, MSVC)
- CMake ≥ 3.12

### Build

```bash
mkdir build
cd build
cmake ..
make -j8
```

This produces the executable:

```
./dbt_recon
```

---

## Output

The program generates:

- **Measured projections**  
  ```
  measured_L_00.pgm
  measured_L_01.pgm
  ...
  ```

- **Reconstruction slices** (mid‑slice after each SART iteration)  
  ```
  recon_iter01_mid.pgm
  recon_iter02_mid.pgm
  ...
  ```

These can be viewed with any image viewer or loaded into Python/Matlab.

---

## Extending the Project

The modular design makes it easy to add:

- New phantoms  
- Alternative detector models  
- Regularized reconstruction (TV, wavelets, learned priors)  
- GPU acceleration (CUDA/OpenCL)  
- Alternative projectors (distance‑driven, separable footprint, Siddon)

Each module is isolated and can be replaced independently.

---

## License

You may choose any license you prefer (MIT recommended).  
If you want, I can generate a ready‑to‑use `LICENSE` file.

---

## Citation

If you use this code in academic work, please cite this repository.

---

## Author

Developed by **Alessandro Sciarra**  
Physicist & Senior Imaging Engineer

---

## Acknowledgments

This project structure and documentation were refined with the help of Microsoft Copilot.

