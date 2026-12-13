# OpenSimWheel FFB Control v1.0.0

Native C++20 & Dear ImGui Force Feedback and Direct Drive Wheel Control Panel for Linux (`evdev`, `FF_GAIN`, `FF_AUTOCENTER`, `FF_SPRING`, `FF_DAMPER`, `FF_FRICTION`, `FF_PERIODIC`, `hid-universal-pidff` `sysfs` range).

## Build & Run
```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -j\$(nproc)
./build/osw_ffb_control
```
