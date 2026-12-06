#pragma once

#include "em_iobject.hpp"
#include "em_concepts.hpp"
#include "em_isaboteur.hpp"

#include <vector>
#include <memory>

namespace ember {

// Primitive Unit Interface
class IModule : public virtual IObject {
  protected:
    IModule() {}

  public:
    // Core Routines
    virtual void update () = 0;
    virtual void eval () = 0;

    template<FaultModel FM>
    auto getSaboteurs() {}

    virtual void reset () = 0;
};



} // namespace ember
