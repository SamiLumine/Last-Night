# 🎮 MyGame

Small C++ personal project using **Raylib** and **CMake**, compatible with Windows and Linux.

---

## ⚙️ Prerequisites

- CMake ≥ 3.16
- C++ compiler (C++17 support)
- Git

---

## 📦 Installing Raylib

### 🐧 Linux

**Ubuntu / Debian**
```bash
sudo apt update
sudo apt install libraylib-dev
```

**Arch Linux**
```bash
sudo pacman -S raylib
```

### 🪟 Windows — via vcpkg (recommended)

**1. Install vcpkg**
```bash
git clone https://github.com/microsoft/vcpkg
cd vcpkg
.\bootstrap-vcpkg.bat
```

**2. Install Raylib**
```bash
.\vcpkg install raylib
```

---

## 🚀 Building the Project

### 🐧 Linux

```bash
cmake -S . -B build
cmake --build build
./build/MyGame
```

### 🪟 Windows

```bash
cmake -S . -B build ^
  -DCMAKE_TOOLCHAIN_FILE=C:/path/to/vcpkg/scripts/buildsystems/vcpkg.cmake

cmake --build build --config Debug
```

**Run the game:**

- Debug: `./build/Debug/MyGame.exe`
- Release: `./build/Release/MyGame.exe`

---

## 🧠 Important Notes

- **Windows (MSVC)** → binaries in `build/Debug` and `build/Release`
- **Linux** → binary in `build/`
- Assets are copied automatically after compilation for Windows in `Debug` directory.

---

## 🎯 Quick Commands

### 🐧 Linux
```bash
cmake -S . -B build && cmake --build build && ./build/MyGame
```

### 🪟 Windows
```bash
cmake -S . -B build -DCMAKE_TOOLCHAIN_FILE=C:/path/to/vcpkg/scripts/buildsystems/vcpkg.cmake
cmake --build build --config Debug
./build/Debug/MyGame.exe
```

---

## 🛠️ Clean Build

```bash
rm -rf build
```

---

## 💡 Dependencies

- [Raylib](https://www.raylib.com/)
- [CMake](https://cmake.org/)
- C++17
