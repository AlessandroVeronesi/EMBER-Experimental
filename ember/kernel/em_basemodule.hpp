#pragma once

#include "em_imodule.hpp"

#include <string>
#include <vector>

namespace ember {

class BaseModule : public IModule {
  private:
    std::string name_;
    std::vector<IObject*> localSaboteurs_;
    std::vector<BaseModule*> submodules_;

  protected:
    explicit BaseModule(const char* name) : name_(name) {
    }

    template <FaultModel FM>
    void registerSaboteur(ISaboteur<FM>& saboteur) {
        localSaboteurs_.push_back(&saboteur);
    }

    void registerSubmodule(BaseModule& submodule) {
        submodules_.push_back(&submodule);
    }

  public:
    const char* id() override {
        return name_.c_str();
    }

    template <FaultModel FM>
    std::vector<ISaboteur<FM>*> getSaboteurs() {
    std::vector<ISaboteur<FM>*> matches;

        for (IObject* object : localSaboteurs_) {
            if (auto* saboteur = dynamic_cast<ISaboteur<FM>*>(object)) {
                matches.push_back(saboteur);
            }
        }

        for (BaseModule* child : submodules_) {
            auto childMatches = child->getSaboteurs<FM>();

            for (ISaboteur<FM>* saboteur : childMatches) {
                matches.push_back(saboteur);
            }
        }

        return matches;
    }
};

} // namespace ember
