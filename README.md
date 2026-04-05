# 🏹 Hunt the Wumpus

> A reimagining of the classic game **Hunt the Wumpus** by Gregory Yob (1973), built with C++ and the SGG graphics library.

---

## 📖 About

This project is an adaptation of the classic text-based game Hunt the Wumpus, originally created by Gregory Yob in 1973. The player navigates a cave network, hunting a dangerous creature called the Wumpus while avoiding hazards.

**References:**
- 📚 [Wikipedia – Hunt the Wumpus](https://en.wikipedia.org/wiki/Hunt_the_Wumpus)
- 🕹️ [Atari Archives – Original Source](https://www.atariarchives.org/bcc1/showpage.php?page=247)
- ⚙️ [Simple Game Graphics Library](https://cgaueb.github.io/sgg/index.html)

---

## 🎮 Controls

| Input | Action |
|-------|--------|
| **Left Click** | Move the player |
| **Right Click** | Shoot an arrow in the desired direction (if arrows available) |

---

## 🛠️ Build Environment

This project was developed and tested on **Linux Mint 22.2 "Zara"** (Ubuntu 24.04 base).

### System Specifications

| Component | Details |
|-----------|---------|
| **OS** | Linux Mint 22.2 Zara (Ubuntu 24.04 Noble) |
| **Kernel** | 6.14.0-37-generic x86_64 |
| **Compiler** | GCC 13.3.0 |
| **Desktop** | Cinnamon 6.4.8 |
| **Machine** | Lenovo IdeaPad Flex 5 14ARE05 |

### CPU
- **Model:** AMD Ryzen 7 4700U with Radeon Graphics
- **Architecture:** Zen 2, 8 cores
- **Cache:** L1: 512 KiB · L2: 4 MiB · L3: 8 MiB
- **Features:** AVX, AVX2, SSE4.1, SSE4.2, SVM

### GPU
- **Device:** AMD Renoir (Radeon RX Vega 6) — Lenovo
- **Driver:** amdgpu (kernel)
- **OpenGL:** 4.6 (compat 4.5) — Mesa 25.0.7, radeonsi
- **Vulkan:** 1.3.275
- **Display:** 1920×1080 @ 60 Hz

### Memory & Storage
- **RAM:** 16 GiB
- **Storage:** 465.76 GiB NVMe (KIOXIA EXCERIA G2 SSD)
- **Swap:** 2 GiB (file)

### Audio
- AMD Renoir Radeon HD Audio
- AMD Family 17h/19h HD Audio (Lenovo)
- **API:** ALSA · PipeWire 1.0.5 · PulseAudio 16.1 (via pipewire-pulse)

### Network
- Realtek RTL8822CE 802.11ac PCIe Wireless (Lenovo)
- **Bluetooth:** Realtek Radio (btusb 0.8)

---

## 📦 How to Build

- There is a makefile shipped with the project that is written to run on the laptop that the project was developed. In order to run on a different machine, changes must be made accordingly

---

## 📁 Project Structure

- The project has an asset folder, the SGG library files, the game files (headers and .cpp), the makefile and the project assignment (in Greek)

---

## 👥 Authors

- © 2026 Stylianos Englezos. This is a fan reimplementation of Hunt the Wumpus (Gregory Yob, 1973).

---

*Academic project for the course "Programming with C++" — 2025–26*
