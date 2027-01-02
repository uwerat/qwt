# Changelog {#qwt_changelog}

All notable changes to this project will be documented in this file.

## [Unreleased]

### Requirements

- Qt 5.6 or later is now required.

  Qt 5.6 is considered relevant because it is
  the latest version released under LGPL v2.

- A C++11-compliant compiler is now required.

### Added

- `qwtHypot()` and `qwtEuclideanDistance()` math helpers in
  `qwt_math_utils.h`.

  `qwtHypot()` provides a fast Euclidean norm implementation based on
  `std::sqrt( x * x + y * y )`. Unlike `std::hypot()` it does not guard
  against overflow or underflow for extreme values, but avoids the
  overhead of the standard implementation in performance-critical code.

  `qwtEuclideanDistance()` provides distance helpers for coordinates and
  points based on `qwtHypot()`.

### Changed

- cmake

  The qmake build system has been replaced by cmake

- `QwtDate`:

  The QwtDate classes now use `QTimeZone`, which also affects their
  public API.

  Several workarounds related to time representation could be removed
  because `QDateTime` has been using `qint64` since Qt 5.

- The Qwt API now uses `qwtsizetype` instead of `size_t` and `int`
  in several places. `qwtsizetype` is an alias for `qsizetype` in Qt 6.

  With Qt 6, the Qt container classes switched from `int` to `qsizetype`,
  a signed 64-bit integer type. This change also affects the Qwt API,
  where `qsizetype` is now used for container sizes and indices.

  As `qsizetype` is not available in Qt 5, Qwt introduces `qwtsizetype`
  as a compatibility type.

  Note that Qt 5 containers cannot handle indices beyond `INT_MAX`.
  Application code has to take care of this limitation.

  This change also affects the API of several virtual methods.
  Derived classes overriding these methods need to adjust their
  implementations accordingly.

- `QwtPlotAbstractBarChart` has been replaced by `QwtPlotBarChartLayout`.

  This simplifies the `QwtPlotItem` inheritance hierarchy for
  `QwtPlotBarChart` and `QwtPlotMultiBarChart`.

- `QwtPlotItem` and `QwtPolarItem` now use `UpdateFlags` for update
  notifications.

  `itemChanged()` and `legendChanged()` were replaced by
  `virtual void itemChanged( UpdateFlags flags )`.

  Code overriding or calling the old notification methods must be updated.

- Qt meta-object support has been extended and improved for all Qwt classes.

  Plot and polar items are now `Q_GADGET` classes exposing properties,
  enums and flags through the meta-object system. Aggregate accessors for
  display modes, magnitude modes, legend attributes, grid and paint
  attributes were added where needed.

- `QwtScaleMap` now uses shared ownership for its `QwtTransform`.

  Copying a `QwtScaleMap` shares the transformation instead of cloning it
  via `QwtTransform::copy()`. The built-in transformations are immutable,
  so copies can safely share the same instance.

- `QwtPlotVectorField`

  - `magnitudeRange()` returns the range, that is used for the color map
    lookups. When no valid range has been assigned, this is the range of
    the magnitudes of the samples - instead of an invalid interval.

  - A `QwtLinearColorMap` is used by default. Enabling `MagnitudeAsColor`
    without having assigned a color map no longer results in an empty plot.

  - `setIndicatorOrigin()` now triggers an update of the plot.

- `QwtSeriesStore::swapData()` now calls `dataChanged()` when the series is
  replaced, so that caches and plot items depending on the series are updated.

### Removed

- `QwtPlotGLCanvas` and `QwtPlotAbstractGLCanvas` have been removed.

  `QOpenGLWidget` was introduced in Qt 5.4 as the successor to `QGLWidget`,
  making it unnecessary to maintain canvas implementations for both backends.
  The functionality of `QwtPlotAbstractGLCanvas` has been merged
  into `QwtPlotOpenGLCanvas`.

- QwtSystemClock removed

  Use QElapsedTimer  instead

- The Qwt 6.1 compatibility API has been removed.

- The following helpers and fallback definitions have been removed
  from `qwt_math.h`:

  - `qwtFloor` and `qwtCeil`; use `qFloor` and `qCeil` instead.
  - Fallback definitions for `M_PI`.

- C++11 compatibility macros have been removed from `qwt_global.h`.

  `QWT_CONSTEXPR`, `QWT_OVERRIDE` and `QWT_FINAL` can now be replaced
  by the corresponding C++11 keywords `constexpr`, `override` and `final`.
