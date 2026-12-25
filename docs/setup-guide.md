# Step-by-step guide

## 1. GitHub
1. Sign up at https://github.com and verify your email.
2. Click **+** (top right) > **New repository**. Name it `self-balancing-robot`, choose **Public**, tick **Add a README**, then **Create repository**.
3. Install GitHub Desktop from https://desktop.github.com and sign in.
4. **File > Clone repository**, pick your repo, note the local folder, click **Clone**.
5. Unzip this starter and copy its *contents* into that folder, replacing README.md. Turn on hidden files so `.gitignore` is copied too.
6. In GitHub Desktop, type the summary `Add starter files`, click **Commit to main**, then **Push origin**.
7. Refresh the repo page to check the files are there.

Repeat step 6 after each piece of progress. Never commit Wi-Fi passwords.

## 2. Simulation
1. Install Python 3 from https://python.org (on Windows, tick **Add to PATH**).
2. In a terminal: `pip install numpy matplotlib`
3. In the repo folder: `python simulation/balance_sim.py`
4. Change the gains, rerun, and note what happens. Try Kp = 5, then Kd = 0.
5. Commit the plot.

## 3. Arduino IDE and ESP32-S3
1. Install the Arduino IDE from https://www.arduino.cc/en/software
2. Open **Boards Manager**, search `esp32`, install the package by Espressif Systems.
3. Plug in the board with a data USB cable.
4. Select **ESP32S3 Dev Module** and the port.
5. Open `firmware/blink/blink.ino`, upload, and open Serial Monitor at 115200.
6. If nothing prints, try **Tools > USB CDC On Boot > Enabled** (native USB port). If upload fails, hold BOOT, tap RESET, release BOOT.

## 4. CAD
1. Install OpenSCAD (https://openscad.org), or recreate the deck in your usual CAD tool.
2. Open `hardware/deck.scad`. Change the sizes, press F6, then export STL.
3. Print one deck as a test. Wait for the parts before designing motor mounts.

## 5. When the sensor arrives
Wire only the MPU6050, upload `firmware/tilt_test`, and tilt it by hand. The angle should be near 0 when level and follow your movement.
