# Hardware Design & Detector Assembly (`hardware/`)

## 1. Core Component Selection

| Subsystem | Part / Specification | Key Parameters | Selection Rationale |
|---|---|---|---|
| **Plastic Scintillator** | **Shanghai Shuojie EJ-200** (Polystyrene + PPO + POPOP) | `20 × 50 × 400 mm³`, $\rho = 1.05\text{ g/cm}^3$, $\lambda_{\text{peak}} = 415\text{ nm}$, $\tau_{\text{rise}} = 0.9\text{ ns}$, $\tau_{\text{decay}} = 2.4\text{ ns}$, $n = 1.58$ | Fast pulse timing, non-hygroscopic, low cost for large-area cosmic-ray panels, emission peak matches SiPM PDE. |
| **Reflector Coating** | **$\text{TiO}_2$ Diffuse Paint** | `0.2 mm` thickness, `~90%` reflectivity; `4 × 4 mm²` coupling windows at both ends | Maximizes light collection toward both ends while matching the `4 × 4 mm²` SiPM active area. |
| **Photosensor (SiPM)** | **onsemi (SensL) MicroFJ-40035-TSV** | `4 × 4 mm²` active area, $V_{\text{br}} = 24.2\text{–}24.7\text{ V}$, overvoltage $2.5\text{–}6\text{ V}$ (operated at **`30 V`**), peak PDE `50%` @ `400–450 nm` | Compact solid-state Geiger-mode APD array; immune to magnetic fields, low bias (`30 V` vs. `>1000 V` for PMT). |
| **Optical Coupling** | **HOYTOLUBE Optical Silicone Grease** | Refractive index matching | Eliminates air gap at the `4 × 4 mm²` window to reduce total internal reflection loss. |
| **Light-Tight Wrapping** | Adhesive Aluminum Foil + Black Fiber Tape | Multi-layer optical + mechanical shielding | Blocks ambient light leakage and protects the brittle $\text{TiO}_2$ paint layer. |
| **Bias & Acquisition** | **KORAD KA6003P** DC Supply + **Tektronix MSO54** | `30 V` bias (`<20 mVpp` ripple requirement); `500 MHz`, `6.25 GS/s`, `50 Ω` termination | High-speed `FastFrame` capture directly exporting `.wfm` binary waveforms for MATLAB post-processing. |

---

## 2. Altium Designer Readout PCB (`hardware/altium/`)

### Active Prototype Files (2022-05-09)
- `PCB_Project2.PrjPcb` / `PCB_Project2.PrjPcbStructure` — Altium Designer project & hierarchy
- `Sheet2.SchDoc` — Single-anode SiPM readout schematic with bias RC low-pass filtering (`<20 mVpp` ripple)
- `PCB1.PcbDoc` — **`20 × 60 mm²`** 2-layer PCB layout sized to mount flush against the `20 × 50 mm²` scintillator end-face with edge-launch SMA connectors
- `PCB_Project2.OutJob` — Output job configuration (sanitized local paths)
- `PCB_Project2.pdf` — Earlier reference schematic/layout PDF (`2021-09-22`, kept for design-evolution reference)

### Fabrication & Soldering Notes
- **Prototyping Method**: Rapid PCB prototyping via thermal-transfer masking and ferric-chloride copper etching (not IC tape-out), followed by tinning for trace conductivity.
- **SiPM Assembly**: Mounted using **low-temperature solder paste and hot-air reflow** while avoiding direct hot-air impingement on the silicon MicroFJ-40035-TSV package to prevent thermal damage.
- **Dual-Ended Integration**: Identical readout boards are coupled to both ends of the `400 mm` scintillator bar (`Ch1` and `Ch2` connected to MSO54 via `50 Ω` coaxial cables).

![Assembled Detector Overview](../docs/images/detector_assembled_overview.jpg)
![SiPM Readout PCB Close-up](../docs/images/sipm_readout_pcb.jpg)
