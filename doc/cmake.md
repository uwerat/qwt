# Qwt CMake Files

This document describes what each CMake file in the Qwt source tree does and
how the files interact.

## Overview of the build flow

During configuration (`cmake -S . -B build`), the files are processed in this
order:

1. `CMakeLists.txt` (root)
2. `cmake/QwtOptions.cmake` – decides which components and Qt modules are built
3. `src/QwtSources.cmake` – source and header lists of the library
4. `classincludes/QwtClassIncludes.cmake` – class forwarding headers
5. `cmake/QwtHelpers.cmake` – helper function for applications
6. `src/`, `designer/`, `examples/`, `playground/`, `tests/` (depending on `QWT_CONFIG`)
7. Install rules at the end of the root `CMakeLists.txt`

---

## `CMakeLists.txt` (root)

Defines the project and controls the overall build.

- **Project definition**: `project(Qwt VERSION 6.4.0 LANGUAGES CXX)`, requires at least CMake 3.16.
- **C++ standard**: starts with C++11 (`CMAKE_CXX_STANDARD 11`, required, no compiler extensions). For Qt 6 this is later raised to C++17 in `QwtOptions.cmake`.
- **Build type**: defaults to `Release` if not specified and for single-config generators.
- **Qt tools**: enables `AUTOMOC`, `AUTOUIC` and `AUTORCC`, so `Q_OBJECT`, `.ui` and `.qrc` files are processed automatically.
- **Compilation**: `QT_NO_KEYWORDS` globally; for GCC/Clang `-Wall -Wextra`, on Linux additionally `-Wsuggest-override` (if available) and `-fno-math-errno -funsafe-math-optimizations`.
- **Symbol visibility**: `CMAKE_CXX_VISIBILITY_PRESET` defaults to `hidden` and can be overridden through the CMake cache. Export macros are generated with `GenerateExportHeader` into `qwt_export.h`, which is included by `qwt_global.h`.
- **Modules**: includes `cmake/QwtOptions.cmake`, `src/QwtSources.cmake`, `classincludes/QwtClassIncludes.cmake` and `cmake/QwtHelpers.cmake`.
- **Subdirectories**: always builds `src/`; `designer/`, `examples/`, `playground/` and `tests/` only when the respective option is enabled.
- **Installation**:
  - installs the class forwarding headers to `include/`,
  - generates and installs `QwtConfig.cmake` and `QwtConfigVersion.cmake` (`find_package(Qwt)`),
  - generates and installs the `Qt5Qwt6.pc` or `Qt6Qwt6.pc` file when `QwtPkgConfig` is enabled,
  - installs `doc/html` and (on Unix) `doc/man` only if present.

---

## `cmake/QwtOptions.cmake`

Central configuration logic.

- **Install prefix**: if not set, the previous path `C:/Qwt-<version>-dev` (Windows) or `/usr/local/qwt-<version>-dev` (Unix) is used.
- **Qt detection**: finds `Qt6` or `Qt5` first (`QT NAMES Qt6 Qt5`), then loads the required modules `Core, Gui, Widgets, PrintSupport, Concurrent`.
- **Version check**: aborts if Qt is older than 5.6.
- **C++ standard**: sets `CMAKE_CXX_STANDARD 17` for Qt 6, otherwise C++11 remains.
- **`QWT_CONFIG`**: a list of switches (e.g. `QwtDll;QwtPlot;...`) that accepts spaces, semicolons and commas as separators. Defaults:
  - `QwtDll`, `QwtPlot`, `QwtPolar`, `QwtWidgets`, `QwtSvg`, `QwtOpenGL`, `QwtDesigner`, `QwtExamples`, `QwtPlayground`, `QwtTests`
  - Unix: additionally `QwtPkgConfig`
  - Windows: additionally `QwtDesignerSelfContained`
- **Environment variables**: `QWT_NO_EXAMPLES`, `QWT_NO_PLAYGROUND` and `QWT_NO_TESTS` remove the respective switches.
- **macOS framework**: the CMake cache option `QWT_BUILD_FRAMEWORK` (`-DQWT_BUILD_FRAMEWORK=ON`, default `OFF`) requests a framework build. It is only effective for shared builds on macOS; otherwise a warning is printed and a regular library is built.
- **Derived options**: sets `QWT_BUILD_SHARED`, `QWT_ENABLE_PLOT/POLAR/WIDGETS/EXAMPLES/PLAYGROUND/TESTS/PKGCONFIG` and `QWT_ENABLE_FRAMEWORK`.
- **Dependency checks**:
  - `QwtPolar` requires `QwtPlot`; otherwise a warning is printed and `QwtPolar` is disabled.
  - `QwtSvg` is only enabled if Qt provides the `Svg` module.
  - `QwtOpenGL` checks `OpenGL` (and additionally `OpenGLWidgets` for Qt 6).
  - `QwtDesigner` requires `Designer` and `UiPlugin`.
  - All missing modules are disabled with a warning.
  - `QwtDesignerSelfContained` only applies to shared builds with Designer.
- **Lists for further use**: collects `QWT_QT_LIBRARIES`, `QWT_CONFIG_QT_COMPONENTS` and `QWT_PKGCONFIG_REQUIRES` (including SVG/OpenGL when enabled).

---

## `src/QwtSources.cmake`

Defines the library file lists as CMake variables:

- `QWT_HEADERS`: the public headers from `src/`.
- `QWT_SOURCES`: the sources from `src/`.

First the base files that are always needed, then depending on the options:

- `QWT_ENABLE_PLOT`: plot classes and submodules (including OpenGL plot, SVG plot, Polar).
- `QWT_ENABLE_POLAR`: Polar classes (inside Plot).
- `QWT_ENABLE_WIDGETS`: sliders, knob, dial, wheel, thermo, etc.

This way only the sources of enabled modules are compiled.

---

## `classincludes/QwtClassIncludes.cmake`

Defines `QWT_CLASS_HEADERS`: the header stubs from `classincludes/` (e.g. `classincludes/QwtPlot`) that forward to the actual `qwt_*.h` headers.

The list is staged by:

- always: core classes
- only with `QwtPlot`
- only with `QwtPolar`
- only with `QwtOpenGL` (OpenGL plot)
- only with `QwtWidgets`
- only with `QwtSvg` (SVG plot)

The root `CMakeLists.txt` installs these files directly to `include/`.

---

## `cmake/QwtHelpers.cmake`

Contains the helper function **`qwt_add_application(target ...)`**:

- accepts `SOURCES`, `HEADERS`, `RESOURCES`, `LIBRARIES`
- builds the file paths relative to the current source directory (the application directory)
- creates the executable
- links against `Qwt::Qwt` and the specified additional libraries

No custom output directories are set for targets. The library, plugin and
applications use the standard CMake output locations in their binary
directories; for multi-config generators CMake adds a per-configuration
subdirectory (`Debug/`, `Release/`, ...). CMake also sets the build RPATH for
linked shared libraries automatically.

---

## `cmake/QwtConfig.cmake.in`

Template for the installed package configuration (`QwtConfig.cmake`). It is generated with `configure_package_config_file` during installation.

- `@PACKAGE_INIT@` is provided by CMake and supplies helper variables/path logic.
- Loads the Qt dependencies with `find_dependency(Qt<major> COMPONENTS ...)` – exactly the modules that were enabled when Qwt was built (including SVG/OpenGL).
- Loads `QwtTargets.cmake` (generated by `install(EXPORT ...)`), which provides the imported target `Qwt::Qwt`.
- `check_required_components(Qwt)` checks requested components.

This allows consumers to use `find_package(Qwt)` and `target_link_libraries(app PRIVATE Qwt::Qwt)`.

---

## `cmake/Qwt6.pc.in`

Template for the pkg-config file `Qt5Qwt6.pc` or `Qt6Qwt6.pc`.

- `@CMAKE_INSTALL_PREFIX@`, `@PROJECT_VERSION@` and the lists from `QwtOptions.cmake` are substituted.
- `Libs: -L${libdir} -lqwt`
- `Cflags: -I${includedir}`
- `Requires:` names the Qt modules (Widgets, Concurrent, PrintSupport and optionally Svg/OpenGL/OpenGLWidgets).

The root `CMakeLists.txt` writes it to `<build>/lib/pkgconfig/` and installs it to `<libdir>/pkgconfig`.

---

## `src/CMakeLists.txt`

Builds the actual Qwt library.

- Creates `qwt` as `SHARED` or `STATIC` depending on `QWT_BUILD_SHARED`.
- Creates the alias target `Qwt::Qwt` so the build itself can use the same name as the installed library later.
- Generates `qwt_export.h` with `GenerateExportHeader` (`generate_export_header(qwt)`); it provides `QWT_EXPORT` and the other export macros and is included by `qwt_global.h`.
- Target properties:
  - `OUTPUT_NAME qwt`, `EXPORT_NAME Qwt`
  - `VERSION` = project version, `SOVERSION` = `Major.Minor`
  - `POSITION_INDEPENDENT_CODE ON` (also for static builds)
- Library output uses the default CMake location in the `src/` binary directory, with a configuration subdirectory for multi-config generators.
- Depending on whether this is a framework build, the include directory for installation is set (`qwt.framework/Headers` or regular `include`).
- Include paths:
  - build: `src/`, the `src/` binary directory (for the generated `qwt_export.h`) and `classincludes/`
  - installed: `include/` (or the framework headers)
- Links publicly against the Qt libraries from `QWT_QT_LIBRARIES`.
- Missing features: public defines `QWT_NO_SVG` or `QWT_NO_OPENGL` so consumers compile headers correctly.
- macOS framework build (`QWT_BUILD_FRAMEWORK=ON` on a shared build): sets `FRAMEWORK TRUE`, version and `PUBLIC_HEADER` (including the generated `qwt_export.h`).
- Installation:
  - library to `<libdir>`
  - headers and `qwt_export.h` to `include/` (unless framework build)
  - exports the target as `QwtTargets.cmake` with namespace `Qwt::` to `<libdir>/cmake/Qwt`.

---

## `designer/CMakeLists.txt`

Builds the Qt Designer plugin `qwt_designer_plugin` as a `MODULE`.

- Two variants:
  - **Self-contained** (`QWT_ENABLE_DESIGNER_SELF_CONTAINED`): compiles all Qwt sources directly into the plugin, does not link against `Qwt::Qwt`, only against the Qt libraries and `Designer`/`UiPlugin`. It includes the generated `qwt_export.h` and defines `QWT_STATIC_DEFINE` so the embedded Qwt sources use empty export macros.
  - **Normal**: links against `Qwt::Qwt` and `Designer`/`UiPlugin`; on Unix (not macOS) `INSTALL_RPATH` is set to the library directory.
- Defines matching the configuration:
  - `NO_QWT_PLOT`, `NO_QWT_POLAR`, `NO_QWT_WIDGETS` depending on disabled modules (controls which widgets the plugin registers),
  - `QWT_NO_SVG`/`QWT_NO_OPENGL` in the self-contained variant,
  - `QDESIGNER_EXPORT_WIDGETS` (plugin export of the widgets).
- Uses the default CMake output location in the build tree; installation goes to `plugins/designer`.

---

## `examples/CMakeLists.txt`

Selects the example applications via `add_subdirectory()`; every example directory has its own `CMakeLists.txt` that defines the executable with `qwt_add_application(...)`.

- only with `QwtPlot`: plot examples (animation, barchart, curvedemo, realtime, spectrogram, …)
- additionally with `QwtWidgets`: bode, splineeditor, oscilloscope
- additionally with `QwtPolar`: polardemo, polarspectrogram
- only with `QwtWidgets` (independent of Plot): sysinfo, radio, dials, controls

Each application `CMakeLists.txt` lists its sources/headers and is linked against `Qwt::Qwt` through `qwt_add_application(...)`.

---

## `playground/CMakeLists.txt`

Similar to the examples, but for the playground programs (plotmatrix, timescale, scaleengine, rescaler, shapes, curvetracker, vectorfield, symbols). Each program directory has its own `CMakeLists.txt` and is added via `add_subdirectory()`.

Special case: `svgmap` and `graphicscale` are only built if Qt provides the `Svg` module. For this, `Svg` is looked up separately if needed (independent of `QwtSvg`), and these programs additionally link against `Qt::Svg`.

---

## `tests/CMakeLists.txt`

Adds the two test program directories `splinetest` and `splineprof` via `add_subdirectory()`. Each has its own `CMakeLists.txt` defining the executable with `qwt_add_application(...)`. They are currently not registered as CTest tests (`add_test` is missing), so they are only built and can be started directly.

---

## Interaction

- `QwtOptions.cmake` decides **what** is built and **which Qt modules** are required.
- `QwtSources.cmake` and `QwtClassIncludes.cmake` provide **which files** belong to it.
- `QwtHelpers.cmake` provides **how** applications are created.
- The subdirectory `CMakeLists.txt` files create the concrete targets.
- The export/install rules in `CMakeLists.txt` and `src/`, together with the templates `QwtConfig.cmake.in` and `Qwt6.pc.in`, make the result usable for CMake and pkg-config consumers.
