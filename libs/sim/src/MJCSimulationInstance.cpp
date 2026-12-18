#include <chrono>
#include <filesystem>
#include <iostream>
#include <memory>
#include <mujoco/mjdata.h>
#include <mujoco/mjmodel.h>
#include <sim/MJCSimulationInstance.h>
#include <string>

#include <mujoco/mujoco.h>

namespace sim {

struct MJCSimulationInstance::Impl {

    mjModel *m_model;
    mjData *m_data;
    mjOption *m_option;
};

MJCSimulationInstance::MJCSimulationInstance(std::string scene)
    : m_impl(std::make_unique<MJCSimulationInstance::Impl>()) {
    char error[1024];
    int errorsz = 1024;
    m_impl->m_model = mj_loadXML(scene.data(), NULL, error, errorsz);
    if (!m_impl->m_model) {
        std::cout << "unable to load file  with error: " << error << std::endl;
        return;
    }
    m_impl->m_data = mj_makeData(m_impl->m_model);
    m_impl->m_option = &(m_impl->m_model->opt);
};

MJCSimulationInstance::~MJCSimulationInstance() { cleanup(); };

void MJCSimulationInstance::run(common::TimeNS duration) {
    size_t nSteps =
        std::chrono::duration_cast<std::chrono::seconds>(duration).count() /
        m_impl->m_model->opt.timestep;
    for (size_t i{0}; i < nSteps; ++i) {
        mj_step1(m_impl->m_model, m_impl->m_data);

        // HANDLE THE CONTROL PART BEFORE STEP 2

        mj_step2(m_impl->m_model, m_impl->m_data);
    }
};

void MJCSimulationInstance::cleanup() {
    if (m_impl->m_data != nullptr)
        delete m_impl->m_data;
    if (m_impl->m_model != nullptr)
        delete m_impl->m_model;
};

void MJCSimulationInstance::adjustTimestep(common::TimeNS step) {

    if (m_impl) {
        if (m_impl->m_model) {
            m_impl->m_model->opt.timestep =
                std::chrono::duration_cast<std::chrono::seconds>(step).count();
        }
    }
}

size_t MJCSimulationInstance::numberOfBodies() {
    if (m_impl)
        if (m_impl->m_model && m_impl->m_data && m_impl->m_option)
            return m_impl->m_model->nbody;
    return 0;
}

bool MJCSimulationInstance::isSimulationReady() {
    if (m_impl)
        if (m_impl->m_model && m_impl->m_data && m_impl->m_option)
            return true;

    return false;
}

int *MJCSimulationInstance::nameOfBodiesPtrs() {
    if (isSimulationReady()) {
        return m_impl->m_model->name_bodyadr;
    }

    return nullptr;
}

void MJCSimulationInstance::printAllBodyNames() {
    if (!isSimulationReady())
        return;
    for (size_t id{0}; numberOfBodies(); ++id) {
        auto name = mj_id2name(m_impl->m_model, mjOBJ_BODY, id);
        std::cout << "Name of body " << id << " is: " << name << std::endl;
    }
}

} // namespace sim
