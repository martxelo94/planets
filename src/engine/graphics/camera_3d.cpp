#include "camera_3d.hpp"
#include "core/window.hpp"
#include "defines.hpp"

namespace Engine {

mat4 Camera3D::View() const { return glm::lookAt(position, target, up); }

mat4 Camera3D::PerspectiveProjection() const {
    return glm::perspective(fovy, window.GetAspectRatio(), near, far);
}

mat4 Camera3D::OrthogonalProjection() const {
    const vec2 hs = orthoSize * 0.5f;
    return glm::orthoRH(-hs.x, hs.x, -hs.y, hs.y, near, far);
}
vec3 Camera3D::ScreenToNdc(const vec2 &screenPos, float distanceFromCamera) const {
    float ndcZ = 2.0f * (distanceFromCamera - near) / (far - near) - 1.0f;
    return vec3{window.WindowToNdc(screenPos), ndcZ};
}
vec3 Camera3D::NdcToWorld(const vec3 &ndcPos) const {
    vec4 worldPos =
        glm::inverse(PerspectiveProjection() * View()) * vec4{ndcPos, 1.0f};
    worldPos /= worldPos.w;
    return worldPos;
}

vec3 Camera3D::ScreenToWorld(const vec2 &screenPos, float distanceFromCamera) const {
    vec3 ndcPos = ScreenToNdc(screenPos, distanceFromCamera);
    return NdcToWorld(ndcPos);
}


Json::Value Camera3D::ToJson() const {
    Json::Value jsonObject = Json::Value(Json::objectValue);
    jsonObject[VAR_NAME(position)] = JsonUtility::ToJson(position);
    jsonObject[VAR_NAME(target)] = JsonUtility::ToJson(target);
    jsonObject[VAR_NAME(up)] = JsonUtility::ToJson(up);
    jsonObject[VAR_NAME(orthoSize)] = JsonUtility::ToJson(orthoSize);
    jsonObject[VAR_NAME(fovy)] = JsonUtility::ToJson(fovy);
    jsonObject[VAR_NAME(near)] = JsonUtility::ToJson(near);
    jsonObject[VAR_NAME(far)] = JsonUtility::ToJson(far);
    return jsonObject;
}
void Camera3D::FromJson(const Json::Value &jsonObject) {
    JsonUtility::FromJson(jsonObject[VAR_NAME(position)], position);
    JsonUtility::FromJson(jsonObject[VAR_NAME(target)], target);
    JsonUtility::FromJson(jsonObject[VAR_NAME(up)], up);
    JsonUtility::FromJson(jsonObject[VAR_NAME(orthoSize)], orthoSize);
    JsonUtility::FromJson(jsonObject[VAR_NAME(fovy)], fovy);
    JsonUtility::FromJson(jsonObject[VAR_NAME(near)], near);
    JsonUtility::FromJson(jsonObject[VAR_NAME(far)], far);
}
} // namespace Engine