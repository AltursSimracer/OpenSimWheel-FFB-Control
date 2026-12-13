# Changelog — OpenSimWheel FFB Control

## - 2026-12-13
### Added / Novità
- **Native C++20 & Dear ImGui Motorsport UI:** Zero-dependency lightweight Linux control panel (`< 5ms` sysfs device scan + automatic USB hot-plug detection).
- **Direct Drive & Steering Wheel FFB Controls:** Real-time `FF_GAIN`, `Autocenter` slider + dedicated **`AUTO: ON/OFF`** & **`CENTRA`** buttons, `180°–1440°` rotation range (`sysfs` + `hid-universal-pidff`), and passive `Damper` / `Friction` / `Spring` filters.
- **Safe Built-in FFB Tests:** Center Spring, 22Hz Curb Rumble, Lateral Bump, and instant **`STOP`** button.
- **Full 96-Button, Joystick & Encoder Live Monitor:** Real-time steering degree gauge, Clutch/Brake/Throttle bars, `BTN_MISC` (`0x100..0x11F`), `BTN_JOYSTICK`, `BTN_TRIGGER_HAPPY` (`0x2c8..0x2d7`), 4-way Joystick (`ABS_HAT0X/Y`), and relative rotary encoders (`EV_REL`).
- **Universal `udev` Rules, Desktop Installer & AppImage CI:** Includes `scripts/99-opensimwheel.rules`, `scripts/98-pxn-vd10-pidff.rules`, custom OSW vector icons, `installer.sh`, and GitHub Actions workflow for universal Linux `x86_64.AppImage` builds.
