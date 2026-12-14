# OpenSimWheel FFB Control v1.2.0 — Release Notes

## What's New in v1.2.0
- **Virtual Calibrated Pedals (`uinput` — `OSW Virtual Calibrated Pedals`):** Apply real-time **Min/Max Deadzones**, **Gamma Response Curves**, and **Axis Inversion** directly inside Linux sim-racing games (LMU, ACC, AC, rF2, AMS2, RRRE) via `/dev/uinput` (`0660 + TAG+=uaccess`).
- **Live Kernel PIDFF Diagnostics & Support Report:** Real-time detection of `hid-universal-pidff` kernel module status, polling rate (`Hz`), device FFB capabilities, and 1-click **Copy Report** to clipboard.
- **Autostart & Background Mode (`--minimized`):** Launch minimized at Linux login (`~/.config/autostart`) to automatically apply your rotation range and preferred FFB profile.
