#include <chrono>
#include <mujoco/mjdata.h>
#include <mujoco/mjmodel.h>
#include <sim/MJCSimulationInstance.h>

#include <mujoco/mujoco.h>

namespace sim {

struct MJCSimulationInstance::Impl {

    std::unique_ptr<mjModel> m_model;
    std::unique_ptr<mjData> m_data;
};

MJCSimulationInstance::MJCSimulationInstance(){};

void MJCSimulationInstance::addModel(sim::Model model) {};

void MJCSimulationInstance::run(common::TimeNS duration, common::TimeNS step) {
};

void MJCSimulationInstance::cleanup() {
    mj_deleteData(m_impl->m_data.get());
    m_impl->m_data.reset();
    mj_deleteModel(m_impl->m_model.get());
    m_impl->m_model.reset();
};

void MJCSimulationInstance::stop() {};

void MJCSimulationInstance::adjustTimestep(common::TimeNS step) {

    if (m_impl) {
        if (m_impl->m_model) {
            m_impl->m_model->opt.timestep =
                std::chrono::duration_cast<std::chrono::seconds>(step).count();
        }
    }
}

} // namespace sim
