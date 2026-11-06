#include "imgui_utility.hpp"
#include <cstdint>
#include <imgui.h>
#include <json/value.h>
#if DEBUG_MODE
#include <imgui_impl_glfw.h>
// #define IMGUI_IMPL_OPENGL_LOADER_CUSTOM
#include <imgui_impl_opengl3.h>

#include "core/json_utility.hpp"
#include "core/debug.hpp"
#include "graphics/texture.hpp"

// #include <GLFW/glfw3.h>

namespace Engine {

namespace {
bool HasColorName(const char *name);
void EditBool(const char *key, Json::Value &jsonObject);
void EditInt(const char *key, Json::Value &jsonObject);
void EditFloat(const char *key, Json::Value &jsonObject);
void EditVector2(const char *key, Json::Value &jsonObject);
void EditVector3(const char *key, Json::Value &jsonObject);
void EditVector4(const char *key, Json::Value &jsonObject);
void EditColorRGB(const char *key, Json::Value &jsonObject);
void EditColorRGBA(const char *key, Json::Value &jsonObject);
void EditVector2Int(const char *key, Json::Value &jsonObject);
void EditVector3Int(const char *key, Json::Value &jsonObject);
void EditVector4Int(const char *key, Json::Value &jsonObject);
void EditColor32RGB(const char *key, Json::Value &jsonObject);
void EditColor32RGBA(const char *key, Json::Value &jsonObject);
void EditString(const char *key, Json::Value &jsonObject);
void EditArray(const char *key, Json::Value &jsonObject);
void EditObject(const char *key, Json::Value &jsonObject);
// comprueba si "color" es parte de la string
} // namespace

void ImguiUtility::Init(GLFWwindow *window) {
    IMGUI_CHECKVERSION();
    ImGuiContext *context = ImGui::CreateContext();
    ImGui::SetCurrentContext(context);
    ImGuiIO &io = ImGui::GetIO();
    (void)io;
    ImGui::StyleColorsDark();
    ImGui_ImplGlfw_InitForOpenGL(window, true);
    ImGui_ImplOpenGL3_Init("#version 330");
}
void ImguiUtility::Free() {
    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplGlfw_Shutdown();
    ImGui::DestroyContext();
}

void ImguiUtility::StartFrame() {
    ImGui_ImplOpenGL3_NewFrame();
    ImGui_ImplGlfw_NewFrame();
    ImGui::NewFrame();
}

void ImguiUtility::EndFrame() {
    ImGui::Render();
    ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
}

void ImguiUtility::Edit(const char *key, Json::Value &jsonObject) {
    Json::ValueType type = jsonObject.type();
    switch (type) {
    case Json::ValueType::booleanValue:
        EditBool(key, jsonObject);
        break;
    case Json::ValueType::uintValue:
    case Json::ValueType::intValue:
        EditInt(key, jsonObject);
        break;
    case Json::ValueType::realValue:
        EditFloat(key, jsonObject);
        break;
    case Json::ValueType::stringValue:
        EditString(key, jsonObject);
        break;
    case Json::ValueType::arrayValue:
        EditArray(key, jsonObject);
        break;
    case Json::ValueType::objectValue:
        EditObject(key, jsonObject);
        break;
    default:
        break;
    }
}
void ImguiUtility::Image(const Texture &texture) {
    ImGui::Image((void *)texture.data.data(), ImVec2(texture.size.x, texture.size.y));
}

namespace {
bool HasColorName(const char *name) {
#if _WIN32
    // putas strings de windows...
    char nameToLower[128] = {'\0'};
    for (int i = 0; i < strlen(name); ++i)
        nameToLower[i] = tolower(name[i]);
    return strstr(nameToLower, "color");
#else
    return strcasestr(name, "color") != NULL;
#endif
}
void EditBool(const char *key, Json::Value &jsonObject) {
    bool v = jsonObject.asBool();
    ImGui::Checkbox(key, &v);
    jsonObject = v;
}
void EditInt(const char *key, Json::Value &jsonObject) {
    int v = jsonObject.asInt();
    ImGui::InputInt(key, &v);
    jsonObject = v;
}
void EditFloat(const char *key, Json::Value &jsonObject) {
    float v = jsonObject.asFloat();
    ImGui::InputFloat(key, &v);
    jsonObject = v;
}
void EditVector2(const char *key, Json::Value &jsonObject) {
    assert(jsonObject.size() == 2);
    float v[2];
    v[0] = jsonObject[0].asFloat();
    v[1] = jsonObject[1].asFloat();
    ImGui::InputFloat2(key, v);
    jsonObject[0] = v[0];
    jsonObject[1] = v[1];
}
void EditVector3(const char *key, Json::Value &jsonObject) {
    assert(jsonObject.size() == 3);
    float v[3];
    v[0] = jsonObject[0].asFloat();
    v[1] = jsonObject[1].asFloat();
    v[2] = jsonObject[2].asFloat();
    ImGui::InputFloat3(key, v);
    jsonObject[0] = v[0];
    jsonObject[1] = v[1];
    jsonObject[2] = v[2];
}
void EditVector4(const char *key, Json::Value &jsonObject) {
    assert(jsonObject.size() == 4);
    float v[4];
    v[0] = jsonObject[0].asFloat();
    v[1] = jsonObject[1].asFloat();
    v[2] = jsonObject[2].asFloat();
    v[3] = jsonObject[3].asFloat();
    ImGui::InputFloat4(key, v);
    jsonObject[0] = v[0];
    jsonObject[1] = v[1];
    jsonObject[2] = v[2];
    jsonObject[3] = v[3];
}
void EditColorRGB(const char *key, Json::Value &jsonObject) {
    assert(jsonObject.size() == 3);
    float v[4];
    v[0] = jsonObject[0].asFloat();
    v[1] = jsonObject[1].asFloat();
    v[2] = jsonObject[2].asFloat();
    ImGui::ColorEdit3(key, v);
    jsonObject[0] = v[0];
    jsonObject[1] = v[1];
    jsonObject[2] = v[2];
}
void EditColorRGBA(const char *key, Json::Value &jsonObject) {
    assert(jsonObject.size() == 4);
    float v[4];
    v[0] = jsonObject[0].asFloat();
    v[1] = jsonObject[1].asFloat();
    v[2] = jsonObject[2].asFloat();
    v[3] = jsonObject[3].asFloat();
    ImGui::ColorEdit4(key, v);
    jsonObject[0] = v[0];
    jsonObject[1] = v[1];
    jsonObject[2] = v[2];
    jsonObject[3] = v[3];
}
void EditVector2Int(const char *key, Json::Value &jsonObject) {
    assert(jsonObject.size() == 2);
    int v[2];
    v[0] = jsonObject[0].asInt();
    v[1] = jsonObject[1].asInt();
    ImGui::InputInt2(key, v);
    jsonObject[0] = v[0];
    jsonObject[1] = v[1];
}
void EditVector3Int(const char *key, Json::Value &jsonObject) {
    assert(jsonObject.size() == 3);
    int v[3];
    v[0] = jsonObject[0].asInt();
    v[1] = jsonObject[1].asInt();
    v[2] = jsonObject[2].asInt();
    ImGui::InputInt3(key, v);
    jsonObject[0] = v[0];
    jsonObject[1] = v[1];
    jsonObject[2] = v[2];
}
void EditVector4Int(const char *key, Json::Value &jsonObject) {
    assert(jsonObject.size() == 4);
    int v[4];
    v[0] = jsonObject[0].asInt();
    v[1] = jsonObject[1].asInt();
    v[2] = jsonObject[2].asInt();
    v[3] = jsonObject[3].asInt();
    ImGui::InputInt4(key, v);
    jsonObject[0] = v[0];
    jsonObject[1] = v[1];
    jsonObject[2] = v[2];
    jsonObject[3] = v[3];
}
void EditColor32RGB(const char *key, Json::Value &jsonObject) {
    assert(jsonObject.size() == 3);
    float v[3];
    v[0] = (float)jsonObject[0].asInt() / 255;
    v[1] = (float)jsonObject[1].asInt() / 255;
    v[2] = (float)jsonObject[2].asInt() / 255;
    ImGui::ColorEdit3(key, v);
    jsonObject[0] = int(v[0] * 255);
    jsonObject[1] = int(v[1] * 255);
    jsonObject[2] = int(v[2] * 255);
}
void EditColor32RGBA(const char *key, Json::Value &jsonObject) {
    assert(jsonObject.size() == 4);
    float v[4];
    v[0] = (float)jsonObject[0].asInt() / 255;
    v[1] = (float)jsonObject[1].asInt() / 255;
    v[2] = (float)jsonObject[2].asInt() / 255;
    v[3] = (float)jsonObject[3].asInt() / 255;
    ImGui::ColorEdit4(key, v);
    jsonObject[0] = int(v[0] * 255);
    jsonObject[1] = int(v[1] * 255);
    jsonObject[2] = int(v[2] * 255);
    jsonObject[3] = int(v[3] * 255);
}
void EditString(const char *key, Json::Value &jsonObject) {
    assert(jsonObject.isString());
    char buffer[512];
    const char *str = jsonObject.asCString();
    strcpy(buffer, str);
    ImGui::InputText(key, buffer, 512);
    jsonObject = Json::Value(buffer);
}
void EditArray(const char *key, Json::Value &jsonObject) {
    assert(jsonObject.isArray());
    using EditVector = void (*)(const char *, Json::Value &);
    constexpr EditVector vectorFloatFn[3] = {
        EditVector2, EditVector3, EditVector4};
    constexpr EditVector vectorIntFn[3] = {
        EditVector2Int, EditVector3Int, EditVector4Int};
    constexpr EditVector colorFn[2] = {
        EditColorRGB, EditColorRGBA};
    constexpr EditVector color32Fn[2] = {
        EditColor32RGB, EditColor32RGBA};
    const size_t size = jsonObject.size();
    if (size >= 3 && size <= 4 && HasColorName(key)) {
        if (jsonObject[0].isIntegral())
            return color32Fn[size - 3](key, jsonObject);
        if (jsonObject[0].isNumeric())
            return colorFn[size - 3](key, jsonObject);
    }
    if (size >= 2 && size <= 4) {
        if (jsonObject[0].isIntegral())
            return vectorIntFn[size - 2](key, jsonObject);
        if (jsonObject[0].isNumeric())
            return vectorFloatFn[size - 2](key, jsonObject);
    }
    if (ImGui::TreeNode(key)) {
        if (ImGui::Button("Push back")) {
            // jsonObject.append(Json::Value(Json::nullValue));
            jsonObject.resize(size + 1);
        }
        ImGui::SameLine();
        if (ImGui::Button("Pop back")) {
            jsonObject.resize(size - 1);
        }
        for (int i = 0; i < size; ++i) {
            ImguiUtility::Edit(TextFormat("[%i]", i), jsonObject[i]);
            ImGui::SameLine();
            if (ImGui::Button("[X]")) {
                jsonObject.removeIndex(i, nullptr);
                break;
            }
        }
        ImGui::TreePop();
    }
}

void EditObject(const char *key, Json::Value &jsonObject) {
    assert(jsonObject.isObject());
    if (ImGui::TreeNode(key)) {
        const std::vector<std::string> members = jsonObject.getMemberNames();
        for (int i = 0; i < members.size(); ++i) {
            ImguiUtility::Edit(members[i].c_str(), jsonObject[members[i]]);
        }
        ImGui::TreePop();
    }
}
} // namespace
} // namespace Engine
#endif