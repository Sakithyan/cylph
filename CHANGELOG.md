# Changelog

All notable changes to Cylph will be documented in this file.

The format is based on [Keep a Changelog](https://keepachangelog.com/en/1.1.0/),
and this project follows [Semantic Versioning](https://semver.org/).

## [Unreleased]

### Added

- Added `array_slice` to copy a half-open range of an array into a new array.

## [0.1.0] - 2026-12-30

### Added

- Dynamic one-dimensional arrays of `double` values, with indexed access,
  automatic growth when appending, element removal and concatenation.
- Creation of evenly spaced arrays with `array_linspace`.
- Element-wise addition, subtraction, multiplication and division between
  arrays of equal length.
- Addition, subtraction, multiplication and division between an array and
  a scalar.
- Array reductions for sum, mean, minimum and maximum.
- Two-dimensional matrices of `double` values, with access to elements by
  row and column.
- Element-wise addition, subtraction, multiplication and division between
  matrices of the same dimensions.
- Matrix transpose and matrix product.
- Matrix sum and mean along either axis, returning one value per column
  (`axis = 0`) or per row (`axis = 1`).
- Row broadcasting for addition, subtraction, multiplication and division
  between a matrix and an array whose length matches the number of columns.
- Array printing to standard output in a readable format, such as
  `[1, 2.5, 3]`.
- Installation with CMake, through `find_package(cylph)` or `FetchContent`.
- Release archives for Linux and Windows.
