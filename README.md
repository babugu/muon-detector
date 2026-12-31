# Muon Particle Detector — Solid-State Scintillation & SiPM Readout System

[![License: MIT](https://img.shields.io/badge/License-MIT-blue.svg)](./LICENSE)
[![Simulation: Geant4 + ROOT](https://img.shields.io/badge/Simulation-Geant4%20%7C%20ROOT-orange.svg)](./simulation/)
[![Hardware: Altium Designer](https://img.shields.io/badge/Hardware-Altium%20Designer%202L-green.svg)](./hardware/)
[![Analysis: MATLAB WFM#003](https://img.shields.io/badge/Analysis-MATLAB%20WFM%23003-blueviolet.svg)](./analysis/)

> **Full-Stack Weak Optical Pulse Detection Prototype** | 基于国产塑料闪烁体与 SiPM 的微弱光脉冲探测器  
> *Monte Carlo Optical Simulation → Custom SiPM Readout PCB → Physical Assembly → Multi-Source Bench Characterization → Tektronix WFM#003 Binary Waveform Pipeline*

> [!IMPORTANT]
> **Scope & Reproducibility Disclosure**: This repository archives a **single-unit** detector prototype (hardware design files, historical documentation, static MATLAB scripts, and a Geant4 optical benchmark). The archived `simulation/` source code runs a **`4 × 4 × 20 mm³` LYSO + `511 keV γ`** benchmark (not the **`EJ-200 + cosmic muon`** configuration behind the historical Chapter 3 histograms in `analysis/figures/`), and raw `.wfm` waveforms are excluded from Git. Accordingly, this repository serves as an engineering/documentation archive rather than a one-click reproduction of historical thesis plots.

This repository documents the end-to-end engineering design, bench characterization, and signal processing of a **portable single-unit cosmic-ray muon detector** built from a **`20 × 50 × 400 mm³` EJ-200 plastic scintillator** and dual-ended **`4 × 4 mm²` onsemi (SensL) MicroFJ-40035-TSV SiPMs**.

---

## Hardware & Experimental Evidence

| Assembled Dual-Ended Detector | Custom SiPM Readout PCBs | Tektronix MSO54 Single-Pulse Capture |
| :---: | :---: | :---: |
| ![Assembled Detector](./docs/images/detector_assembled_overview.jpg) | ![SiPM Readout PCB](./docs/images/sipm_readout_pcb.jpg) | ![Oscilloscope Pulse](./docs/images/oscilloscope_sipm_pulse.jpg) |
| *Light-tight `400 mm` EJ-200 bar wrapped in Al foil & black fiber tape with 4 edge SMA ports.* | *`20 × 60 mm²` etched 2-layer readout boards with mounted `J40035` SiPMs and SMA connectors.* | *MSO54 (`5 mV/div`, `200 ns/div`, `50 Ω`, `FastFrame: 5000`) showing ~6.8 mV SiPM pulse.* |

---

## Key Quantitative Outcomes & Status

| Metric / Deliverable | Recorded Value & Scope |
|---|---|
| **Apparent Cosmic-Ray Muon Detection Efficiency** | **`40.8%`** (reported as **`40%`**, estimated via `5,000` triggers in `3,676.2 s` over `200 cm²` against a reference sea-level flux at `30 V` bias, `25 mV` trigger; background, acceptance, and dead-time unsubtracted) |
| **Cs-137 γ Response Test** | Qualitative `20,000` events in `3.28 s` recorded; percentage efficiency **withdrawn pending denominator reconciliation** (see [`docs/calibration_protocol.md`](./docs/calibration_protocol.md)) |
| **Raw Oscilloscope Dataset** | Historical archive scale: **`86` Tektronix `.wfm` files (`5.17 GB`)** (excluded from Git; committed analysis scripts reference `54` distinct filenames via `:WFM#003` parser) |
| **Geant4 Simulation Snapshot** | `7` C++ classes derived from Geant4 B1 (`LYSO + 511 keV γ` optical snapshot); archived Chapter 3 ROOT histograms (`50,000` events, EJ-200 μ) come from a separate historical configuration |
| **Readout PCB** | Custom `20 × 60 mm²` 2-layer Altium Designer board with RC bias filtering (`<20 mVpp` ripple design requirement) & SMA output |

*(Scope Note: This project validates a **single-unit** detector module as an experimental building block; multi-unit muon scattering tomography and WLS-fiber upgrades remain future work.)*

---

## System Architecture

```mermaid
flowchart LR
    subgraph Physics["1. Incident Radiation"]
        M["Cosmic-Ray Muon<br/>(~1–100 GeV, ~2.2 MeV/cm)"]
        G["Calibration Sources<br/>(Na-22 / Cs-137 / Am-241)"]
    end

    subgraph Opt["2. Scintillation & Coupling"]
        SC["EJ-200 Plastic Scintillator<br/>20×50×400 mm³, λ=415 nm<br/>0.2 mm TiO₂ Reflector (~90%)"]
        W1["4×4 mm² Window +<br/>Silicone Grease (Left)"]
        W2["4×4 mm² Window +<br/>Silicone Grease (Right)"]
    end

    subgraph FE["3. SiPM & Analog Readout"]
        S1["MicroFJ-40035-TSV SiPM<br/>+ 20×60 mm² PCB (30 V Bias)"]
        S2["MicroFJ-40035-TSV SiPM<br/>+ 20×60 mm² PCB (30 V Bias)"]
        PWR["KORAD KA6003P<br/>Low-Ripple 30 V DC"]
    end

    subgraph DAQ["4. Acquisition & Binary DSP"]
        OSC["Tektronix MSO54<br/>500 MHz, 6.25 GS/s, 50 Ω<br/>FastFrame -> .wfm (WFM#003)"]
        MAT["MATLAB Pipeline<br/>read_wfm_data.m -> DC Baseline<br/>-> Geometric Mean sqrt(Q1·Q2)"]
    end

    M --> SC
    G --> SC
    SC --> W1 --> S1
    SC --> W2 --> S2
    PWR --> S1
    PWR --> S2
    S1 -->|Ch1 Coax| OSC
    S2 -->|Ch2 Coax| OSC
    OSC -->|86 Files / 5.17 GB| MAT
```

---

## Engineering Trade-Offs

### 1. Plastic Scintillator + SiPM vs. Gas Detectors (Drift Chamber / RPC / MRPC)

| Dimension | Gas Detectors (Drift / RPC / MRPC) | Plastic Scintillator + SiPM (This Work) |
|---|---|---|
| **Spatial / Angular Resolution** | **High** | Lower (single-bar timing/amplitude) |
| **System Complexity** | High (continuous gas supply, pressure control, HV) | **Low** (solid-state, plug-and-play) |
| **Bias Voltage** | High (`> 1,000 V`) | **Low (`30 V` DC)** |
| **Stability & Field Portability** | Sensitive to ambient pressure/gas leaks | **High stability**, rugged for outdoor deployment |
| **Design Decision** | — | **Trade spatial resolution for portability, cost, and field robustness** |

### 2. SiPM vs. Photomultiplier Tube (PMT)
- **SiPM (`MicroFJ-40035-TSV`)** operates at `30 V` (`Vbr ~24.5 V + ~5.5 V` overvoltage), is millimeter-compact (`4 × 4 mm²`), immune to magnetic fields, and achieves `~50%` peak PDE at `400–450 nm`—matching EJ-200's `415 nm` emission without bulky HV dividers or vacuum glass fragility.

### 3. Efficiency Bottleneck & WLS Fiber Outlook
- Direct end-face coupling (`4 × 4 mm²` SiPM vs. `20 × 50 mm²` cross-section = `1.6%` single-end window area ratio) contributes to self-absorption losses alongside geometric and optical-collection factors. Embedding a **Wavelength-Shifting (WLS) fiber** (e.g., BCF-91A) along the bar axis is noted as a **future upgrade outlook** (target `>80%` efficiency, untested).

---

## Repository Structure

| Directory | Contents | Key Files |
|---|---|---|
| [`simulation/`](./simulation/) | 7-class Geant4 + ROOT optical/particle Monte Carlo simulation | [`DetectorConstruction.cc`](./simulation/src/DetectorConstruction.cc), [`CMakeLists.txt`](./simulation/CMakeLists.txt), [`simulation/README.md`](./simulation/README.md) |
| [`hardware/`](./hardware/) | Altium Designer schematic/PCB layout & component selection | [`PCB_Project2.PrjPcb`](./hardware/altium/PCB_Project2.PrjPcb), [`PCB1.PcbDoc`](./hardware/altium/PCB1.PcbDoc), [`hardware/README.md`](./hardware/README.md) |
| [`analysis/`](./analysis/) | Tektronix WFM#003 binary parser & dual-ended MATLAB scripts | [`read_wfm_data.m`](./analysis/read_wfm_data.m), [`na.m`](./analysis/na.m), [`non.m`](./analysis/non.m), [`analysis/README.md`](./analysis/README.md) |
| [`docs/`](./docs/) | System architecture, physics derivations, & calibration protocol | [`architecture.md`](./docs/architecture.md), [`physics_modeling.md`](./docs/physics_modeling.md), [`calibration_protocol.md`](./docs/calibration_protocol.md) |

---

## License

This project is released under the [MIT License](./LICENSE).
