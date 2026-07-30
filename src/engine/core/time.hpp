#ifndef TIME_HPP
#define TIME_HPP

#include <cstdint>
#include "json_utility.hpp"

#define DEFAULT_FPS 60

namespace Engine {
struct Time {
    // public set
    float timeScale = 1.f;             // time scale of the app
    bool isControlledFrameRate = true; // cap frame rate

private:
    float _deltaTime = 0.f;                  // frame_time * time_scale
    uint32_t _targetFrameRate = DEFAULT_FPS; // desired frames per second
    double _targetFrameTime;
    double _frameRate = 0.0;      // application's frame rate
    double _frameTime = 0.0;      // times took the last frame
    double _frameStartTime = 0.0; // time at the start of the frame
    double _time = 0.0;           // time since launch
    double _realTime = 0.0;       // unscaled time since launch
    uint64_t _frames = 0;         // frames since launch

public:
    void Reset(); // reset every time data (except settable variables)
    void StartFrame();
    void EndFrame();

    void SetTargetFrameRate(uint32_t value);

#if DEBUG_MODE
    void EditorGui(); // calls ImGui funcitons, only DEBUG_MODE
#endif

    // gettors
    const float &deltaTime = _deltaTime;                // delta time in seconds
    const uint32_t &targetFrameRate = _targetFrameRate; // desired frames per second
    const double &targetFrameTime = _targetFrameTime;
    const double &frameRate = _frameRate;
    const double &frameTime = _frameTime;
    const double &time = _time;         // time in seconds
    const double &realTime = _realTime; // unscaled time since launch in seconds
    const uint64_t &frames = _frames;   // (is this good practice?)

    JSON_PARSE_DECL(Time)
};

// Frame Rate Controller
extern Time time; // TODO: make singleton

} // namespace Engine

#endif
