#include "control_law.h"
#include "eigen3/Eigen/Eigen"
#include <chrono>
#include <ctime>
#include <eigen3/Eigen/src/Core/Matrix.h>
#include <optional>

namespace control {

template <size_t InputSize, size_t OutputSize>
class PIDControlLaw : public AbstractControlLaw {
    using ControlMatrix = Eigen::Matrix<double, InputSize, OutputSize>;
    using InputVector = Eigen::Matrix<double, InputSize, 1>;
    using OutputVector = Eigen::Matrix<double, OutputSize, 1>;

  public:
    PIDControlLaw(ControlMatrix Kp, ControlMatrix Ki, ControlMatrix Kd);

    void setKpTerm(size_t i, size_t j, double value) {
        static_assert(i >= 0 && i < InputSize && j >= 0 && j < OutputSize);
        m_Kp(i, j) = value;
    }
    void setKiTerm(size_t i, size_t j, double value) {

        static_assert(i >= 0 && i < InputSize && j >= 0 && j < OutputSize);
        m_Ki(i, j) = value;
    }
    void setKdTerm(size_t i, size_t j, double value) {
        static_assert(i >= 0 && i < InputSize && j >= 0 && j < OutputSize);
        m_Kd(i, j) = value;
    }

    void setLastTimepoint(std::chrono::system_clock::time_point lastTimepoint) {
        m_lastTimepoint = lastTimepoint;
    }

    ControlMatrix Kp() { return m_Kp; }
    ControlMatrix Ki() { return m_Ki; };
    ControlMatrix Kd() { return m_Kd; };
    std::optional<std::chrono::system_clock::time_point> lastTimepoint() {
        return m_lastTimepoint;
    };

    void step() {
        auto timeIncrement =
            (m_lastTimepoint.value() - m_lastLastTimepoint.value()).count();

        auto diff = m_inputValue - m_refValue;
        m_integratalTerm += diff * timeIncrement;
        auto derivativeTerm = diff / timeIncrement;

        m_lastOutput =
            m_Kp * diff + m_Ki * m_integratalTerm + m_Kd * derivativeTerm;
    };

    std::optional<OutputVector> lastOutput() { return m_lastOutput; }

  private:
    ControlMatrix m_Kp;
    ControlMatrix m_Ki;
    ControlMatrix m_Kd;

    std::optional<InputVector> m_inputValue;
    std::optional<InputVector> m_refValue;
    std::optional<InputVector> m_integratalTerm;
    std::optional<OutputVector> m_lastOutput;
    std::optional<std::chrono::system_clock::time_point> m_lastTimepoint;
    std::optional<std::chrono::system_clock::time_point> m_lastLastTimepoint;
};
} // namespace control
