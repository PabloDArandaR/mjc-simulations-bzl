#include "sim/MJCGUI.h"
#include <GLFW/glfw3.h>
#include <mujoco/mjdata.h>
#include <mujoco/mjmodel.h>
#include <mujoco/mjrender.h>
#include <mujoco/mjui.h>
#include <mujoco/mjvisualize.h>
#include <mujoco/mujoco.h>

namespace sim {

namespace {
const size_t DEFAULT_BUFFER{2000};
}

MJCGUI::MJCGUI(mjModel *model, mjData *data) : m_model(model), m_data(data) {}

MJCGUI::~MJCGUI() {
    if (m_scene)
        mjv_freeScene(m_scene);
}

void MJCGUI::init() {
    mjv_defaultOption(m_option);
    mjv_defaultPerturb(m_perturb);
    mjv_defaultScene(m_scene);
    mjr_defaultContext(m_context);

    glfwInit();
    GLFWwindow *window = glfwCreateWindow(1200, 900, "MJCGUI", NULL, NULL);
    glfwMakeContextCurrent(window);
    glfwSwapInterval(1);

    mjv_makeScene(m_model, m_scene, DEFAULT_BUFFER);
    mjr_makeContext(m_model, m_context, mjFONTSCALE_100);
}

void MJCGUI::refresh() {}

void MJCGUI::start() {}
void stop() {}

void disable() {}
void enable() {}

} // namespace sim
