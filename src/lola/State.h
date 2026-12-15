/*
 * (C) Copyright 2026 UCAR
 *
 * This software is licensed under the terms of the Apache Licence Version 2.0
 * which can be obtained at http://www.apache.org/licenses/LICENSE-2.0.
 */

#pragma once

#include "mist/base/State.h"

namespace eckit {
class Configuration;
}  // namespace eckit

namespace mist {
class Geometry;
}  // namespace mist

namespace lola {

class Increment;

class State : public mist::State {
 public:
  // Constructor with file I/O — reads from MERRA-2 NetCDF if "filepath" is present in config
  State(const mist::Geometry &, const eckit::Configuration &);

  // All other constructors (Geometry+Variables+DateTime, interpolating, copy) from base
  using mist::State::State;

  void read(const eckit::Configuration & config);
  void write(const eckit::Configuration & config) const;

  State & operator+=(const Increment &);
};

}  // namespace lola
