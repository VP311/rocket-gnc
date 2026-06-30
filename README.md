# rocket-gnc

C-based flight software stack — Extended Kalman Filter for state estimation, PID controller for closed-loop ascent — running against a Python rocket simulator over UDP.

## The story

This project answers a failed RL experiment.

I trained a PPO agent to fly a 6DOF rocket simulator to 100km. The best run hit 20% success at 100km. Subsequent runs — across ~30M training steps, 6+ iterations of reward shaping, curriculum tuning, entropy regularization, and a Codex-driven audit — all regressed to 0%. The policy collapsed into a bimodal velocity distribution and got stuck in a local optimum that no amount of hyperparameter tuning could escape.

The empirical lesson — deep RL is brittle in ways that matter for safety-critical control — led to the obvious question: *how do real rockets actually do this?*

The answer is classical: state estimation + closed-loop control with provable convergence properties.

This repo is that classical stack, in C, running against the same simulator the PPO agent failed in.

## Architecture

```
+---------------+      noisy sensor packets       +-----------+
|  Python sim   | ------- UDP telemetry --------> |  C binary |
| (6DOF model)  |                                 |           |
|               | <------ UDP commands ---------- |  EKF -> PID
+---------------+                                 +-----------+
```

The Python sim publishes truth state corrupted with realistic sensor noise (IMU bias drift, GPS jitter, barometer noise) over UDP. The C binary runs an Extended Kalman Filter against those measurements to estimate true state, feeds the estimate to a PID controller, and publishes throttle + gimbal commands back to the sim.

## Roadmap

- **Week 0** — Repo skeleton, CMake build, ASan/UBSan, hello-world UDP loop
- **Week 1** — Tiny matrix library (vec/mat ops, 3x3 inverse, Cholesky), unit tests
- **Week 2** — EKF skeleton, tested against synthetic noise-free truth
- **Week 3** — HIL: UDP protocol, EKF tracking the Python sim with noise
- **Week 4** — PID controller, closed loop, stable ascent
- **Week 5** — Comparison study: 100 trajectories PPO vs 100 EKF+PID across noise levels

## Build

```sh
cmake -B build -G Ninja
cmake --build build
ctest --test-dir build --output-on-failure
```

Sanitizers (ASan + UBSan) are on by default in Debug builds.

## Why C

This project deliberately uses C11, not C++.

- Forces explicit reasoning about memory layout, pointers, and lifetimes — what flight-software recruiters probe for
- Matches the conventions of real flight code: static allocation, no `malloc` in hot paths, no exceptions, no RTTI
- The scope (~3K LOC target) doesn't justify C++'s organizational machinery
- Compiles instantly; error messages are tractable for a language learner

## Layout

```
include/    public headers (linalg, ekf, pid, proto, log)
src/        implementation + main runner
tests/      unit and integration tests
docs/       EKF derivation, tuning log, comparison study
tools/      Python post-processing scripts
scripts/    HIL run + study run helpers
```

## License

MIT.
