minibot-festo-brdg
==================
A bridge to operate the Festino Robot from Pumasimbot as if it was the Minibot.

## Aim and scope

The minibot is a small robot for educational purposes that can follow lines and detect light sources while avoiding obstacles.
Students learn to code robot behaviors for the minibot using the Pumasimbot simulator that interfaces to the Minibot via TCP sockets.

This bridge allows Pumasimbot to connect to and control the robot Festino that runs on ROS2. The bridge translates socket-level commands to ROS messages. The following interfaces are supported:
- `mv distance angle` maps to `/base/cmd_vel` (Twist) and returns the relative movement (dx, dy, dθ) from `/base/odom` (Odom)
- `rsd` (read distance sensor) maps from `scan` (LaserScan) and returns exactly 12 tuples (θ, r).
- `rsa` (read all sensors) only reports valid data for the distance sensors; the rest return -1 (invalid).
- `pwm` (get PWM values) always return zeroes for all wheels
- `spd` (get speed values) always return zeroes for all wheels
- `rsb` (read battery sensor) Is currently unimplemented.

**Note:** The minibot has an array of 12 infrared distance sensor positioned at 30° each. Thus, the LIDAR readings are mapped to those sensors by grouping close neighbors and reporting the minimum valid value within range (`min(x)` and not `avg(x)`)

The following interfaces are unsupported ad won't be implemented.
- `pwm l r f b`  (set PWM values)
- `spd l r f b`  (set speed values)
- `rsl` (read light sensor)
- `rsf` (read floor sensor)


## How to use:
1. Clone this repository. Can be done in the same computer running Pumasimbot or in the Festino.
2. Source ROS2 (locally if in Festino, full sourcing otherwise)
3. Build the package
4. Launch the node
5. Launch Pumasimbot and connect to the Festino IP address and the configured port (default 9000)
6. Enjoy behaviors malfunctioning because the Festino has no light sensor turret!
