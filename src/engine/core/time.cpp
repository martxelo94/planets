/* ---------------------------------------------------------------------------------------------------------
Copyright (C) 2019 Markel Pisano's Technology.
Reproduction or disclosure of this file or its contents without the prior written
consent of Markel Pisano Berrojalbiz is prohibited.
File Name: time_system.cpp
Purpose: count application's time
Language: c++
Platform: windows 10
Project: cs300_markel.p_0
Author: Markel Pisano Berrojalbiz
Creation date: 5/16/2019
----------------------------------------------------------------------------------------------------------*/

#include "time.hpp"
#include "core/json_utility.hpp"
// #include <GLFW/glfw3.h>

namespace Engine {

Time time;

void Time::Reset() {
    _deltaTime = 0.f;
    _frameTime = _frameStartTime = _time = _realTime = 0.0;
    _frameRate = _targetFrameRate;
    _frames = 0;
    _targetFrameTime = 1.0f / _targetFrameRate;
}
void Time::StartFrame() {
    _frameStartTime = glfwGetTime();
}
void Time::EndFrame() {
    _frameTime = glfwGetTime() - _frameStartTime;
    if (isControlledFrameRate) {
        // lock the application until frame reaches desired time
        while (_frameTime < _targetFrameTime)
            _frameTime = glfwGetTime() - _frameStartTime;
    }
    _frames++;
    _frameRate = 1.0 / _frameTime;
    _realTime += _frameTime;
    _time += _frameTime * timeScale;
    _deltaTime = (float)_frameTime * timeScale;
}
void Time::SetTargetFrameRate(uint32_t value) {
    _targetFrameRate = value;
    _targetFrameTime = 1.0 / _targetFrameRate;
}
#pragma region JSON
Json::Value Time::ToJson() const {
    Json::Value jsonObject = Json::Value(Json::objectValue);
    jsonObject[VAR_NAME(timeScale)] = JsonUtility::ToJson(timeScale);
    jsonObject[VAR_NAME(isControlledFrameRate)] = JsonUtility::ToJson(isControlledFrameRate);
    jsonObject[VAR_NAME(targetFrameRate)] = JsonUtility::ToJson(_targetFrameRate);
    return jsonObject;
}
void Time::FromJson(const Json::Value &jsonObject) {
    JsonUtility::FromJson(jsonObject[VAR_NAME(timeScale)], timeScale);
    JsonUtility::FromJson(jsonObject[VAR_NAME(isControlledFrameRate)], isControlledFrameRate);
    JsonUtility::FromJson(jsonObject[VAR_NAME(targetFrameRate)], _targetFrameRate);
    SetTargetFrameRate(_targetFrameRate);
}
JSON_FILE_IO_IMPL(Time)

#pragma endregion

#pragma region EDITOR
#if DEBUG_MODE
void Time::Edit() {
    IMGUI_UTILITY_EDIT_JSON("Json")
}
#endif
#pragma endregion
} // namespace Engine
