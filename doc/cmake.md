# Qwt CMake Files

This document describes what each CMake file in the Qwt source tree does and
how the files interact.

## Overview of the build flow

During configuration (`cmake -S . -B build`), the files are processed in this
order:

1. `CMakeLists.txt` (root)
2. `cmake/QwtOptions.cmake` – decides which components and Qt modules are built
3. `cmake/QwtHelpers.cmake` – helper functions
4. `src/CMakeLists.txt` – defines the source/header lists, includes `cmake/QwtClassIncludes.cmake`, then builds the library
5. `designer/`, `examples/`, `playground/`, `tests/` (depending on `QWT_CONFIG`)
6. `doc/CMakeLists.txt` (when `QWT_ENABLE_DOCS` or `QWT_ENABLE_MANPAGES` is enabled)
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
- **AddressSanitizer**: the cache option `QWT_ENABLE_ASAN` (default `OFF`) instruments all targets and links them with AddressSanitizer when enabled (`-DQWT_ENABLE_ASAN=ON`). GCC/Clang use `-fsanitize=address -fno-omit-frame-pointer` for compilation and `-fsanitize=address` for linking; MSVC uses `/fsanitize=address`. Configuration fails with an error if the compiler does not support the flag. Combine it with a debug-friendly build type such as `-DCMAKE_BUILD_TYPE=RelWithDebInfo` for useful stack traces.
- **UndefinedBehaviorSanitizer**: the cache option `QWT_ENABLE_UBSAN` (default `OFF`) instruments all targets and links them with UndefinedBehaviorSanitizer when enabled (`-DQWT_ENABLE_UBSAN=ON`). GCC/Clang use `-fsanitize=undefined -fno-sanitize-recover=all` for compilation and `-fsanitize=undefined` for linking. Configuration fails with an error if the compiler does not support it. It can be combined with `QWT_ENABLE_ASAN`.
- **Documentation**: the cache option `QWT_ENABLE_DOCS` (default `OFF`) generates HTML documentation with Doxygen when enabled (`-DQWT_ENABLE_DOCS=ON`). The separate cache option `QWT_ENABLE_MANPAGES` (default `OFF`) generates man pages (`-DQWT_ENABLE_MANPAGES=ON`). Either option adds the `doc` target to the default build and requires Doxygen; configuration fails if Doxygen was not found.
- **Modules**: includes `cmake/QwtOptions.cmake` and `cmake/QwtHelpers.cmake`.
- **Subdirectories**: always builds `src/`, which defines the source/header lists and includes `cmake/QwtClassIncludes.cmake`; `designer/`, `examples/`, `playground/`, `tests/` and `doc/` are added only when the respective option is enabled.
- **Installation**:
  - installs the class forwarding headers to `include/` (macOS framework builds install them as part of the framework bundle),
  - generates and installs `QwtConfig.cmake` and `QwtConfigVersion.cmake` (`find_package(Qwt)`),
  - generates and installs the `Qt5Qwt6.pc` or `Qt6Qwt6.pc` file when `QwtPkgConfig` is enabled,
  - generates and installs the qmake feature file `features/qwt.prf`,
  - installs `doc/html` from the build directory when `QWT_ENABLE_DOCS` is enabled and (on Unix) `doc/man` when `QWT_ENABLE_MANPAGES` is enabled; for disabled options, pre-generated files in the source tree are installed if present.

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
- **Documentation**: the CMake cache options `QWT_ENABLE_DOCS` and `QWT_ENABLE_MANPAGES` (both default `OFF`) enable Doxygen-based HTML documentation and man page generation in `doc/`.
- **macOS framework**: the CMake cache option `QWT_BUILD_MACOS_FRAMEWORK` (`-DQWT_BUILD_MACOS_FRAMEWORK=ON`, default `OFF`) requests a macOS framework build. It is only effective for shared builds on macOS; otherwise a warning is printed and a regular library is built.
- **Derived options**: sets `QWT_BUILD_SHARED`, `QWT_LIBRARY_TYPE` (`SHARED` or `STATIC`), `QWT_ENABLE_PLOT/POLAR/WIDGETS/EXAMPLES/PLAYGROUND/TESTS/PKGCONFIG` and `QWT_ENABLE_MACOS_FRAMEWORK`.
- **Dependency checks**:
  - `QwtPolar` requires `QwtPlot`; otherwise a warning is printed and `QwtPolar` is disabled.
  - `QwtSvg` is only enabled if Qt provides the `Svg` module.
  - `QwtOpenGL` checks `OpenGL` (and additionally `OpenGLWidgets` for Qt 6).
  - `QwtDesigner` requires `Designer` and `UiPlugin`.
  - All missing modules are disabled with a warning.
  - `QwtDesignerSelfContained` only applies to shared builds with Designer.
- **Lists for further use**: collects `QWT_QT_LIBRARIES`, `QWT_CONFIG_QT_COMPONENTS` and `QWT_PKGCONFIG_REQUIRES` (including SVG/OpenGL when enabled).

---

## `cmake/QwtClassIncludes.cmake`

Defines `QWT_CLASS_HEADERS`: forwarding headers (e.g. `QwtPlot`) generated into `<build>/classincludes/` that forward to the actual `qwt_*.h` headers. It is included by `src/CMakeLists.txt`, which exports `QWT_CLASS_HEADERS` to the parent scope for the root install rules.

The files are generated from the enabled `QWT_HEADERS`:

- Every `class QWT_EXPORT` or `struct QWT_EXPORT` declaration creates one forwarding header named after the class.
- Namespaces and template classes declared in enabled headers also create a forwarding header named after the namespace or class.
- `QwtGlobal` and `QwtMath` are utility headers without a matching class, namespace or template declaration and are always generated explicitly.
- Typedefs do not get forwarding headers.
- Stale generated forwarding headers from previous configurations are removed.

The root `CMakeLists.txt` installs these generated files directly to `include/`. macOS framework builds list them in the target's `PUBLIC_HEADER` property and install them into `qwt.framework/Headers/` together with the other public headers.

---

## `cmake/QwtHelpers.cmake`

Contains the helper functions **`qwt_add_library(target ...)`**,
**`qwt_generate_export_header(target export_header_var)`**,
**`qwt_install_library(target export_header)`** and
**`qwt_add_application(target ...)`**:

`qwt_add_library`:

- accepts `SOURCES`, `HEADERS`, `PRIVATE_HEADERS` and `LIBRARIES`
- creates the library as `SHARED` or `STATIC` according to `QWT_LIBRARY_TYPE`
- creates the alias target `Qwt::Qwt`
- links the specified libraries publicly
- sets the target properties `OUTPUT_NAME qwt`, `EXPORT_NAME Qwt`, `VERSION` (project version), `SOVERSION` (`Major.Minor`) and `POSITION_INDEPENDENT_CODE ON`

`qwt_generate_export_header`:

- generates `${target}_export.h` with `GenerateExportHeader` (`qwt_export.h` for the `qwt` target)
- marks the header as generated and adds it as a private target source
- returns the header path through `export_header_var`

`qwt_install_library`:

- configures the install interface and installs `qwt_*.h` and the generated export header to `include/` in regular builds
- in macOS framework builds adds the generated headers as target sources, sets the framework target properties and public headers, and exposes only `qwt.framework/Headers`
- installs the library target to `<libdir>` (including framework bundles)
- installs the `QwtTargets` export set as `QwtTargets.cmake` with namespace `Qwt::` to `<libdir>/cmake/Qwt`

`qwt_add_application`:

- accepts `SOURCES`, `HEADERS`, `RESOURCES`, `LIBRARIES`
- builds the file paths relative to the current source directory (the application directory)
- creates the executable
- adds the build-tree include paths `src/`, the `src/` binary directory and the generated `classincludes/` directory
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
- `@QWT_PKGCONFIG_LIBS@` and `@QWT_PKGCONFIG_CFLAGS@` expand to:
  - regular builds: `-L${libdir} -lqwt` and `-I${includedir}`
  - macOS framework builds: `-F${libdir} -framework qwt` and `-F${libdir} -I${includedir}`, with `includedir=${libdir}/qwt.framework/Headers`
- `Requires:` names the Qt modules (Widgets, Concurrent, PrintSupport and optionally Svg/OpenGL/OpenGLWidgets).

The root `CMakeLists.txt` writes it to `<build>/lib/pkgconfig/` and installs it to `<libdir>/pkgconfig`.

---

## `cmake/qwt.prf.in`

Template for the installed qmake feature file `features/qwt.prf`.

- `@QWT_PRF_QT_MODULES@` adds the required Qt modules (`widgets`, `printsupport`, `concurrent`, and optionally `svg`, `opengl`, `openglwidgets`) to `QT`.
- `@QWT_PRF_DEFINES_LINE@` adds the required compile definitions (`QWT_STATIC_DEFINE` for static builds, `QWT_NO_SVG`/`QWT_NO_OPENGL` for disabled features) to `DEFINES`.
- `@QWT_PRF_INCLUDEPATH@` and `@QWT_PRF_LIBS@` provide the include and link flags:
  - regular builds: `include/` and `-L<libdir> -lqwt`
  - macOS framework builds: `qwt.framework/Headers` and `-F<libdir> -framework qwt`

The root `CMakeLists.txt` writes it to `<build>/features/qwt.prf` and installs it to `<prefix>/features/qwt.prf`.

---

## `src/CMakeLists.txt`

Defines the library file lists directly as CMake variables and exports them to the parent scope for the Designer plugin and the root install rules:

- `QWT_HEADERS`: the public headers from `src/`.
- `QWT_PRIVATE_HEADERS`: internal headers from `src/` that are compiled into the library but not installed (e.g. `qwt_pixel_matrix.h`).
- `QWT_SOURCES`: the sources from `src/`.

First the base files that are always needed, then depending on the options:

- `QWT_ENABLE_PLOT`: plot classes and submodules (including OpenGL plot, SVG plot, Polar).
- `QWT_ENABLE_POLAR`: Polar classes (inside Plot).
- `QWT_ENABLE_WIDGETS`: sliders, knob, dial, wheel, thermo, etc.

This way only the sources of enabled modules are compiled.

Builds the actual Qwt library.

- Creates `qwt` as `SHARED` or `STATIC` depending on `QWT_BUILD_SHARED` via `qwt_add_library(...)`.
- Generates `qwt_export.h` via `qwt_generate_export_header(qwt _qwt_export_header)`; it provides `QWT_EXPORT` and the other export macros and is included by `qwt_global.h`.
- Library output uses the default CMake location in the `src/` binary directory, with a configuration subdirectory for multi-config generators.
- Include paths:
  - the library itself compiles with the `src/` binary directory for the generated `qwt_export.h`
  - in-tree applications get `src/`, the `src/` binary directory and the generated `classincludes/` directory from `qwt_add_application`; the Designer plugin sets the first two directly
  - installed applications get `include/` in regular builds, or `qwt.framework/Headers` in macOS framework builds, through the target's `INSTALL_INTERFACE`
- Links publicly against the Qt libraries from `QWT_QT_LIBRARIES`.
- Missing features: public defines `QWT_NO_SVG` or `QWT_NO_OPENGL` so consumers compile headers correctly.
- Handles the install interface, headers and target installation via `qwt_install_library(qwt "${_qwt_export_header}")`:
  - library to `<libdir>`
  - in regular builds `qwt_*.h`, `qwt_export.h` and the forwarding headers to `include/`
  - for macOS framework builds sets `FRAMEWORK TRUE`, version and `PUBLIC_HEADER` containing `QWT_HEADERS`, `QWT_CLASS_HEADERS` and the generated `qwt_export.h`; all public headers are installed into `qwt.framework/Headers/`, and the installed target only exposes that directory
  - exports the target as `QwtTargets.cmake` with namespace `Qwt::` to `<libdir>/cmake/Qwt`.

---

## `doc/CMakeLists.txt`

Generates HTML documentation and/or man pages with Doxygen when `QWT_ENABLE_DOCS`
and/or `QWT_ENABLE_MANPAGES` is enabled.

- `find_package(Doxygen QUIET)` locates Doxygen; configuration stops with an error if it is not found.
- Reads the source `doc/Doxyfile` and writes a generated `Doxyfile` to `<build>/doc/` with build-specific overrides:
  - `OUTPUT_DIRECTORY` and `WARN_LOGFILE` point to `<build>/doc`
  - `PROJECT_NUMBER` is set to the project version
  - `EXAMPLE_PATH` includes the source root so `COPYING` can be included
  - `GENERATE_HTML` is set according to `QWT_ENABLE_DOCS`
  - `GENERATE_MAN` is set according to `QWT_ENABLE_MANPAGES`
- Runs Doxygen with `doc/` as working directory, so the relative paths in the source `Doxyfile` (`../src`, `images`, `DoxygenLayout.xml`, `doxyfilter.sh`) remain valid.
- Creates the custom target `doc`, which is part of `ALL`; a stamp file avoids rerunning Doxygen when nothing changed.
- HTML output is written to `<build>/doc/html` when `QWT_ENABLE_DOCS` is enabled and man pages to `<build>/doc/man` when `QWT_ENABLE_MANPAGES` is enabled.
- The root `CMakeLists.txt` installs `doc/html` and (on Unix) `doc/man` from the build directory to `<prefix>/doc` according to the respective option.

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
- Adds `${PROJECT_SOURCE_DIR}/src` and `${PROJECT_BINARY_DIR}/src` as private include directories for both variants.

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
- `src/CMakeLists.txt` defines **which files** belong to the library.
- `QwtClassIncludes.cmake` generates the forwarding headers from those lists.
- `QwtHelpers.cmake` provides **how** applications are created.
- The subdirectory `CMakeLists.txt` files create the concrete targets.
- The export/install rules in `CMakeLists.txt` and `src/`, together with the templates `QwtConfig.cmake.in` and `Qwt6.pc.in`, make the result usable for CMake and pkg-config consumers.
