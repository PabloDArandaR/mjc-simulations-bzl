#pragma once

#include <chrono>
#include <common/time.h>
#include <filesystem>
#include <istream>
#include <memory>
#include <mujoco/mjdata.h>
#include <mujoco/mjmodel.h>
#include <sim/model.h>

namespace sim {
/**
 * @class MJCSimulationInstance
 * @brief Serves as an interface with the
 *
 */
class MJCSimulationInstance {
  public:
    MJCSimulationInstance(std::string scene);
    ~MJCSimulationInstance();

    void run(common::TimeNS duration);

    void cleanup();

    void adjustTimestep(common::TimeNS step);

    /// Get the number of bodies of the simulation
    size_t numberOfBodies();

    int *nameOfBodiesPtrs();

    void printAllBodyNames();

  private:
    bool isSimulationReady();

    void startRunningCallback();
    void stopRunningCallback();

    struct Impl;

    std::unique_ptr<Impl> m_impl;
};
} // namespace sim
