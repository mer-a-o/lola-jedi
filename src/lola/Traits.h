/*
 * (C) Copyright 2026 UCAR
 *
 * This software is licensed under the terms of the Apache Licence Version 2.0
 * which can be obtained at http://www.apache.org/licenses/LICENSE-2.0.
 */

#pragma once

#include <string>

#include "lola/Increment.h"
#include "lola/LinearModel.h"
#include "lola/ModelData.h"
#include "lola/State.h"
#include "mist/base/ErrorCovariance.h"
#include "mist/base/Geometry.h"
#include "mist/base/GeometryIterator.h"
#include "mist/base/LinearVariableChange.h"
#include "mist/base/ModelAuxControl.h"
#include "mist/base/ModelAuxCovariance.h"
#include "mist/base/ModelAuxIncrement.h"
#include "mist/base/VariableChange.h"
#include "oops/generic/UnstructuredInterpolator.h"

namespace lola {

struct Traits {
 public:
  static std::string name() { return "LOLA"; }
  static std::string nameCovar() { return "mist::ErrorCovariance::Identity"; }

  using Covariance           = mist::ErrorCovariance;
  using Geometry             = mist::Geometry;
  using GeometryIterator     = mist::GeometryIterator;
  using Increment            = lola::Increment;
  using LinearModel          = lola::LinearModel;
  using LinearVariableChange = mist::LinearVariableChangeFor<lola::ModelData>;
  using LocalInterpolator    = oops::UnstructuredInterpolator;
  using ModelAuxControl      = mist::ModelAuxControl;
  using ModelAuxCovariance   = mist::ModelAuxCovariance;
  using ModelAuxIncrement    = mist::ModelAuxIncrement;
  using ModelData            = lola::ModelData;
  using State                = lola::State;
  using VariableChange       = mist::VariableChangeFor<lola::ModelData>;

  // LOLA has no forecast model of its own: oops always registers the generic "Identity" and
  // "PseudoModel" models, which is all LOLA uses (set "name: PseudoModel" in the model YAML).
  static void registerModels() {}
  static void registerNorms() {}
};

}  // namespace lola
