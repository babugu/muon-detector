# Physical Modeling & Mathematical Derivations (`docs/physics_modeling.md`)

This document summarizes the theoretical foundation of cosmic-ray muon multiple Coulomb scattering and Point-of-Closest-Approach (PoCA) principle reviewed in Chapter 2 of the thesis.

---

## 1. Four-Step Scattering Derivation Chain

### Step 1 — Rutherford Differential Scattering Cross-Section
A relativistic charged particle (muon, charge $z = 1$, momentum $p$, velocity $v = \beta c$) undergoing single elastic Coulomb scattering off a target nucleus of atomic number $Z$ follows:

$$\frac{d\sigma(\theta)}{d\Omega} = \frac{1}{4} \, z \, Z \, \left(\frac{e^2}{p v}\right)^2 \frac{1}{\sin^4(\theta / 2)}$$

### Step 2 — Molière Multiple Scattering & Gaussian Approximation
Traversing a macroscopic thickness $L$, a muon experiences numerous small-angle scatters. By Molière theory (Central Limit Theorem for small angles), the core of the projected angular distribution follows a zero-mean Gaussian:

$$f(\theta_{\text{space}}) \, d\Omega = \frac{1}{2\pi \sigma_\theta^2} \exp\!\left(-\frac{\theta_{\text{space}}^2}{2\sigma_\theta^2}\right) d\Omega$$

where the orthogonal projected angles $\theta_{xz}$ and $\theta_{yz}$ are independent and identically distributed.

### Step 3 — Highland / Rossi Scattering Angle Standard Deviation ($\sigma_\theta$)
The RMS projected scattering angle depends on muon momentum $p$ and material thickness normalized by radiation length $L_{\text{rad}}$:

$$\sigma_\theta = \frac{13.6\text{ MeV}}{\beta c p} \, z \, \sqrt{\frac{L}{L_{\text{rad}}}} \left[1 + 0.038 \ln\!\left(\frac{L}{L_{\text{rad}}}\right)\right]$$

### Step 4 — Radiation Length ($L_{\text{rad}}$) & Material Discrimination ($Z$)
The radiation length is approximated by the semi-empirical formula (in $\text{g/cm}^2$, divided by density $\rho$ for linear length):

$$L_{\text{rad}} \approx \frac{716.4 \, A}{Z(Z+1) \ln(287 / \sqrt{Z})}$$

**Inference Logic**: Measuring the scattering angle distribution yields $\sigma_\theta \rightarrow$ solving for $L_{\text{rad}} \rightarrow$ inverting for atomic number $Z$, enabling passive discrimination of high-$Z$ shielded materials without artificial radiation sources.

---

## 2. Point of Closest Approach (PoCA) Principle Review

> **Attribution**: The PoCA algorithm is a standard muon tomography reconstruction method introduced by Los Alamos National Laboratory (LANL, Schultz et al., 2003). The thesis reviews and summarizes this 4-step principle for future multi-unit array outlook; it is **not** claimed as an original or optimized algorithm.

1. **Single-Scatter Approximation**: Approximate all multiple Coulomb scatters along a muon's path as occurring at one effective vertex.
2. **3D Ray Intersection**: Extrapolate the measured incoming track forward and outgoing track backward; in 3D where skew lines rarely intersect, take the **midpoint of their common perpendicular**.
3. **Voxel Signal Assignment**: Assign the measured scattering metric to the voxel containing the PoCA vertex; assign `0` to traversed path voxels and leave untraversed voxels unassigned.
4. **3D Scattering Density Map**: Average the assigned scattering values per voxel across all recorded muon tracks to reconstruct a 3D scattering-density map.
