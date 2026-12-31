# Experimental Characterization & Calibration Protocol (`docs/calibration_protocol.md`)

> **Important Disclosure on Energy Units**: As documented in Thesis Section 4.2.2, formal **energy calibration** (converting channel numbers to absolute MeV via monoenergetic/Compton-edge fitting) was **not completed** in this single-unit study. All experimental spectra use uncalibrated **energy channel units** derived from the dual-ended pulse-integral geometric mean $\sqrt{|Q_1 \cdot Q_2|}$.

---

## 1. Multi-Source & Background Characterization Matrix

Testing was conducted with the dual-ended `20 × 50 × 400 mm³` EJ-200 + MicroFJ-40035-TSV detector biased at **`30 V`** (`KORAD KA6003P`), connected to a **Tektronix MSO54** (`500 MHz`, `6.25 GS/s`, `50 Ω` input):

| Test Series | Source / Condition | Distances / Thresholds | Purpose |
|---|---|---|---|
| **Na-22** (`na5/15/25`) | `511 keV` positron annihilation γ | `5, 15, 25 mm` | Verify dual-ended response & distance-attenuation stability |
| **Cs-137** (`csl*`, `csm*`) | `662 keV` γ (`1.79 × 10⁵ Bq` planar) | `5, 10, 15, 25 mm` | Measure γ detection efficiency & geometric-mean distribution |
| **Am-241** (`amm5/15/25`) | `59.5 keV` γ / α | `5, 15, 25 mm` | Low-energy γ sensitivity & noise-floor check |
| **No-Source** (`non*`, `nox*`) | Ambient γ + cosmic-ray muons | `5, 10, 15, 20, 25, 40, 50, 60, 70, 80 mV` | Trigger-threshold sweep to separate ambient γ background from MIP muons |

---

## 2. Quantitative Efficiency Calculations

### A. Cs-137 Gamma Response Measurement *(Efficiency Percentage Withdrawn Pending Reconciliation)*
- **Recorded Parameters**: Planar source activity listed as $1.79 \times 10^5\text{ Bq}$ placed flat on the scintillator, with an approximate half-space traversing rate of $\sim 1.13 \times 10^5\text{ particles/s}$; `20,000` triggered events were recorded in **`3.28 s`**.
- **Audit Note (Arithmetic Discrepancy)**: Using the recorded traversing rate gives $\frac{20000}{1.13 \times 10^5 \times 3.28} \approx 5.40\%$, whereas the original thesis summary stated **`3.4%`** (which numerically matches $\frac{20000}{1.79 \times 10^5 \times 3.28} \approx 3.41\%$ using total source activity as the denominator). Because source decay rate, geometric acceptance, and detector traversing rate are physically distinct denominators, **no Cs-137 γ efficiency percentage is claimed here** until the original geometric derivation and background/dead-time conditions are verified.

### B. Cosmic-Ray Muon Veto Threshold & Apparent Detection Efficiency (`~40.8%` / `40%`)
- **Signal Separation**: Referencing Tkaczyk et al. (20 mm EJ-200 MIP peak at `4.4 MeV`, valley veto at `3.1 MeV`), the uncalibrated geometric-mean spectrum showed a valley separating ambient γ background from cosmic-ray muons at **`17` energy channels**.
- **Hardware Trigger**: At `30 V` bias, pulses exceeding `17` energy channels consistently exhibited peak amplitudes `> 30 mV`, so the MSO54 rising-edge trigger was set to **`25 mV`** to reject low-amplitude background.
- **Sea-Level Flux Reference**: Standard sea-level muon flux $\approx 10{,}000\text{ m}^{-2}\text{ min}^{-1}$. Across the `200 cm²` (`50 mm × 400 mm`) horizontal top area, expected incident rate is $\Phi \approx 200\text{ muons/min}$.
- **Outdoor Measurement**: `5,000` muon events acquired in **`3,676.2 s`** (`61.27 min`), yielding an **apparent efficiency estimate**:

$$\varepsilon_{\mu,\text{app}} = \frac{5000}{200 \times (3676.2 / 60)} \approx \mathbf{40.8\%} \quad (\text{reported as }\mathbf{40\%}\text{ in thesis abstract})$$

- **Estimation Caveat**: Background subtraction, angular acceptance correction, and oscilloscope dead-time losses are **not quantified** in this calculation; therefore this figure should be interpreted as an apparent reference-flux ratio rather than an intrinsic detector efficiency.
