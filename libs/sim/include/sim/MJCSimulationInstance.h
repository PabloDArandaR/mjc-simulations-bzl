#pragma once

#include <chrono>
#include <common/time.h>
#include <memory>
#include <sim/model.h>

namespace sim {
/**
 * @class MJCSimulationInstance
 * @brief Serves as an interface with the
 *
 */
class MJCSimulationInstance {
  public:
    MJCSimulationInstance();

    void addModel(Model model);

    void run(common::TimeNS duration, common::TimeNS step);

    void stop();

    void cleanup();

    void adjustTimestep(common::TimeNS step);

  private:
    struct Impl;

    std::unique_ptr<Impl> m_impl;
};
} // namespace sim
