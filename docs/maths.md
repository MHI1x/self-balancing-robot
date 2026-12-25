# Maths

## Model
Point mass at height $l$ above the axle. $\theta$ is lean from vertical, $a$ is wheel acceleration towards positive lean. This ignores wheel and body inertia, friction and motor limits.

$$\ddot{\theta} = \frac{g}{l}\sin\theta - \frac{a}{l}\cos\theta$$

For small angles:

$$\ddot{\theta} \approx \frac{g\theta - a}{l}$$

With no control ($a = 0$) the lean grows exponentially, so upright is unstable.

## PD control
$$a = K_p\theta + K_d\dot{\theta}$$

$$\ddot{\theta} + \frac{K_d}{l}\dot{\theta} + \frac{K_p - g}{l}\theta = 0$$

Stable when $K_p > g$ and $K_d > 0$. These gains are for the model, not the PWM gains in code. This controller does not control wheel position or speed, so the robot can drift.

## Complementary filter
$$\theta = \alpha(\theta_{prev} + \omega\Delta t) + (1-\alpha)\theta_{acc}$$

The gyro is smooth but drifts. The accelerometer is noisy but does not drift. Start with $\alpha = 0.98$.
