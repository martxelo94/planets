#ifndef INPUT_DEVICE_HPP
#define INPUT_DEVICE_HPP

#include <bitset>
#include <cassert>

namespace Engine {
template <unsigned LOW_BOUND, unsigned HIGH_BOUND> class InputDevice {
public:
  enum KeyState : bool { up = false, triggered = true };

protected:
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
  bool Up(unsigned keycode) const{
    return !Pressed(keycode);
  }
  bool Released(unsigned keycode) const {
    assert(keycode >= LOW_BOUND);
    assert(keycode <= HIGH_BOUND);
    keycode -= LOW_BOUND;
    if (deviceCurr[keycode] == false && devicePrev[keycode] == true)
      return true;
    return false;
  }
};

} // namespace Engine

#endif