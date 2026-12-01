# Cosmological & Galactic Simulation (2D N-Body)

2D N-body simulation developed in **C** with **Raylib**, featuring an interactive menu to launch a generic N-body simulation or a spiral galaxy simulation with initial placement along logarithmic arms and velocity dispersion.

> *Note: this file is an evolving documentation baseline. Physical parameters, units, and module architecture are expected to change across iterations.*

---

## Current Features

- **Interactive Main Menu (Raylib)**: choose between *N-Body* mode, *Galaxy* mode, or exiting the application.
- **Logarithmic Spiral Galaxy Initialization**:
        - Distribution of stars across $K$ spiral arms with minimum/maximum radius and angular jitter.
        - Random assignment of star masses within a defined range.
        - Computation of initial orbital velocity accounting for galactic dynamics and adding velocity dispersion (standard normal distribution $Z \sim \mathcal{N}(0, 1)$ weighted by a standard deviation $\sigma$).
- **N-Body Physics Engine**:
        - Computation of gravitational interactions with a softening term ($\epsilon$) to avoid singularities during close encounters.
        - Velocity and position updates via time integration (semi-implicit Euler scheme under active development / refinement).

---

## Physical Model and Assumptions

- **Softened Gravity ($\epsilon$)**: limits diverging accelerations during close encounters between stars or near the center.
- **Initial Velocities and Dispersion**: combines a baseline orbital component with Gaussian random variations (radial and tangential offsets controlled by $\sigma$) to prevent overly rigid clumping along the spiral arms.
- **Tuning & Balance Points in Progress**:
        - Consistency between the attractive mass used for initial velocity and the net force experienced (center + star contributions / extended profile).
        - Alignment of scales ($G$, masses, distances in pixels, time step `dt`) and long-term orbital stability.

---

## Project Architecture

*The layout below reflects the project's modular breakdown (adapt to match your exact folder/file names):*

- `menu` / rendering: Raylib window management, interactive buttons, and display.
- `initialization` (`galaxySetPositionMassVelocity`, logarithmic spiral, random sampling / normal distribution): star placement, masses, and initial velocities.
- `physics` (`galaxyGravitationalInteraction`, `galaxyUpdatePosition`, constants and time step): gravitational forces and time integration.
- `headers` (`render_include.h`, `physics_include.h`, `t_object`, `t_centerOfGalaxy`, `t_polar`, `t_button` structs): type definitions and inter-module interfaces.

---

## Mathematics and physics annex

**Logarithmic spiral function** : $$\theta(r) = \frac{1}{m}\ln(\frac{r}{a})$$

![img.png](img.png)

---
## Prerequisites and Build

### Prerequisites
- C99/C11-compatible C compiler (e.g., `gcc` or `clang`)
- **Raylib** library installed and linked (`-lraylib`)
- Standard math library (`-lm` on Linux/macOS if needed)

### Build (Example)
Adapt the paths to your folder structure:

```bash
gcc -Wall -Wextra -std=c11 src/*.c -Iinclude -lraylib -lm -o simulation