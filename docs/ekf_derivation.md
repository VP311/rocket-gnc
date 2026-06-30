# EKF derivation

> Working doc. Filled out during Week 2 as I read Labbe Ch. 7–11 and re-derive the sim's dynamics on paper.

## State vector

TODO. Initial intent: position (3), velocity (3), attitude quaternion (4), gyro bias (3), accel bias (3) = **16 states**. Possibly start simpler (pos + vel + attitude = 10 states) for the first working filter, then add bias estimation.

## Process model

TODO. Derived from the Python sim's `sim/dynamics.py`:
- Gravity in world frame
- Thrust in body frame, rotated by attitude quaternion
- Aero drag from atmosphere model
- Quaternion integration via small-angle approximation

## Measurement model

TODO. Simulated sensors:
- IMU: body-frame accel + gyro, with bias drift and white noise
- GPS: world-frame position, low rate, high noise
- Barometer: altitude scalar, atmospheric-condition-dependent

## Process noise Q

TODO. Rationale for each block.

## Measurement noise R

TODO. From assumed sensor specs.

## Linearization (Jacobians)

TODO. Process Jacobian F = ∂f/∂x and measurement Jacobian H = ∂h/∂x.

## Numerical stability

TODO. Joseph form for covariance update; Cholesky check for PSD.

## Validation tests

TODO. Each unit test in `tests/test_ekf.c` links to a section here.
