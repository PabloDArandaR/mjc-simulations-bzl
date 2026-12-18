#pragma once

#include <eigen3/Eigen/Geometry>
#include <filesystem>
#include <mujoco/mjmodel.h>
#include <vector>

#include <eigen3/Eigen/Core>
namespace sim {
class Model {

  public:
    Model(std::filesystem::path xml_filepath) : m_xmlFilepath(xml_filepath) {}

    void addMesh(std::filesystem::path meshPath) {
        m_meshesFilepath.push_back(meshPath);
    }

    bool checkIntegrity();

    std::filesystem::path getXMLFilepath() { return m_xmlFilepath; };
    std::vector<std::filesystem::path> getXMLMeshes() {
        return m_meshesFilepath;
    };

    mjModel *getMJCModel();

  private:
    std::filesystem::path m_xmlFilepath;
    std::vector<std::filesystem::path> m_meshesFilepath;
    Eigen::Isometry3d m_pose;
};
} // namespace sim
