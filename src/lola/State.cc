/*
 * (C) Copyright 2026 UCAR
 *
 * This software is licensed under the terms of the Apache Licence Version 2.0
 * which can be obtained at http://www.apache.org/licenses/LICENSE-2.0.
 */

#include "lola/State.h"

#include "atlas/field/FieldSet.h"
#include "eckit/config/Configuration.h"
#include "eckit/exception/Exceptions.h"
#include "lola/IOUtils.h"
#include "lola/Increment.h"
#include "mist/base/Geometry.h"
#include "oops/base/Variables.h"
#include "oops/util/DateTime.h"
#include "oops/util/FieldSetHelpers.h"
#include "oops/util/Logger.h"

namespace lola {

State::State(const mist::Geometry & geom, const eckit::Configuration & config)
    : mist::State(geom,
                  oops::Variables(config, "variables"),
                  util::DateTime(config.getString("date")),
                  false) {
  oops::Log::trace() << "lola::State::State from config starting" << std::endl;
  if (config.has("filepath")) {
    read(config);
  }
  oops::Log::trace() << "lola::State::State from config done" << std::endl;
}

void State::read(const eckit::Configuration & config) {
  oops::Log::trace() << "lola::State::read starting" << std::endl;
  for (const auto & var : variables()) {
    ASSERT(var.getLevels() != -1);
  }
  atlas::FieldSet fset;
  readFieldSetMapped(geometryData().comm(), geometryData().functionSpace(), variables(), config,
                     fset);
  fields_.fromFieldSet(fset);
  oops::Log::trace() << "lola::State::read done" << std::endl;
}

void State::write(const eckit::Configuration & config) const {
  oops::Log::trace() << "lola::State::write starting " << this->validTime() << std::endl;
  util::writeFieldSet(geometryData().comm(), config, fields_.fieldSet());
  // util::writeFieldSet writes the gathered file on rank 0 only and does not barrier; without this
  // barrier the other ranks can race ahead into a subsequent read() of the same file.
  geometryData().comm().barrier();
  oops::Log::trace() << "lola::State::write done" << std::endl;
}

State & State::operator+=(const Increment & dx) {
  oops::Log::trace() << "lola::State::operator+= starting" << std::endl;
  // mist no longer provides a default State += Increment. LOLA reads analysed fields and has no
  // balances or bounds of its own to restore, so this only adds the increment's fields.
  addIncrementFields(dx);
  oops::Log::trace() << "lola::State::operator+= done" << std::endl;
  return *this;
}

}  // namespace lola
