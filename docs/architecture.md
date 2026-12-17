# System Architecture & Engineering Design (`docs/architecture.md`)

## 1. End-to-End Signal Chain

1. **Radiation Interaction**: Sea-level cosmic-ray muons (`~1–100 GeV`, minimum-ionizing $dE/dx \approx 2.2\text{ MeV/cm}$) traverse the `20 mm` thickness of the horizontal `20 × 50 × 400 mm³` EJ-200 plastic scintillator bar, depositing `~4.4 MeV` at normal incidence.
2. **Scintillation & Light Transport**: Excited polystyrene/PPO/POPOP molecules emit `415 nm` photons (`2.4 ns` decay). A `0.2 mm TiO₂` diffuse coating (`~90%` reflectivity) confines photons toward the two `4 × 4 mm²` end-face optical windows.
3. **Optical-to-Electrical Conversion**: Dual-ended **onsemi MicroFJ-40035-TSV** SiPMs (`30 V` bias, `~50%` peak PDE at `400–450 nm`) convert scintillation photons into Geiger-mode avalanche current pulses.
4. **Analog Front-End PCB**: Each `20 × 60 mm²` 2-layer PCB provides RC low-pass bias filtering (`< 20 mVpp` ripple) and routes the standard anode output to an edge-launch `50 Ω` SMA connector.
5. **High-Speed Acquisition**: A **Tektronix MSO54** (`500 MHz`, `6.25 GS/s`, `50 Ω` input impedance) captures dual-channel `FastFrame` waveforms directly into `:WFM#003` binary files.
6. **Digital Post-Processing**: MATLAB decodes raw ADC frames (`read_wfm_data.m`), subtracts per-pulse DC baseline (`500` leading samples), integrates pulse area, and computes the dual-ended geometric mean $\sqrt{|Q_1 \cdot Q_2|}$.

---

## 2. Detector vs. Photodetector Engineering Trade-Offs

### Scintillator vs. Gas Detectors
- **Gas Detectors (Drift Chambers, RPC, MRPC, Micromegas)** deliver superior spatial/angular resolution via gas-avalanche ionization tracks, but require continuous gas flow, pressure regulation, and kilovolt supplies—making field deployment complex.
- **Plastic Scintillator + SiPM** trades fine spatial resolution for **mechanical ruggedness, zero gas consumables, low-voltage (`30 V`) operation, and rapid assembly**, making it practical for portable outdoor cosmic-ray flux and single-unit validation.

### SiPM vs. PMT
- **PMTs** offer large photocathode area and low dark count, but require `>1 kV` HV supplies, are fragile glass vacuum tubes, and suffer gain degradation in magnetic fields.
- **SiPMs** provide comparable single-photon gain (`~10⁶`) at `30 V`, compact `4 × 4 mm²` PCB integration, and magnetic immunity—at the cost of higher dark count rate (mitigated via dual-ended coincidence/geometric-mean readout and threshold vetoing).

---

## 3. Efficiency Bottleneck & Improvement Path

The `4 × 4 mm²` SiPM window covers only `16 mm²` of the `20 × 50 mm²` (`1,000 mm²`) scintillator end-face. Photons emitted far from the window undergo multiple reflections and bulk attenuation before reaching the SiPM, yielding `40.8%` measured muon efficiency.

As discussed in the thesis outlook (referencing F. Arneodo et al., STYRON 663W + Saint-Gobain BCF-91A):
- Machining a central channel along the plastic scintillator bar and inserting a **Wavelength-Shifting (WLS) fiber** captures isotropic blue scintillation photons along the entire `400 mm` length, re-emits them at a longer wavelength inside the fiber's total-internal-reflection cone, and guides them directly to end-coupled SiPMs—a proven path toward `>80%` detection efficiency.
