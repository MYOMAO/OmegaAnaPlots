# OmegaAnaPlots

**OmegaAnaPlots** is an analysis repository for CLAS12 Run Group A (RG-A) exclusive ω(782) electroproduction using 12 GeV electron-proton data.

It currently provides the downstream plotting and extraction machinery needed to finalize:

- Preliminary ω(782) signal raw yields
- Preliminary beam-spin asymmetries (BSA)

These tools operate on the final skimmed ntuple and support collaboration-internal diagnostics, physics-quality checks, and early-stage publication plots.

---

## Current Capabilities

### Raw ω(782) Yield Extraction

- Multi-dimensional binning in:
  - \(Q^2\)
  - \(W\)
  - \(\cos\theta^*\)
  - \(\phi\)

- Invariant-mass signal extraction
- Background modeling and subtraction
- Yield statistics and uncertainty propagation

---

### Beam Spin Asymmetry (BSA) Machinery

- Helicity-dependent yield separation
- Asymmetry calculation per kinematic bin
- Statistical error propagation
- Plotting utilities for BSA versus:
  - \(\phi\)
  - \(\cos\theta^*\)
  - Other relevant kinematic variables

These components form the final stage of the ω(782) analysis workflow.

---

## Repository Structure (Current)
