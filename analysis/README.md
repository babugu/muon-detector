# Signal Processing & Data Analysis (`analysis/`)

## 1. Overview

This folder contains the self-authored MATLAB pipeline used to parse **86 raw Tektronix `.wfm` files (`5.17 GB`, `~60.2 MB` each)** captured on a Tektronix MSO54 oscilloscope (`500 MHz`, `6.25 GS/s`, `FastFrame` mode) and evaluate dual-ended SiPM pulse integrals across calibration sources and cosmic-ray background runs.

> **Storage Note**: Raw `.wfm` binary files (`5.17 GB`) are excluded from Git via `.gitignore`. All `.m` scripts preserve 100% of their original executable logic with added bilingual documentation headers.

---

## 2. Script Inventory

| Script | Purpose | Target Dataset Prefix |
|---|---|---|
| [`read_wfm_data.m`](./read_wfm_data.m) | **188-line Tektronix WFM#003 binary parser** (endianness/version check, explicit/implicit axis scales, FastFrame loop, DC baseline subtraction) | All `*.wfm` |
| [`na.m`](./na.m) | Na-22 (`511 keV` positron annihilation) dual-ended geometric-mean histogram (`BinWidth = 0.5`) | `na5`, `na15`, `na25` |
| [`amm.m`](./amm.m) | Am-241 (`59.5 keV` γ / α) dual-ended geometric-mean histogram (`BinWidth = 0.5`) | `amm5`, `amm15`, `amm25` |
| [`data1.m`](./data1.m) | Cs-137 (`662 keV` γ) multi-position geometric-mean histogram (`BinWidth = 0.1`) | `csm5`, `csm10`, `csm15` |
| [`non.m`](./non.m) | No-source trigger threshold sweep (`5, 10, 15, 25, 40, 50, 60, 70, 80 mV`) | `non5` – `non80` |
| [`nox.m`](./nox.m) | Second no-source trigger threshold sweep (`5–80 mV`) | `nox5` – `nox80` |

---

## 3. Tektronix `:WFM#003` Binary Structure (`read_wfm_data.m`)

`read_wfm_data.m` directly decodes the Tektronix WFM#003 binary specification without relying on external instrument toolboxes:

| Byte Offset | Section | Key Fields Extracted |
|---|---|---|
| `0 – 78` | Waveform Static File Info | `ByteOrder`, `VersionNum` (`:WFM#003` assertion), `NumBytesPerPoint` (`1` = `int8`, `2` = `int16`), `N` (`pulse_num = N + 1` FastFrame frames) |
| `78 – 168` | WFM Header | `SetType`, `WfmCnt`, `DataType` |
| `168 – 488` | Explicit Dimension 1/2 (Vertical) | `DimScale`, `DimOffset`, `Units`, `DimResolution` |
| `488 – 760` | Implicit Dimension 1/2 (Horizontal) | `DimScale`, `DimOffset` → constructs `time_osc` in `ns` and `sampling_rate` in `Hz` |
| `760+` | TimeBase + Curve Info + FastFrame | `DataStartOffset`, `PostchargeStartOffset`, `EndOfCurveBufferOffset`, `internum` frame-gap (distinguishes `osc_type == 1` DPOx `16 B` vs. `osc_type == 2` MSOx `internum`) |
| Curve Buffer | Per-Pulse ADC Samples | Reads `int8`/`int16` array, scales via `DimOffset + DimScale * ADC`, subtracts DC baseline (`mean(voltage(1:baseline_num))`, default `500` samples) |

---

## 4. Dual-Ended Geometric-Mean Principle

For a `400 mm` plastic scintillator bar with optical attenuation length $\lambda$, light emitted at position $x \in [0, L]$ arrives at the two end-mounted SiPMs with integrated charges:

$$Q_1 \propto E_{\text{dep}} \, e^{-x/\lambda}, \qquad Q_2 \propto E_{\text{dep}} \, e^{-(L-x)/\lambda}$$

Computing the **geometric mean** across both channels cancels the position-dependent exponential attenuation:

$$Q_{\text{geom}} = \sqrt{|Q_1 \cdot Q_2|} \propto E_{\text{dep}} \, e^{-L/(2\lambda)}$$

In `na.m`, `amm.m`, `data1.m`, `non.m`, and `nox.m`, this is implemented directly as:
```matlab
v11 = sum(voltage_osc11, 2) .* sum(voltage_osc12, 2);
v12 = abs(v11 .^ 0.5);
histogram(v12, 'BinWidth', 0.5);
```

---

## 5. Experimental Dataset Naming Convention (86 Files / 5.17 GB)

| Prefix | Source / Condition | Distance / Threshold Parameter | Channels |
|---|---|---|---|
| `na5`, `na15`, `na25` | **Na-22** (`511 keV` γ) | `5 / 15 / 25 mm` | `_ch1.wfm`, `_ch2.wfm` |
| `csl5/15/25`, `csm5/10/15/25` | **Cs-137** (`662 keV` γ) | `5 / 10 / 15 / 25 mm` | `_ch1.wfm`, `_ch2.wfm` |
| `amm5`, `amm15`, `amm25` | **Am-241** (`59.5 keV` γ / α) | `5 / 15 / 25 mm` | `_ch1.wfm`, `_ch2.wfm` |
| `non5` – `non80`, `nox5` – `nox80` | **No-Source** (Cosmic Muon + γ Background) | Trigger threshold `5–80 mV` | `_ch1.wfm`, `_ch2.wfm` |

---

## 6. Archived Geant4 ROOT Histograms (`analysis/figures/geant4_root/`)

*(Note: Original ROOT `.gif` exports have unlabeled axes spanning `1–8 MeV`, `Entries = 50,000`, `Eabs` in the EJ-200 simulation.)*

| File | Simulation Condition | Mean (MeV) | Std Dev (MeV) |
|---|---|---|---|
| [`geant4_edep_natural_angle_natural_ene.gif`](./figures/geant4_root/geant4_edep_natural_angle_natural_ene.gif) | Natural muon spectrum + natural zenith angle | `4.925` | `1.267` |
| [`geant4_edep_vertical_natural_ene.gif`](./figures/geant4_root/geant4_edep_vertical_natural_ene.gif) | Vertical incidence + natural muon spectrum | `4.689` | `0.8149` |
| [`geant4_edep_vertical_mono_3gev.gif`](./figures/geant4_root/geant4_edep_vertical_mono_3gev.gif) | Vertical incidence + monoenergetic `3 GeV` | `4.680` | `0.8052` |
