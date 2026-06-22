#ifndef MOUSE_DEVICE_HPP
#define MOUSE_DEVICE_HPP

#include "engine/math/types.hpp"
#include "input_device.hpp"
#include <GLFW/glfw3.h>

namespace Engine {
class Window;
namespace Math {
struct Ray3D;
}

class MouseDevice
    : public InputDevice<GLFW_MOUSE_BUTTON_1, GLFW_MOUSE_BUTTON_LAST> {
private:
    static_assert(KeyState::triggered == GLFW_PRESS);
    static_assert(KeyState::up == GLFW_RELEASE);

    vec2 _scrollOffset = {};     // scroll current offset
    vec2 _prevScrollOffset = {}; // scroll previous offset
    vec2 _scroll = {};           // Specifies scroll motion respect to previous frame
    vec2 _position =
        {};                   // Specifies the mouse position in top-left window coordinates.
    vec2 _prevPosition = {};  // Mouse position the previous frame. Used to
                              // calculate "move".
    vec2 _deltaPosition = {}; // Specifies the mouse movement from the previous
                              // frame to the current frame.
    bool _isOverWindow =
        false; // Specifies whether the mouse is inside the window or not.
public:
    void Init();
    void Free();
    void Update();

    inline const vec2 &GetPosition() const { return _position; }
    inline const vec2 &GetDeltaPosition() const { return _deltaPosition; }
    inline const vec2 &GetScroll() const { return _scroll; }
    inline bool IsOverWindow() const { return _isOverWindow; }
    // return ray in NDC space
    Math::Ray3D RayCast() const;

private:
    friend void MouseButtonsCallback(GLFWwindow *windowHandle, int button, int action,
                                     int mods);
    // handle mouse position; top-left coordinate relative
    friend void MouseMoveCallback(GLFWwindow *windowHandle, double xpos, double ypos);
    // handle mouse enter/leave window area
    friend void MouseWindowHoveredCallback(GLFWwindow *windowHandle, int entered);
    // handle mouse scroll wheel
    friend void MouseScrollCallback(GLFWwindow *windowHandle, double xoffset,
                                    double yoffset);
};
extern MouseDevice mouse;
} // namespace Engine

#endif