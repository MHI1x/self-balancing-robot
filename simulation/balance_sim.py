import numpy as np
import matplotlib.pyplot as plt

g, l = 9.81, 0.10          # gravity, centre of mass height (m)
Kp, Kd = 25.0, 2.5         # try changing these
a_max = 4.0                # wheel acceleration limit (m/s^2)
dt = 0.001

t = np.arange(0, 2, dt)
theta = np.zeros_like(t)
theta[0] = np.radians(5)
omega = 0.0

for i in range(1, len(t)):
    a = np.clip(Kp * theta[i-1] + Kd * omega, -a_max, a_max)
    alpha = (g * np.sin(theta[i-1]) - a * np.cos(theta[i-1])) / l
    omega += alpha * dt
    theta[i] = theta[i-1] + omega * dt
    if abs(theta[i]) > np.radians(40):     # fallen over
        t, theta = t[:i+1], theta[:i+1]
        break

plt.plot(t, np.degrees(theta))
plt.xlabel("Time (s)")
plt.ylabel("Lean (degrees)")
plt.title(f"Kp={Kp}, Kd={Kd}")
plt.grid(True)
plt.savefig("media/simulation.png")
plt.show()
