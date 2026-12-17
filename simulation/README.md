# Geant4 Monte Carlo Optical & Particle Simulation (`simulation/`)

## 1. Scope & Provenance

This directory contains the self-authored **7-class Geant4 application** (`exampleB1` derived from Geant4 B1) used during detector design to model scintillation physics, optical photon transport, surface boundary reflections, and ROOT histogram/Ntuple scoring.

> **Important Technical Note on Archived Code vs. Thesis Chapter 3**
> - **Archived Source (`src/DetectorConstruction.cc`)**: Preserves the **optical-photon transport benchmark** configured with a `4 × 4 × 20 mm³` LYSO crystal, `BaSO4` diffuse reflector, and a `PhotonDet` vacuum readout window under `511 keV` gamma excitation (alongside commented/test blocks for `BGO`, `LaBr3`, and `LXe`).
> - **Thesis Chapter 3 Muon Energy-Deposition Study**: Simulated a `20 × 50 × 400 mm³` **EJ-200** plastic scintillator bar (`0.2 mm TiO2` reflector, `90%` reflectivity, `4 × 4 mm²` dual-end coupling windows) using `G4GeneralParticleSource` (GPS) with a custom natural sea-level muon spectrum (`1–100 GeV`, `0°–90°` zenith distribution, 50,000 events). Those ROOT output histograms are archived in [`../analysis/figures/geant4_root/`](../analysis/figures/geant4_root/), showing a MIP energy-deposition peak around **`4.4 MeV`** ($dE/dx \approx 2.2\text{ MeV/cm} \times 2\text{ cm}$).

---

## 2. Environment & Build Instructions

### Prerequisites
- **Geant4**: `10.7+` or `11.x` (built with `GEANT4_USE_QT=ON` / `OPENGL_X11=ON` for interactive visualization, and `G4AnalysisManager` ROOT support).
- **CMake**: `3.16 – 3.21+`
- **Compiler**: GCC (`g++` with C++17) or Clang.

### Build & Run
```bash
cd simulation
mkdir -p build && cd build
cmake -DGeant4_DIR=/path/to/geant4/lib/Geant4-xx.x.x ..
make -j$(nproc)

# Batch mode (outputs B1.root)
./exampleB1 run1.mac

# Interactive visualization mode (executes init_vis.mac -> vis.mac)
./exampleB1
```

---

## 3. Class Architecture (7 Core Classes)

| Class | File | Responsibility |
|---|---|---|
| `DetectorConstruction` | `src/DetectorConstruction.cc` (26 KB) | Defines elements/materials, `G4MaterialPropertiesTable` optical tables, crystal + reflector + `PhotonDet` geometry, and `G4LogicalBorderSurface` optical boundaries. |
| `PhysicsList` | `src/PhysicsList.cc` | Modular physics list combining `G4EmStandardPhysics` with `G4OpticalPhysics` (`defaultCutValue = 0.1 mm`). |
| `PrimaryGeneratorAction` | `src/PrimaryGeneratorAction.cc` | Configures `G4ParticleGun` (`gamma`, `511 keV`, randomized across 80% of envelope XY). |
| `ActionInitialization` | `src/ActionInitialization.cc` | Registers user actions for both Master and Worker threads (MT-safe). |
| `RunAction` | `src/RunAction.cc` | Initializes `G4AnalysisManager` (`B1.root`: 4× `H1`, 1× `H2`, 1× `Ntuple`), merges `G4Accumulable` dose, prints generated vs. detected optical photon counts. |
| `EventAction` | `src/EventAction.cc` | Resets per-event energy deposition and photon counters; fills `H1`, `H2`, and `Ntuple` at `EndOfEventAction`. |
| `SteppingAction` | `src/SteppingAction.cc` | Accumulates `edepStep`, counts newly generated `opticalphoton` tracks at `StepID == 1`, and scores photons exiting `PhotonDet -> World`. |

---

## 4. `G4MaterialPropertiesTable` Optical Configuration

To enable Geant4 optical scintillation and boundary tracking (`G4OpticalPhysics`), five core properties are configured on the scintillator `G4MaterialPropertiesTable`:

1. **`RINDEX`** (Refractive Index vs. Photon Energy): Controls Fresnel reflection/refraction and total internal reflection (TIR) at the scintillator–reflector and scintillator–SiPM interfaces (e.g., `1.81` for LYSO, `1.58` for EJ-200).
2. **`ABSLENGTH`** (Optical Absorption Length): Governs bulk self-absorption probability over photon path length (`13.8 cm` in the LYSO block; long attenuation length in EJ-200).
3. **`SCINTILLATIONCOMPONENT1`** (Normalized Emission Spectrum): 59-point spectral distribution across `1.79–3.53 eV` (`~350–690 nm`), matching the SiPM PDE curve.
4. **`SCINTILLATIONYIELD`** (Light Yield): Photons emitted per unit deposited energy (e.g., `30,000 / MeV` for LYSO; ~`50–60%` anthracene / ~`10,000 photons/MeV` for EJ-200).
5. **`SCINTILLATIONTIMECONSTANT1`** (Decay Time Constant): Fast scintillation decay time (`40 ns` for LYSO; `2.4 ns` decay / `0.9 ns` rise for EJ-200), alongside `RESOLUTIONSCALE`.

*Known Minor Quirks in Archived Snapshot*: In `DetectorConstruction.cc` line 439, `RefCrySurface1Properties` is attached to `OpRefSurface` instead of `OpRefSurface1`; in `EventAction.cc` line 75, `FillH2(3, ...)` is called while only `H2` index `0` is booked in `RunAction.cc`. Left verbatim to preserve exact thesis archive fidelity.

---

## 5. Scintillator Material Trade-Offs

| Material | Density ($\text{g/cm}^3$) | Peak Emission (nm) | Decay Time (ns) | Hygroscopic | Engineering Trade-Off |
|---|---|---|---|---|---|
| **EJ-200 (Plastic)** ✅ | `1.05` | `415` (`410–425`) | `2.4` (rise `0.9`) | No | **Selected** for physical prototype: low cost, machinable to `400 mm` bars, fast timing, matches `400–450 nm` SiPM peak PDE. |
| **LYSO** | `7.14` | `420` | `40` | No | High stopping power & light yield (`~30k/MeV`), ideal for 511 keV PET; too costly for large-area cosmic muon panels. |
| **BGO** | `7.10` | `480` | `300` | No | High $Z$ and density, but slow decay (`300 ns`) and lower light output. |
| **LaBr₃(Ce)** | `5.06` | `380` | `16` | **Yes** | Exceptional energy resolution, but hygroscopic (requires hermetic encapsulation) and expensive. |
