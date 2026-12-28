# imgui-cpp-starter

Base project in C++ prepared to be used as starting point to build Dear Imgui applications!

It provides a complete setup using **CMake** (as build system generator) and **Ninja** (as build system), supports multiple platforms and ImGui backends, and includes ready-to-use integration with **VSCode**.

## Key Features

- **CMake + Ninja** build workflow.
- **CMakePresets** for Linux, Windows, and cross-compiling to Windows from Linux using MinGW.
- Support for the most common ImGui backends:  
  **OpenGL + SDL2** and **OpenGL + GLFW**.
- Fully prepared for **VSCode** (build, run, debug).
- Automatic dependency fetching via **CMake FetchContent**.
- Clean directory structure with isolated build folders per platform/configuration/backend.

---

## Project Structure

```text
.
├── CMakeLists.txt          # Build options, components and application target
├── src/
│   ├── core/               # Functional core (no UI dependency)
│   │   ├── application.h
│   │   ├── application.cpp
│   │   └── CMakeLists.txt  # Target: core
│   ├── project_info/       # Project name and version from CMake (target: project_info)
│   ├── ui/
│   │   ├── user_interface.h    # Interface implemented by every UI frontend
│   │   ├── imgui/              # Dear ImGui frontend (target: ui_imgui)
│   │   │   ├── imgui_user_interface.*  # Adapter: frame loop, events, drawing
│   │   │   ├── ui_main.*               # Application UI drawn with Dear ImGui
│   │   │   ├── ui_state.h              # Presentation state (theme, fonts, layout)
│   │   │   ├── backend/                # SDL / GLFW window and rendering backends
│   │   │   └── config/
│   │   └── imgui_demo/         # Official Dear ImGui demo (target: imgui_demo)
│   └── main.cpp            # Entry point and composition root
└── test/                   # Core unit tests (target: core_tests)
```

## Architecture

The functional core is fully separated from the UI, so the UI framework can be replaced without changing the application logic.

- **Core (`src/core`)**: owns the application state and exposes actions (`request_connect()`, `request_disconnect()`, `quit()`, `update()`) and state queries (`is_running()`, `status()`, ...). It does not include or know about any UI, windowing or graphics library.
- **UI frontend (`src/ui/<framework>`)**: owns the window, the event loop and the drawing. It reads the core state and calls core actions. Presentation-only data (theme, fonts, layout) stays in the frontend.
- **`src/ui/user_interface.h`**: minimal interface (`run()`) that every UI frontend implements.
- **Composition root (`src/main.cpp`)**: the only place that knows which UI frontend is used. It creates the `Application` and the frontend, and connects them.

Dependencies always point from the UI towards the core, never the other way:

```text
project_info <- core <- ui_imgui <- imguiapp
                  ^
                  └── core_tests
```

(`A <- B` means "B depends on A".) `imguiapp` also links `imgui_demo`, which is independent of the core.

## Build and Test

Full build (core, Dear ImGui UI, application and tests), using a preset:

```bash
cmake --preset linux-release-sdl
cmake --build --preset linux-release-sdl
ctest --test-dir build/linux-release/sdl --output-on-failure
```

Core-only build (no UI, no graphics libraries required):

```bash
cmake -S . -B build/core-only -DBUILD_UI=OFF -DCMAKE_BUILD_TYPE=Debug
cmake --build build/core-only
ctest --test-dir build/core-only --output-on-failure
```

Build options:

- `BUILD_UI` (default `ON`): build the UI frontend and the application. Set it to `OFF` to build only the core and its tests.
- `BUILD_TESTS` (default `ON`): build the core unit tests.

## Replacing the UI Framework

To use another UI framework (Qt, a CLI, a web frontend, ...) instead of Dear ImGui, `src/core` does not need any change:

1. Create a new frontend directory, for example `src/ui/<framework>/`.
2. Implement a class that derives from `UserInterface` and receives an `Application&`. Its `run()` method owns the event loop and, on each iteration, translates user input into core actions, calls `application.update()` and draws the UI from the core state.
3. Add a `CMakeLists.txt` in that directory that defines a library target (for example `ui_<framework>`) linking `core` and the new framework libraries.
4. In the root `CMakeLists.txt`, replace `add_subdirectory(src/ui/imgui)` with the new directory and link the new target to `${PROJECT_NAME}` instead of `ui_imgui`. Remove `src/ui/imgui_demo` if it is no longer needed.
5. In `src/main.cpp`, include the new frontend header and create the new frontend instead of `ImGuiUserInterface`.
6. Build and run the core tests (`-DBUILD_UI=OFF`) to confirm the core is unchanged, then build and run the application with the new UI.

---

## Requirements

### Linux

The following commands install all required tools on **Ubuntu 24.04**.  
For other distributions or operating systems, find and install the equivalent packages.

**Note:** This Linux setup allows to cross-compile and build for Windows via Mingw, so it can be used to generate both, Linux and Windows binaries.

#### Option A - Installation script

For an easy installation just run the provided script:

```bash
cd tool
chmod +x ubuntu_24_install_requirements.sh
sudo ./ubuntu_24_install_requirements.sh
```

#### Option B - Manual step-by-step installation

1. Update APT repositories

```bash
sudo apt update
```

2. Common C/C++ development tools:

```bash
sudo apt install -y build-essential binutils gcc g++ gdb mingw-w64 doxygen
```

3. MinGW toolchain (only needed for cross-compiling to Windows from Linux):

```bash
sudo apt install -y mingw-w64
```

4. Build system tools:

```bash
sudo apt install -y cmake make pkg-config ninja-build
```

5. OpenGL dependencies (required by the ImGui backends):

```bash
sudo apt install -y mesa-utils libgl1-mesa-dev libglu1-mesa-dev libgl1-mesa-dev libglu1-mesa-dev mesa-common-dev libxkbcommon-dev libxrandr-dev libxinerama-dev libxcursor-dev libxi-dev libunwind-dev
```

6. Optional Wayland support:

```bash
sudo apt install wayland-protocols libwayland-dev libdecor-0-dev
```

7. Runtime libraries for ImGui backends:

```bash
# For GLFW builds
sudo apt install -y libglfw3

# For SDL builds
sudo apt install -y libsdl2-2.0-0
```

### Windows

The best way to build this from Native Windows is to setup and use an MSYS2 environment.

For an easy installation just run the provided script:

```bat
cd tool
.\windows_11_install_requirements.bat
```

## VSCode Usage

- Build: Launch **"Build & Compile"** by pressing **F7** key.
- Run/Debug: Launch **"Run & Debug"** by pressing **F5** key.

## Project Configuration

- Modify CMakeLists.txt to adjust global project settings.

- Project dependencies are declared in CMakeDeps.cmake and automatically downloaded into the deps/ directory.

- All CMake presets define:
    - Target platform (Linux, Windows, or MinGW for cross-compiling)
    - Build type (Debug / Release)
    - ImGui backend (SDL or GLFW)

- Generated binaries are placed under:
    - build/<platform>-<config>/<backend>
    - bin/<platform>-<config>/<backend>

## Additional Notes

All build and configuration presets are defined in **CMakePresets.json**.

Building from the terminal:

```bash
cmake --preset <preset_name>
cmake --build --preset <preset_name>
```

This project is designed to quickly bootstrap portable, structured ImGui applications for different platforms.
