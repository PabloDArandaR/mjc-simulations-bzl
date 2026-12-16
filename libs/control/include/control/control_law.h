
namespace control {
struct ControlInput {};

class AbstractControlLaw {
  public:
    virtual void step() = 0;
};
} // namespace control
