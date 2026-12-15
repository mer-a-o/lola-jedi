/*
 * (C) Copyright 2026 UCAR
 *
 * This software is licensed under the terms of the Apache Licence Version 2.0
 * which can be obtained at http://www.apache.org/licenses/LICENSE-2.0.
 */

#pragma once

#include "mist/base/ModelData.h"
#include "mist/utils/VaderConstants.h"
#include "mist/utils/VaderCookbook.h"

namespace lola {

// mist no longer provides a default vader cookbook or constants: each model declares them on its
// own ModelData. LOLA reads GEOS/MERRA-2 fields on the GEOS 72-level hybrid sigma-pressure
// coordinate (ak/bk in the geometry YAML), so it uses mist's atmosphere starter cookbook with the
// hybrid sigma-pressure add-on (air_pressure_levels, air_pressure_at_surface, ...).
//
// LOLA has no model code of its own, so it uses mist's generic constants. Replace these with the
// GEOS constants (MAPL_GRAV, MAPL_RGAS, ...) if exact agreement with GEOS diagnostics is needed.
class ModelData : public mist::ModelData {
 public:
  using mist::ModelData::ModelData;

  mist::VaderCookbook vaderCookbook() const override {
    return mist::mergeCookbooks(
        {mist::cookbooks::atmosphereCore(), mist::cookbooks::hybridSigmaPressure()});
  }
  mist::VaderConstants vaderConstants() const override { return mist::constants::generic(); }
};

}  // namespace lola
