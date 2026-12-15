# OpenSimWheel FFB Control v1.2.1

<p align="center">
  <img src="assets/osw_ffb_icon.svg" width="128" alt="OpenSimWheel FFB Control Logo"/>
</p>


[![Ko-fi](https://shields.io)](https://ko-fi.com) [![PayPal](https://shields.io)](https://paypal.me)

**OpenSimWheel FFB Control** is a modern, ultra-lightweight native **C++20 & Dear ImGui** Force Feedback and Direct Drive Wheel Control Panel for **Linux** (Arch, Debian, Fedora, Ubuntu, Mint, SteamOS).

Built directly on top of standard Linux kernel interfaces (`evdev`, `FF_GAIN`, `FF_AUTOCENTER`, `FF_SPRING`, `FF_DAMPER`, `FF_FRICTION`, `FF_PERIODIC`, and `hid-universal-pidff` `sysfs` range), it delivers instant hardware control and zero-latency live telemetry of your wheel, pedals, rotary encoders, hat switches, and button boxes — with zero Python/GTK overhead.

---

## Key Features / Caratteristiche Principali

- **Universal Linux Wheel & Direct Drive Support:** Works out-of-the-box with **PXN (VD10, GT-ONE)**, **Moza**, **Simagic**, **Cammus**, **Logitech (G29, G920, G923, G Pro)**, **Thrustmaster**, and **Fanatec** via `evdev` and `hid-universal-pidff`.
- **Rotation Angle & Quick Presets (`180° – 1440°`):** Real-time slider plus 1-click motorsport presets (`270°`, `360°`, `540°`, `720°`, `900°`, `1080°`).
- **Force Feedback & Dedicated Autocenter Controls:** Instant `FF_GAIN` slider (`0–100%`), `Autocenter` slider, plus dedicated **`AUTO: ON/OFF`** toggle and **`CENTRA`** instant wheel-centering button.
- **Direct Drive Passive Filters:** Real-time hardware `Damper`, `Friction`, and `Spring` conditioning effects.
- **Safe Built-in FFB Hardware Tests:** Test Center Spring, 22Hz Curb Rumble, and Lateral Bump directly from the UI with an immediate **`STOP`** safety button.
- **Live Wheel, Pedals & 96-Button / Encoder / Joystick Monitor:** Real-time steering angle gauge, Clutch / Brake / Throttle bars, 96-button live matrix (`BTN_MISC`, `BTN_JOYSTICK`, `BTN_TRIGGER_HAPPY`), 4-way Joystick (`ABS_HAT0X/Y`), and relative rotary encoder (`EV_REL`) tracking (fully tested with **PXN VD10**, **Thrustmaster Sim Pedals**, and **PXN-CB1**).
- **Simulator Profiles & Hot-Plug USB:** Save and load per-simulator `.ini` profiles (`GT3_540`, `F1_360`, `Rally_900`) and automatic USB device hot-plug detection.

---

## Download & Installation (Zero-Compilation Linux AppImage & Installer)

1. **Universal AppImage (Arch, Debian, Fedora, Ubuntu, Mint, SteamOS):**
   Download **`OpenSimWheel-FFB-Control-x86_64.AppImage`** from [**GitHub Releases**](https://github.com), make it executable (`chmod +x`), and double-click.
2. **Desktop & Menu Integration + Automatic `udev` Rules:**
   Double-click **`Installa_FFB_Control.desktop`** (or run `./installer.sh` in terminal) to install the app icon and configure universal `udev` permissions for wheels, pedals, and button boxes.

---

## Credits & Community Acknowledgements

**OpenSimWheel FFB Control** is written from scratch in C++20 + Dear ImGui as a modern companion tool for Linux simracers, and gratefully acknowledges the open-source projects that made Linux sim-racing possible:
- **Tomasz Pakuła** & **Oleg Makarenko (`JacKeTUs`)** — authors and maintainers of [`hid-universal-pidff`](https://github.com) and [`linux-steering-wheels`](https://github.com), which brought modern Direct Drive wheel support to the mainline Linux kernel.
- **Bernat Arlandis** — creator of [`Oversteer`](https://github.com), the pioneering Linux steering wheel manager that inspired Linux simracers for years.

---

## Support the Project / Supporta il Progetto

**OpenSimWheel FFB Control** is completely free and open source (**GPL-3.0-or-later**). If this tool helps you enjoy sim-racing on Linux and you'd like to buy me a coffee to support ongoing development, any contribution is welcome!

**OpenSimWheel FFB Control** è completamente gratuito e open source (**GPL-3.0-or-later**). Se questo programma ti è utile per guidare su Linux e vuoi offrirmi un caffè per supportare lo sviluppo, qualsiasi contributo è benvenuto!

[![Ko-fi](https://img.shields.io/badge/Support%20on-Ko--fi-FF5E5B?style=for-the-badge&logo=ko-fi&logoColor=white)](https://ko-fi.com/alturs)
[![PayPal](https://img.shields.io/badge/Donate-PayPal-00457C?style=for-the-badge&logo=paypal&logoColor=white)](https://www.paypal.me/Alturs329)

---

## The Story Behind This Project (5 Languages)

- 🇬🇧 **English:** Hi! I'm a 56-year-old simracer who loves PC and console gaming, especially sim-racing. After creating **OpenSimWheel Hub** to bring native telemetry and custom dashboards to Linux without the headache of Wine, I wanted a fast, native C++20 control panel to manage Force Feedback, rotation range, Direct Drive filters, pedals, and button boxes on modern Linux kernels (`hid-universal-pidff`). I currently race with a **PXN VD10** wheelbase, **GT-ONE** wheel, **Thrustmaster Sim Pedals**, and **PXN-CB1** button box — and I'm sharing this tool with the Linux sim-racing community!
- 🇮🇹 **Italiano:** Ciao! Sono un simracer di circa 56 anni e amo i giochi su PC e console, in particolare il simracing. Dopo aver creato **OpenSimWheel Hub** per portare telemetria e dashboard native su Linux senza il mal di testa di Wine, volevo un pannello nativo in C++20 veloce e leggero per gestire Force Feedback, angolo di rotazione, filtri Direct Drive, pedali e button box sui kernel Linux moderni (`hid-universal-pidff`). Oggi corro con una base **PXN VD10**, volante **GT-ONE**, pedali **Thrustmaster Sim Pedals** e button box **PXN-CB1** — e condivido questo strumento con tutta la community simracing Linux!
- 🇩🇪 **Deutsch:** Hallo! Ich bin ein Simracer Mitte 50 und liebe PC- und Konsolenspiele – vor allem Simracing. Nach **OpenSimWheel Hub** für native Telemetrie unter Linux wollte ich ein schnelles, natives C++20-Kontrollzentrum für Force Feedback, Lenkwinkel, Direct-Drive-Filter, Pedale und Button-Boxen unter modernen Linux-Kerneln (`hid-universal-pidff`). Heute fahre ich mit einer **PXN VD10** Wheelbase, **GT-ONE** Lenkrad, **Thrustmaster Sim Pedals** und **PXN-CB1** Button-Box – und teile dieses Tool gerne mit der Linux-Simracing-Community!
- 🇪🇸 **Español:** ¡Hola! Soy un simracer de unos 56 años y me encantan los videojuegos de PC y consola, especialmente el simracing. Tras crear **OpenSimWheel Hub** para tener telemetría nativa en Linux sin dolores de cabeza, quise crear un panel nativo en C++20 rápido y ligero para gestionar Force Feedback, ángulo de giro, filtros Direct Drive, pedales y botoneras en los kernels Linux modernos (`hid-universal-pidff`). Hoy corro con una base **PXN VD10**, volante **GT-ONE**, pedales **Thrustmaster Sim Pedals** y botonera **PXN-CB1** — ¡y comparto esta herramienta con toda la comunidad Linux!
- 🇫🇷 **Français:** Salut ! Je suis un simracer d'environ 56 ans et j'adore les jeux sur PC et console, en particulier le simracing. Après avoir créé **OpenSimWheel Hub** pour la télémétrie native sous Linux sans prise de tête, j'ai voulu un panneau natif C++20 rapide et léger pour gérer le Force Feedback, l'angle de rotation, les filtres Direct Drive, les pédales et les boîtes à boutons sur les noyaux Linux modernes (`hid-universal-pidff`). Aujourd'hui, je roule avec une base **PXN VD10**, un volant **GT-ONE**, un pédalier **Thrustmaster Sim Pedals** et une boîte à boutons **PXN-CB1** — et je partage cet outil avec toute la communauté Linux !
