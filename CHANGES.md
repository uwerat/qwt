# Changelog {#qwt_changelog}

All notable changes to this project will be documented in this file.

## [Unreleased]

### Requirements

- Qt 5.6 or later is now required.

  Qt 5.6 is considered relevant because it is
  the latest version released under LGPL v2.

- A C++11-compliant compiler is now required.

### Changed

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

- Qt meta-object support was exended/imoroved for all Qwt classes

- `QwtScaleMap` now uses shared ownership for its `QwtTransform`.

  Copying a `QwtScaleMap` shares the transformation instead of cloning it
  via `QwtTransform::copy()`. The built-in transformations are immutable,
  so copies can safely share the same instance.


### Removed

- The `setPen( const QColor&, ... )` overloads have been removed.

  `QColor` implicitly converts to `QPen`, which creates a non-cosmetic pen
  with width 1 since Qt 5, while it was a cosmetic pen with widt 0 before.
  The overloads had been introduced to avoid running into incompatibilities
  when calling setPen( QColor( Qt::red ) ).
  
  To find all affected calls in the application code you can
  define `QWT_DELETE_LEGACY_PEN_OVERLOADS` to turn `QColor` calls into
  compile errors. Use `QPen( color, 0, ... )` explicitly for a cosmetic pen.

- `QwtPlotGLCanvas` and `QwtPlotAbstractGLCanvas` have been removed.

  `QOpenGLWidget` was introduced in Qt 5.4 as the successor to `QGLWidget`,
  making it unnecessary to maintain canvas implementations for both backends.
  The functionality of `QwtPlotAbstractGLCanvas` has been merged
  into `QwtPlotOpenGLCanvas`.

- The Qwt 6.1 compatibility API has been removed.

- The following helpers and fallback definitions have been removed
  from `qwt_math.h`:

  - `qwtFloor` and `qwtCeil`; use `qFloor` and `qCeil` instead.
  - Fallback definitions for `M_PI`.

- C++11 compatibility macros have been removed from `qwt_global.h`.

  `QWT_CONSTEXPR`, `QWT_OVERRIDE` and `QWT_FINAL` can now be replaced
  by the corresponding C++11 keywords `constexpr`, `override` and `final`.
