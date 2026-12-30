# Installing Qwt {#qwtinstall}

\tableofcontents

## Introduction {#INTRODUCTION}

> **Note**
>
> This installation guide applies to Qwt 6.4 and later. For earlier
> Qwt versions use the installation instructions included in the
> respective packages.

Two common ways to integrate Qwt into a project are:

- Copy the Qwt class sources into the project tree and build them together
  with the application code using the build system of the project.
- Build and install Qwt, then build the project against the installed
  version.

Detailed build options, version handling and maintainer workflows are
described in the [Qwt CMake Reference](cmake.md).

## Embedding Qwt Sources {#COPY_SOURCES}

This approach embeds the Qwt class sources in the project tree and builds
them together with the application code using the project's build system.
It requires the generated files classincludes and qwt_export.h.

Use an already created source archive (`qwt-<version>-src.tar.gz` on Unix,
`qwt-<version>-src.zip` on Windows). Creation of this archive with the
`source_archive` target is described in the
[Qwt CMake Reference](cmake.md).

The archive contains the Qwt library sources, public and private headers,
the generated `qwt_export.h`, the class forwarding headers and `COPYING`,
but no CMake build system, examples, tests, documentation sources or
generated documentation. To use it, proceed as follows:

1. Unpack the archive.
1. Add the sources under `src/` to the project tree.
1. If the class forwarding headers from `classincludes/` are used, copy them
   to the project tree.
1. Add `src/` and, when used, `classincludes/` to the include path of the
   project.
1. Build the sources with the build system of the application; it does not
   have to be CMake.
1. Set preprocessor defines according to `qwt_export.h` if required by the
   build environment (for example `QWT_STATIC_DEFINE` for a static build).

> **Note**
>
> When embedding Qwt sources, observe the Qwt License terms in `COPYING` and
> preserve the copyright and license notices in the source files.

## Building and Installing Qwt {#BUILD_AND_INSTALL}

### Obtaining the Sources {#SOURCES}

| Source | How to obtain | Documentation |
|---|---|---|
| Official Releases | [Qwt releases page](https://github.com/uwerat/qwt/releases) | Already included |
| Git Branch | `git clone https://github.com/uwerat/qwt.git qwt`<br>`cd qwt`<br>`git checkout <branch-or-tag>` | Generate locally as described in [Documentation](#DOCUMENTATION) |
| Custom Release (using GitHub Actions) | - Fork the repository (or use an existing fork).<br>- Open **Actions → Qwt Release Archive → Run workflow** and choose the desired `ref` and `version_suffix` (default empty for a final release, or e.g. `-rc1` or `-dev`; useful for packaging a specific branch or commit without installing documentation tools locally).<br>- Download the generated archive from the workflow run (artifact `qwt-release-archive`). | Already included |

### Requirements {#REQUIREMENTS}

Building the Qwt library requires CMake 3.16 or newer and Qt 5.6 or newer.
Qt 5 is built with C++11, Qt 6 requires C++17. Generating the documentation
additionally requires Doxygen (and `qhelpgenerator` for `.qch`). For
documentation or release archives without building the library, Qt is not
required when configuring with `-DQWT_ENABLE_LIBRARY=OFF` and
`-DQWT_ENABLE_DESIGNER=OFF`.

### Configuration {#CONFIGURATION}

The following examples assume that the Qwt source directory `<qwtdir>` was
obtained as described in [Obtaining the Sources](#SOURCES). Replace
`<qwtdir>` with the path to the source directory.

Build Qwt out of source (shadow build) in a separate directory, so the
source tree stays clean:

```
mkdir qwt-build
cd qwt-build
cmake <qwtdir>
```

All further configuration options are passed to this configure command.
The build and installation steps are run in the same build directory.

By default CMake builds a static Qwt library (`BUILD_SHARED_LIBS` is `OFF`
unless specified). To build a shared library instead:

```
cmake <qwtdir> -DBUILD_SHARED_LIBS=ON
```

Make sure that `CMAKE_PREFIX_PATH` points to the Qt installation that should
be used, or pass it with `-DCMAKE_PREFIX_PATH=/path/to/Qt`.

The Qt Creator can be used as a graphical frontend for CMake, but the
following instructions use the command line.

Platform notes:

- **Unix-like systems:** CMake uses the default generator (usually Unix
  Makefiles) unless `-G Ninja` is specified. For single-configuration
  generators the build type defaults to `Release`; it can be changed with
  `-DCMAKE_BUILD_TYPE=Debug` or another CMake build type.
- **Windows:** The Qt packages offer a command line environment with all
  tools and Qt directories configured, for example the "Qt Command Prompt".
  Alternatively configure the environment with the MSVC developer tools and
  add CMake and Ninja (or use the Visual Studio generator) to `PATH`. With
  Ninja the build uses the default `Release` configuration; with a
  multi-configuration generator such as Visual Studio, the configuration is
  selected during the build and install step. For MinGW use the corresponding
  Qt toolchain and generator instead.

All enabled components are copied to an installation directory that is
configurable with `CMAKE_INSTALL_PREFIX`. Its default setting is:

- Windows:
  `C:/Qwt-$(QWTVERSION)`
- Unix-like systems:
  `/usr/local/qwt-$(QWTVERSION)`

`$(QWTVERSION)` denotes the base Qwt version (`QWT_VERSION_STRING`, for
example `6.4.0`) plus the package suffix (`QWT_VERSION_SUFFIX`, empty by
default; `-rcN` for release candidates or `-dev` for development snapshots).

For the rest of the document this install path is written as
`${QWT_ROOT}` and needs to be replaced by the real path in all commands
below.

The installation prefix is set with `CMAKE_INSTALL_PREFIX`, optionally
together with other options such as a shared build:

```
cmake <qwtdir> \
    -DCMAKE_INSTALL_PREFIX=${QWT_ROOT} \
    -DBUILD_SHARED_LIBS=ON
```

All available build options, component selections, sanitizer builds,
static builds, unity builds and macOS framework builds are described in the
[Qwt CMake Reference](cmake.md).

Removing `qwt-build` and the installation directory restores the previous
state of the system. The installation does not modify the system other than
copying files to the installation directory.

### Build {#BUILD}

Build Qwt in the configured build directory:

```
cmake --build .
```

For multi-configuration generators (such as Visual Studio), select the
configuration explicitly:

```
cmake --build . --config Release
```

### Installation {#INSTALLATION}

A proper Qwt installation contains the following components:

| Component | Installed location | Condition |
|---|---|---|
| Headers and class forwarding headers | `include/` | `QWT_ENABLE_LIBRARY` |
| Qwt library | `lib/` | `QWT_ENABLE_LIBRARY` |
| CMake package configuration | `lib/cmake/Qwt/` | `QWT_ENABLE_LIBRARY` |
| pkg-config file | `lib/pkgconfig/` | `QWT_ENABLE_PKGCONFIG` (Unix default: `ON`) |
| qmake feature file | `features/qwt.prf` | `QWT_ENABLE_QMAKE_FEATURE` |
| Designer plugin | `plugins/designer/` | `QWT_ENABLE_DESIGNER` |
| Documentation | `doc/` | `QWT_INSTALL_DOC_HTML` / `QWT_INSTALL_DOC_MAN` |

With `QWT_ENABLE_LIBRARY=OFF`, only separately enabled components
(such as the self-contained Designer plugin) and documentation are installed.
`QWT_ENABLE_DESIGNER_SELF_CONTAINED` is forced to `ON` in this mode.

Install Qwt from the build directory:

```
cmake --install .
```

For multi-configuration generators, specify the configuration:

```
cmake --install . --config Release
```

The install prefix can be overridden for a single install step:

```
cmake --install . --prefix <install-dir>
```

### Documentation {#DOCUMENTATION}

HTML documentation, man pages and Qt compressed help are generated with
Doxygen through the explicit targets `doc`, `doc_man` and `doc_qch`. They are
not part of the default build and do not require compiling Qwt. A Doxygen
installation is required; `doc_qch` additionally requires Qt's
`qhelpgenerator`:

```
cmake --build . --target doc
cmake --build . --target doc_man
cmake --build . --target doc_qch
```

Generated HTML is written to `doc/html`, the man pages to `doc/man` and the
Qt compressed help file to `doc/qwt-$(QWTVERSION).qch` in the build directory.
When `cmake --install` is run, the enabled documentation is installed below
`${QWT_ROOT}/doc`:

- `QWT_INSTALL_DOC_HTML` (default `ON`) installs `doc/html`.
- `QWT_INSTALL_DOC_MAN` (default `OFF`, Unix only) installs `doc/man`.

The `.qch` file is not controlled by these install options; it is available
in the build directory and included in release archives when
`qhelpgenerator` is available.

If the documentation has not been generated in the build directory,
pre-generated files in the source tree are installed instead. Prerequisite
for installing `doc/html` with `QWT_INSTALL_DOC_HTML` is therefore that
`doc/html` exists either in the build directory or in the source tree. If
neither exists, generate it first with:

```
cmake --build . --target doc
```

or disable `QWT_INSTALL_DOC_HTML`. Further details on the documentation
build are available in the [Qwt CMake Reference](cmake.md).

## Using Installed Qwt {#INTEGRATION}

### CMake {#USE_CMAKE}

A CMake application can load the installed package configuration and link
against the imported target `Qwt::Qwt`:

```
find_package(Qwt CONFIG REQUIRED)

target_link_libraries(myapp PRIVATE Qwt::Qwt)
```

CMake finds the package if `${QWT_ROOT}` is part of `CMAKE_PREFIX_PATH`:

```
cmake -S . -B build -DCMAKE_PREFIX_PATH="${QWT_ROOT};/path/to/Qt"
```

The target `Qwt::Qwt` carries all required include directories, link
dependencies and compile definitions (for example `QWT_NO_SVG` or
`QWT_NO_OPENGL` when the corresponding feature was disabled at build time).

On Unix platforms it is possible to link a runtime path into the
executable, so that the location of the Qwt libraries can be found without
having to configure a runtime environment. This can be done with the CMake
properties `INSTALL_RPATH` and `CMAKE_INSTALL_RPATH_USE_LINK_PATH` or with
the corresponding linker options.

### pkg-config {#USE_PKGCONFIG}

Applications using pkg-config can query the installed file instead:

```
pkg-config --cflags --libs Qt6Qwt6
```

### qmake {#USE_QMAKE}

qmake applications can include the installed feature file directly:

```
include(${QWT_ROOT}/features/qwt.prf)
```

Alternatively, add `${QWT_ROOT}/features` to `QMAKEFEATURES` and enable Qwt
in the project file:

```
CONFIG += qwt
```

## Running a Qwt Application {#RUNAPP}

When using Qwt as a shared library, the dynamic linker (or DLL loader on
Windows) has to find the Qwt library at runtime. If the installation
directory is not part of the default library search path, one of the
following mechanisms can be used.

### Windows {#RUNWINDOWS}

The Qwt DLL can be deployed in several ways:

- Copy the Qwt DLL next to the application executable. This is usually the
  simplest option and does not require modifying the system environment.
- Add the Qwt library directory to the `PATH` variable. The change can be
  made permanently in the system settings, or temporarily for the current
  command prompt:

  ```bat
  set "PATH=%PATH%;${QWT_ROOT}\lib"
  ```

Qt's own runtime DLLs and plugins must also be available to the
application, for example by deploying them with `windeployqt`.

### GNU/Linux {#RUNLINUX}

Options for locating the Qwt shared library:

- Add the Qwt library directory to the dynamic linker configuration, for
  example in `/etc/ld.so.conf.d/qwt.conf`, and update the cache:

  ```bash
  echo "${QWT_ROOT}/lib" | sudo tee /etc/ld.so.conf.d/qwt.conf
  sudo ldconfig
  ```

- Set `LD_LIBRARY_PATH` temporarily for testing or development:

  ```bash
  export LD_LIBRARY_PATH="${QWT_ROOT}/lib${LD_LIBRARY_PATH:+:$LD_LIBRARY_PATH}"
  ```

  Note that `LD_LIBRARY_PATH` is ignored for setuid programs and is usually
  not recommended for production deployments.

- Link the application with an RPATH/RUNPATH, for example using the CMake
  properties `INSTALL_RPATH` and `CMAKE_INSTALL_RPATH_USE_LINK_PATH` as
  described in [CMake](#USE_CMAKE).

The configured library path can be checked with `ldd`:

```bash
ldd <application>
```

### macOS {#RUNMACOS}

On macOS, use an `@rpath`/`RPATH` entry, the Qwt framework, or a library
path relative to the application bundle. Copying the dynamic library into
the application bundle and referencing it through `@rpath` is the usual
deployment approach. `DYLD_LIBRARY_PATH` can be used temporarily for
testing, but it is restricted by system integrity protections and is not a
good production deployment mechanism.

The linked library path can be inspected with:

```bash
otool -L <application>
```

## Designer Plugin and Online Help {#DESIGNER_HELP}

### Designer plugin {#USEPLUGIN}

The Designer plugin and the corresponding Qwt library (if the plugin has
not been built self-contained) have to be compatible with the Qt version of
the application loading it (usually the Qt Creator) – which is often a
different version than the Qt libraries used to build your application. For
example, on Windows the Qt Creator is usually built with a MSVC compiler,
even if included in a MinGW package.

To help Qt Designer/Creator locate the Qwt Designer plugin, set the
environment variable `QT_PLUGIN_PATH`, modify `qt.conf`, or install the
plugin to one of the application default paths.

The Qt documentation explains all options in detail:

- <https://doc.qt.io/qt/deployment-plugins.html>
- <https://doc.qt.io/qtcreator/adding-plugins.html>

For example, on a Linux system you could add the following lines to
`.bashrc`:

```
QT_PLUGIN_PATH="${QWT_ROOT}/plugins:$QT_PLUGIN_PATH"
export QT_PLUGIN_PATH
```

When the plugin has not been built including the Qwt library (see
`QWT_ENABLE_DESIGNER_SELF_CONTAINED`), Qt Designer/Creator also needs to
locate the Qwt libraries. On Unix systems the path to the installed library
is compiled into the plugin (see rpath, ldd), but on Windows the Qt Creator
needs to be configured (see [Running a Qwt Application](#RUNAPP)) in the
same way as for any application using Qwt.

In case of problems the diagnostics of Qt Creator and Designer are very
limited (usually none), but setting the environment variable
`QT_DEBUG_PLUGINS` might help. In the Qt Creator it is possible to check
which plugins were loaded successfully and for certain problems it also
lists those that were recognized but failed
(*Tools > Form Editor > About Qt Designer Plugins*).

### Online Help {#USEHELP}

The Qwt class documentation can be loaded into the Qt Creator:

- open the settings dialog from the *Tools->Options* menu
- raise the tab "Help->Documentation"
- press the *Add* button and select `qwt-$(QWTVERSION).qch` (generated with
  `doc_qch` or included in a release archive)

Now the context-sensitive help (*F1*) works for Qwt classes.

For browsing the documentation in the Qt Assistant:

- open the settings dialog from the *Edit->Preferences* menu
- raise the tab *Documentation*
- press the *Add* button and select `qwt-$(QWTVERSION).qch` (generated with
  `doc_qch` or included in a release archive)
