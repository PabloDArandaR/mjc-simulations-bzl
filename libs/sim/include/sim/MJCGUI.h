#include <mujoco/mjmodel.h>
#include <mujoco/mjrender.h>
#include <mujoco/mjvisualize.h>

namespace sim {
class MJCGUI {

  public:
    MJCGUI(mjModel *model, mjData *data);
    ~MJCGUI();

    void init();

    void refresh();
    void start();
    void stop();

    void disable();
    void enable();

  private:
    bool m_enabled;
    mjvScene *m_scene = nullptr;
    mjModel *m_model = nullptr;
    mjData *m_data = nullptr;
    mjvCamera *m_camera = nullptr;
    mjvOption *m_option = nullptr;
    mjvPerturb *m_perturb = nullptr;
    mjrContext *m_context = nullptr;
};
} // namespace sim
