# Mosh

---

![Mosh render](https://cdn.hackclub.com/01a24ca1-c2d0-77e5-aae5-2b7e9dd501db/Screenshot%202026-12-06%20234252.png)

Mosh is a custom low cost quadcopter built with affordable 720 Brushed motors, non-speciality Flight controller and cheap and easy to replace frame. It was designed to be a small WHOOP drone with cheap parts to be used as a handwarmer for how drones are made an work. I personally learnt a lot during designing and firmware. Due to it's small size it will be a painless-to-break device with high sensitivity to poor tuning, hence a learning machine. Not to mind In pure physical it still can perform quite good as a practice FPV drone with a stable self balancing due to a bottom placed battery. 

> ## Why I made this?
> Well I had been interested in aerospace for quite a while, and I was planning to build a high performance VTOL Drone , but knowing I'll need experience, I took a project that's gonna teach me a lot while still being relative cheap to replace damaged hardware. The designing process did teach me a lot about how these flying devices work internally and how different sensors work together, tho I still have a lot more to learn.

## Specs:

- Weight: 45-55 grams (Depends upon the configuration)
- Cost: ~~$100~~ $45 (Including multiple batteries)
- Flight time: 10-15 minutes (Depends upon configuration){To be tested with hardware}
- Range: 50-70+ meters (Outdoors Line-of-sight)
- Max safe Takeoff load: 70-75 grams {To be tested with hardware}

> Battery capacity: 480 mAh

---

## Scale:
<!--Photos will be available components are bought and assmebled-->
![Mosh alongside a pen]()
![IRL_IMG_1]()
![IRL_IMG_2]()
![IRL_IMG_3]()

---

## How easy is it to build?

The project uses simple Ice cream sticks for its body cut with grooves fit into one another, bound by a combination of standard quick drying glue and Zip ties. The light parts ensure least damage even if you crash it, Additionally the frame is designed to easily survive normal flight loads but break in the torsional loads of a crash to save other parts. The base version doesn't include a camera, but it can easily be added.

## Biggest advantage?

Configurability, The drone is designed around the specific parts I'm using, but due to the material of frame being used and the method of attachment, It can easily support being configured to be even smaller, bigger or have different parts with unique dimensions without facing the problem that conventional Plastic frames do. Even custom parts may easily be added.

---

## Schematics:
![Schematics.svg](https://cdn.hackclub.com/01a250cd-d283-787a-b9df-79624ad20166/Schematic.svg)

---

## Firmware Overview:

Instead of relying on General purpose libraries, Mosh uses a **custom register-level I2C driver (`Imu.h` / `Imu.cpp`)** and modular control loop built in PlatformIO:
* **Multi-Rate Scheduler:** Runs the IMU read, digital low-pass/EMA filtering, 3-axis PID controller (`PID.h` / `PID.cpp`), and X-quad motor mixer at a locked **500 Hz** loop while polling the BMP280 barometer independently at **50 Hz**.
* **Current Status:** Stage 1 flight controller firmware compiles cleanly (`0 errors`). Axis-sign verification, PID gain tuning, and ESP-NOW wireless control will be completed once physical components arrive.

## BOM and Parts:
Full sourcing links and pricing are available in [`BOM.csv`](./BOM.csv).
An seeedStudio ESP32S3 works as the FC while MPU6500 and BMP280 act as the sensors. 4x 720 brushed motors use Gemfan 40mm propellers powered by a BetaFPV LAVA II 1S Battery and using AO3400 mosfets, 1N5819 1W Diodes & combination of resistors and capacitors to control the electric flow.

