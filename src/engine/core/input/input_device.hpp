#ifndef INPUT_DEVICE_HPP
#define INPUT_DEVICE_HPP

#include <bitset>
#include <cassert>

namespace Engine{
    template <unsigned LOW_BOUND, unsigned HIGH_BOUND> struct InputDevice {
protected:
enum class KeyState : bool { up = false, triggered = true };

  std::bitset<HIGH_BOUND - LOW_BOUND> devicePrev;
  std::bitset<HIGH_BOUND - LOW_BOUND> deviceCurr;
  inline void set(unsigned vr_keycode, KeyState val) {
    deviceCurr.set(vr_keycode - LOW_BOUND, (bool)val);
  }

public:
  void Initialize() {
    devicePrev.reset();
    deviceCurr.reset();
  }
  void Free() {}
  void Update() {
    devicePrev = deviceCurr;
    assert(devicePrev == deviceCurr);
  }
  bool Triggered(unsigned keycode) const {
    assert(keycode >= LOW_BOUND);
    assert(keycode <= HIGH_BOUND);
    keycode -= LOW_BOUND;
    if (deviceCurr[keycode] == true && devicePrev[keycode] == false)
      return true;
    return false;
  }
  bool Pressed(unsigned keycode) const {
    assert(keycode >= LOW_BOUND);
    assert(keycode <= HIGH_BOUND);
    keycode -= LOW_BOUND;
    if (deviceCurr[keycode] == true && devicePrev[keycode] == true)
      return true;
    return false;
  }
  bool Released(unsigned keycode) const {
    assert(keycode >= LOW_BOUND);
    assert(keycode <= HIGH_BOUND);
    keycode -= LOW_BOUND;
    if (deviceCurr[keycode] == false && devicePrev[keycode] == true)
      return true;
    return false;
  }

  friend void keyboard_callback(GLFWwindow *window, int key, int scancode,
                                int action, int mods);
};

}

#endif