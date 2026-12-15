/*
 * (C) Copyright 2026 UCAR
 *
 * This software is licensed under the terms of the Apache Licence Version 2.0
 * which can be obtained at http://www.apache.org/licenses/LICENSE-2.0.
 */

#include "lola/Increment.h"

#include "atlas/field/FieldSet.h"
#include "eckit/config/Configuration.h"
#include "eckit/exception/Exceptions.h"
#include "lola/IOUtils.h"
#include "mist/base/Geometry.h"
#include "oops/base/Variables.h"
#include "oops/util/DateTime.h"
#include "oops/util/FieldSetHelpers.h"
#include "oops/util/Logger.h"

namespace lola {

void Increment::read(const eckit::Configuration & config) {
  oops::Log::trace() << "lola::Increment::read starting" << std::endl;
  for (const auto & var : variables()) {
    ASSERT(var.getLevels() != -1);
  }
  atlas::FieldSet fset;
  readFieldSetMapped(geometryData().comm(), geometryData().functionSpace(), variables(), config,
                     fset);
  fields_.fromFieldSet(fset);
  oops::Log::trace() << "lola::Increment::read done" << std::endl;
}

void Increment::write(const eckit::Configuration & config) const {
  oops::Log::trace() << "lola::Increment::write starting" << std::endl;
  util::writeFieldSet(geometryData().comm(), config, fields_.fieldSet());
  // util::writeFieldSet writes the gathered file on rank 0 only and does not barrier; without this
  // barrier the other ranks can race ahead into a subsequent read() of the same file.
  geometryData().comm().barrier();
  oops::Log::trace() << "lola::Increment::write done" << std::endl;
}

}  // namespace lola
