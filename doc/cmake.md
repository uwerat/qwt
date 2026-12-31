# Qwt CMake Reference

This document is the CMake reference for Qwt users, developers and
maintainers. It covers build and installation options, development workflows,
documentation, release and release-candidate archives, embedding source
archives, sanitizer builds and installation outputs.

Qwt requires CMake 3.16 or newer and Qt 5.6 or newer. Qt 5 uses C++11, Qt 6
uses C++17.

## Shadow build

Build Qwt outside the source tree so the source directory stays clean:

```bash
mkdir qwt-build
cd qwt-build
cmake <qwtdir>
cmake --build .
```

All configuration options below are passed to the `cmake <qwtdir>` command.
The build and installation commands are run from the build directory:

```bash
cmake --build .
cmake --install .
```

## Build options

Options are defined in the `qwt_setup_options()` macro in the top-level `CMakeLists.txt` and in `cmake/QwtSetup.cmake`.
`QWT_ENABLE_SVG` and `QWT_ENABLE_OPENGL` require the corresponding Qt modules:
if enabled and Qt lacks them, configuration fails with an error. For
`QWT_ENABLE_DESIGNER`, missing Qt Designer support disables the plugin with a
warning for the current configuration; the requested option value is
preserved in the CMake cache, so it becomes active again when a Qt
installation providing the module is used.

### Components

| Option | Default | Description |
|---|---|---|
| `QWT_ENABLE_PLOT` | `ON` | Build the `QwtPlot` classes. |
| `QWT_ENABLE_POLAR` | `ON` | Build the polar classes. Requires `QWT_ENABLE_PLOT`. |
| `QWT_ENABLE_CONTROLS` | `ON` | Build sliders, dials, knobs, wheels, thermometers and related controls. |
| `QWT_ENABLE_SVG` | `ON` | Enable SVG support. Requires the Qt `Svg` module; configuration fails if unavailable. |
| `QWT_ENABLE_OPENGL` | `ON` | Enable OpenGL support. Requires Qt `OpenGL` (and `OpenGLWidgets` for Qt 6); configuration fails if unavailable. |
| `QWT_ENABLE_DESIGNER` | `ON` | Build the Qt Designer plugin when Qt provides `Designer` and `UiPlugin`; otherwise disabled with a warning for the current configuration. |
| `QWT_ENABLE_DESIGNER_SELF_CONTAINED` | `ON` on Windows, `OFF` elsewhere (automatically `ON` when `QWT_ENABLE_LIBRARY=OFF`) | Compile the Qwt sources directly into the Designer plugin instead of linking against `Qwt::Qwt`. Motivation: on Windows the plugin then has no runtime dependency on a separately deployed Qwt DLL, so Qt Designer/Creator can load it without additional `PATH`/`qt.conf` setup. On Unix-like systems `OFF` avoids a second embedded copy of the library. |
| `QWT_ENABLE_EXAMPLES` | `OFF` | Build the example and playground applications. |
| `QWT_ENABLE_TESTS` | `OFF` | Build the test programs. |
| `QWT_ENABLE_PKGCONFIG` | `ON` on Unix, `OFF` elsewhere | Generate and install the pkg-config file. |
| `QWT_ENABLE_QMAKE_FEATURE` | `ON` | Generate and install the qmake feature file `features/qwt.prf`. |
| `BUILD_SHARED_LIBS` | CMake default (`OFF`, static) | Standard CMake variable; set to `ON` to build the shared Qwt library. |
| `QWT_ENABLE_LIBRARY` | `ON` | Build and install the Qwt library. Set to `OFF` for documentation/release-archive-only builds or for building only the self-contained Designer plugin. |
| `QWT_BUILD_MACOS_FRAMEWORK` | `OFF` | Request a macOS framework build. Only effective on macOS with a shared build. |

Options with dependencies are defined with `cmake_dependent_option()`:
`QWT_ENABLE_POLAR` requires `QWT_ENABLE_PLOT`; `QWT_ENABLE_EXAMPLES`,
`QWT_ENABLE_TESTS`, `QWT_ENABLE_PKGCONFIG` and `QWT_ENABLE_QMAKE_FEATURE`
require `QWT_ENABLE_LIBRARY`. If a dependency is not met, the option is
effectively `OFF` and its cached value is preserved for when the dependency is
enabled again. With `QWT_ENABLE_LIBRARY=OFF`,
`QWT_ENABLE_DESIGNER_SELF_CONTAINED` is automatically forced to `ON` so that
an enabled Designer plugin can be built without the library. With
`QWT_ENABLE_LIBRARY=OFF` and `QWT_ENABLE_DESIGNER=OFF`, no Qt installation is
required; only CMake, Doxygen and optionally `qhelpgenerator` for
documentation and release archives.

Examples and shortcuts:

```bash
# Include examples, playground and tests in the build
cmake <qwtdir> \
    -DQWT_ENABLE_EXAMPLES=ON \
    -DQWT_ENABLE_TESTS=ON

# Documentation and release archive only (no Qt installation required)
cmake <qwtdir> \
    -DQWT_ENABLE_LIBRARY=OFF \
    -DQWT_ENABLE_DESIGNER=OFF

# Self-contained Designer plugin only (requires Qt with Designer support)
cmake <qwtdir> \
    -DQWT_ENABLE_LIBRARY=OFF \
    -DQWT_ENABLE_DESIGNER=ON \
    -DQWT_ENABLE_DESIGNER_SELF_CONTAINED=ON

# Shared library (static is the CMake default)
cmake <qwtdir> -DBUILD_SHARED_LIBS=ON

# Unity build
cmake <qwtdir> -DCMAKE_UNITY_BUILD=ON \
    -DCMAKE_UNITY_BUILD_BATCH_SIZE=8

# macOS framework
cmake <qwtdir> -DQWT_BUILD_MACOS_FRAMEWORK=ON
```

### Documentation and installation

| Option | Default | Description |
|---|---|---|
| `QWT_INSTALL_DOC_HTML` | `ON` | Install `doc/html` on `cmake --install`; requires generated or pre-generated HTML documentation (see the Documentation section below). |
| `QWT_INSTALL_DOC_MAN` | `OFF` | Install `doc/man` on Unix when `cmake --install` is run; requires generated or pre-generated man pages (see the Documentation section below). |
| `CMAKE_INSTALL_PREFIX` | `C:/Qwt-<version-string><suffix>` on Windows, `/usr/local/qwt-<version-string><suffix>` on Unix | Installation directory. Uses the base version string plus the package suffix (for example `6.4.0` by default, `6.4.0-rc1` for a release candidate or `6.4.0-dev` for a development snapshot). |

The default install prefix is only used when `CMAKE_INSTALL_PREFIX` was not
specified explicitly. It can also be overridden for a single install step:

```bash
cmake --install . --prefix <install-dir>
```

### Build type, unity builds and sanitizers

| Option / variable | Default | Description |
|---|---|---|
| `CMAKE_BUILD_TYPE` | `Release` for single-config generators | Choose `Debug`, `RelWithDebInfo`, `MinSizeRel` or `Release`. |
| `CMAKE_UNITY_BUILD` | `OFF` | Enable CMake unity builds. `CMAKE_UNITY_BUILD_BATCH_SIZE` controls the batch size. |
| `QWT_ENABLE_ASAN` | `OFF` | Enable AddressSanitizer for all targets and link steps. |
| `QWT_ENABLE_UBSAN` | `OFF` | Enable UndefinedBehaviorSanitizer for all targets and link steps. |

Configuration fails if the compiler does not support a requested sanitizer.
For useful reports use a debug build type, for example:

```bash
cmake <qwtdir> -DCMAKE_BUILD_TYPE=RelWithDebInfo -DQWT_ENABLE_ASAN=ON
```

Both sanitizers can be combined:

```bash
cmake <qwtdir> -DQWT_ENABLE_ASAN=ON -DQWT_ENABLE_UBSAN=ON
```

## Version and package suffix

The base version is read from `QWT_VERSION_STR` in `src/qwt_global.h`:

- The `qwt_setup_version()` macro in the top-level `CMakeLists.txt` sets `QWT_VERSION` (currently `6.4.0`), which
  `project()` turns into `PROJECT_VERSION`, `PROJECT_VERSION_MAJOR`,
  `PROJECT_VERSION_MINOR` and `PROJECT_VERSION_PATCH`.
- `QWT_VERSION_STRING` is the base version without a suffix.
- `QWT_VERSION_SUFFIX` is a cache option with default empty. It is not part
  of `QWT_VERSION_STRING`; it is used for the default install prefix and for
  archive names.

`QWT_VERSION_STRING` is used for the Doxygen project number, the qch file
name and the pkg-config `Version`. `QWT_VERSION_STRING` plus
`QWT_VERSION_SUFFIX` is used for the default install prefix and archive
names. The library `VERSION`/`SOVERSION` and the CMake package version remain
numeric.

Set the package suffix explicitly on the command line when creating release
packages:

```bash
# Final release package (empty suffix, default)
cmake <qwtdir>

# Explicitly clear a previously configured suffix
cmake <qwtdir> -DQWT_VERSION_SUFFIX=

# Release candidate
cmake <qwtdir> -DQWT_VERSION_SUFFIX=-rc1

# Development package
cmake <qwtdir> -DQWT_VERSION_SUFFIX=-dev
```

## Documentation

Doxygen generates HTML, man pages and Qt compressed help through the explicit
targets `doc`, `doc_man` and `doc_qch`. They are not part of the default build
and do not require compiling Qwt:

```bash
cmake <qwtdir>
cmake --build . --target doc
cmake --build . --target doc_man
cmake --build . --target doc_qch
```

The documentation always covers all files under `src/` and is independent of
the `QWT_ENABLE_*` component options. Output is written to:

- `doc/html`
- `doc/man` (man pages)
- `doc/qwt-<version-string>.qch` (Qt compressed help)

The `doc_qch` target additionally requires Qt's `qhelpgenerator`. CMake looks
for it in `PATH` and the Qt binary directory; its location can be overridden
with `-DQWT_QHELPGENERATOR=/path/to/qhelpgenerator`. If `qhelpgenerator` is not
found, the `doc_qch` target is unavailable.

If Doxygen is not found during configuration, a warning is printed and the
documentation targets and `release_archive` are unavailable. The install
options `QWT_INSTALL_DOC_HTML` and `QWT_INSTALL_DOC_MAN` control whether HTML
documentation and man pages are
copied by `cmake --install`. They require that the documentation exists either
in the build directory (generated with the `doc` / `doc_man` targets) or as
pre-generated files in the source tree. If it is missing, build it first with
`cmake --build . --target doc` (and `doc_man` on Unix) or disable the
corresponding install option. The `.qch` file is written to the build
directory and included in release archives when `qhelpgenerator` is available.

## Creating release and release-candidate archives

The `release_archive` target creates a complete, buildable release archive with
the generated documentation included. It is only defined when Doxygen is
available, is not part of `ALL` and must be built explicitly.

### Preparing the version

Pass the desired suffix when configuring for an official release or release
candidate:

```bash
cmake <qwtdir>                                # final release (default empty)
cmake <qwtdir> -DQWT_VERSION_SUFFIX=-rc1      # release candidate
cmake <qwtdir> -DQWT_VERSION_SUFFIX=-dev      # development snapshot
```

The suffix is used for the default install prefix and the archive name;
`QWT_VERSION_STRING` stays the base version from `src/qwt_global.h`.

### Building the archive

Requires Doxygen because `release_archive` depends on `doc`, on Unix
`doc_man`, and on `doc_qch` when `qhelpgenerator` is available:

```bash
mkdir qwt-build
cd qwt-build
cmake <qwtdir>
cmake --build . --target release_archive
```

The archive is written to the build directory:

- Unix: `qwt-<version-string><suffix>.tar.gz`
- Windows: `qwt-<version-string><suffix>.zip`

Examples:

- `qwt-6.4.0.tar.gz`
- `qwt-6.4.0-rc1.tar.gz`
- `qwt-6.4.0-dev.tar.gz`

The archive contains:

- the complete source tree: `CMakeLists.txt`, `.github/`, `cmake/`, `src/`,
  `designer/`, `examples/`, `playground/`, `tests/`, `doc/` and top-level
  files
- generated documentation in `doc/html`, on Unix `doc/man` and, when
  `qhelpgenerator` was available, the Qt compressed help file
  `doc/qwt-<version-string>.qch`

It excludes `.git`, build directories, editor backup files (`*.swp`) and
source-tree copies of `doc/html` and `doc/man`. If Doxygen or the generated
documentation is missing, the archive target fails with a clear error.

With the default empty suffix the archive is named `qwt-6.4.0.tar.gz`;
`-rc1` produces `qwt-6.4.0-rc1.tar.gz` and `-dev` produces
`qwt-6.4.0-dev.tar.gz`.

## Creating a source archive for embedding

The `source_archive` target is intended for users embedding the Qwt library
sources into another project. It is independent of the documentation targets
and of Qt. To create it without a Qt installation, disable the library and
Designer plugin:

```bash
cmake <qwtdir> \
    -DQWT_ENABLE_LIBRARY=OFF \
    -DQWT_ENABLE_DESIGNER=OFF
cmake --build . --target source_archive
```

The included library components follow `QWT_ENABLE_PLOT`,
`QWT_ENABLE_POLAR`, `QWT_ENABLE_CONTROLS`, `QWT_ENABLE_SVG` and
`QWT_ENABLE_OPENGL`. They do not depend on which Qt modules are available for
building the library.

It creates:

- Unix: `qwt-<version-string><suffix>-src.tar.gz`
- Windows: `qwt-<version-string><suffix>-src.zip`

`<suffix>` comes from `QWT_VERSION_SUFFIX` (default empty); pass e.g.
`-DQWT_VERSION_SUFFIX=` or `-DQWT_VERSION_SUFFIX=-rc1` on the command line
when creating the archive.

The archive contains `src/` (library sources, public and private headers, the
generated `qwt_export.h`), `classincludes/` (generated forwarding headers) and
`COPYING`. It does not contain the CMake build system, examples, playground,
tests, documentation sources or generated documentation. For embedding, the
application's own build system is used and the required preprocessor defines
must be set according to `qwt_export.h` (for example `QWT_STATIC_DEFINE` for a
static build).
