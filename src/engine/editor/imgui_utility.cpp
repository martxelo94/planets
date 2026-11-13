#include "imgui_utility.hpp"
#include <json/value.h>
#if DEBUG_MODE

#include <imgui.h>
#include <imgui_impl_glfw.h>
// #define IMGUI_IMPL_OPENGL_LOADER_CUSTOM
#include <imgui_impl_opengl3.h>

#include "core/debug.hpp"

// #include <GLFW/glfw3.h>

namespace Editor {

#pragma region UTILITY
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
// comment without "//"
bool HasComment(const Json::Value &jsonObject, const char *comment, Json::CommentPlacement commentPlacement = Json::commentAfterOnSameLine) {
    if (!jsonObject.hasComment(commentPlacement))
        return false;
    const Json::String commentStr = jsonObject.getComment(commentPlacement);
    int comp = commentStr.compare(2, commentStr.size() - 2, comment);
    return comp == 0;
}
bool HasAllArrayElementsNumeric(const Json::Value &jsonObject) {
    assert(jsonObject.isArray());
    for (int i = 0; i < jsonObject.size(); ++i)
        if (!jsonObject[i].isNumeric())
            return false;
    return true;
}
bool EditBool(const char *key, Json::Value &jsonObject) {
    bool v = jsonObject.asBool();
    if (ImGui::Checkbox(key, &v)) {
        jsonObject = v;
        return true;
    }
    return false;
}
bool EditInt(const char *key, Json::Value &jsonObject) {
    bool mod = false;
    int v = jsonObject.asInt();

    if (ImGui::InputInt(key, &v)) {
        // if (jsonObject.isUInt() || jsonObject.isUInt64())
        //     v = std::max(0, v);
        jsonObject = v;
        mod = true;
    }
    if (jsonObject.hasComment(Json::commentAfterOnSameLine)) {
        ImGui::SameLine();
        ImGui::Text(jsonObject.getComment(Json::commentAfterOnSameLine).c_str());
    }
    return mod;
}
bool EditFloat(const char *key, Json::Value &jsonObject) {
    float v = jsonObject.asFloat();
    if (ImGui::InputFloat(key, &v)) {
        jsonObject = v;
        return true;
    }
    return false;
}
bool EditVector2(const char *key, Json::Value &jsonObject) {
    assert(jsonObject.size() == 2);
    float v[2];
    v[0] = jsonObject[0].asFloat();
    v[1] = jsonObject[1].asFloat();
    if (ImGui::InputFloat2(key, v)) {
        jsonObject[0] = v[0];
        jsonObject[1] = v[1];
        return true;
    }
    return false;
}
bool EditVector3(const char *key, Json::Value &jsonObject) {
    assert(jsonObject.size() == 3);
    float v[3];
    v[0] = jsonObject[0].asFloat();
    v[1] = jsonObject[1].asFloat();
    v[2] = jsonObject[2].asFloat();
    if (ImGui::InputFloat3(key, v)) {
        jsonObject[0] = v[0];
        jsonObject[1] = v[1];
        jsonObject[2] = v[2];
        return true;
    }
    return false;
}
bool EditVector4(const char *key, Json::Value &jsonObject) {
    assert(jsonObject.size() == 4);
    float v[4];
    v[0] = jsonObject[0].asFloat();
    v[1] = jsonObject[1].asFloat();
    v[2] = jsonObject[2].asFloat();
    v[3] = jsonObject[3].asFloat();
    if (ImGui::InputFloat4(key, v)) {
        jsonObject[0] = v[0];
        jsonObject[1] = v[1];
        jsonObject[2] = v[2];
        jsonObject[3] = v[3];
        return true;
    }
    return false;
}
bool EditColorRGB(const char *key, Json::Value &jsonObject) {
    assert(jsonObject.size() == 3);
    float v[4];
    v[0] = jsonObject[0].asFloat();
    v[1] = jsonObject[1].asFloat();
    v[2] = jsonObject[2].asFloat();
    if (ImGui::ColorEdit3(key, v)) {
        jsonObject[0] = v[0];
        jsonObject[1] = v[1];
        jsonObject[2] = v[2];
        return true;
    }
    return false;
}
bool EditColorRGBA(const char *key, Json::Value &jsonObject) {
    assert(jsonObject.size() == 4);
    float v[4];
    v[0] = jsonObject[0].asFloat();
    v[1] = jsonObject[1].asFloat();
    v[2] = jsonObject[2].asFloat();
    v[3] = jsonObject[3].asFloat();
    if (ImGui::ColorEdit4(key, v)) {
        jsonObject[0] = v[0];
        jsonObject[1] = v[1];
        jsonObject[2] = v[2];
        jsonObject[3] = v[3];
        return true;
    }
    return false;
}
bool EditVector2Int(const char *key, Json::Value &jsonObject) {
    assert(jsonObject.size() == 2);
    int v[2];
    v[0] = jsonObject[0].asInt();
    v[1] = jsonObject[1].asInt();
    if (ImGui::InputInt2(key, v)) {
        jsonObject[0] = v[0];
        jsonObject[1] = v[1];
        return true;
    }
    return false;
}
bool EditVector3Int(const char *key, Json::Value &jsonObject) {
    assert(jsonObject.size() == 3);
    int v[3];
    v[0] = jsonObject[0].asInt();
    v[1] = jsonObject[1].asInt();
    v[2] = jsonObject[2].asInt();
    if (ImGui::InputInt3(key, v)) {
        jsonObject[0] = v[0];
        jsonObject[1] = v[1];
        jsonObject[2] = v[2];
        return true;
    }
    return false;
}
bool EditVector4Int(const char *key, Json::Value &jsonObject) {
    assert(jsonObject.size() == 4);
    int v[4];
    v[0] = jsonObject[0].asInt();
    v[1] = jsonObject[1].asInt();
    v[2] = jsonObject[2].asInt();
    v[3] = jsonObject[3].asInt();
    if (ImGui::InputInt4(key, v)) {
        jsonObject[0] = v[0];
        jsonObject[1] = v[1];
        jsonObject[2] = v[2];
        jsonObject[3] = v[3];
        return true;
    }
    return false;
}
bool EditColor32RGB(const char *key, Json::Value &jsonObject) {
    assert(jsonObject.size() == 3);
    float v[3];
    v[0] = (float)jsonObject[0].asInt() / 255;
    v[1] = (float)jsonObject[1].asInt() / 255;
    v[2] = (float)jsonObject[2].asInt() / 255;
    if (ImGui::ColorEdit3(key, v)) {
        jsonObject[0] = int(v[0] * 255);
        jsonObject[1] = int(v[1] * 255);
        jsonObject[2] = int(v[2] * 255);
        return true;
    }
    return false;
}
bool EditColor32RGBA(const char *key, Json::Value &jsonObject) {
    assert(jsonObject.size() == 4);
    float v[4];
    v[0] = (float)jsonObject[0].asInt() / 255;
    v[1] = (float)jsonObject[1].asInt() / 255;
    v[2] = (float)jsonObject[2].asInt() / 255;
    v[3] = (float)jsonObject[3].asInt() / 255;
    if (ImGui::ColorEdit4(key, v)) {
        jsonObject[0] = int(v[0] * 255);
        jsonObject[1] = int(v[1] * 255);
        jsonObject[2] = int(v[2] * 255);
        jsonObject[3] = int(v[3] * 255);
        return true;
    }
    return false;
}
bool EditString(const char *key, Json::Value &jsonObject) {
    assert(jsonObject.isString());
    char buffer[512];
    const char *str = jsonObject.asCString();
    strcpy(buffer, str);
    if (ImGui::InputText(key, buffer, 512)) {
        jsonObject = Json::Value(buffer);
        return true;
    }
    return false;
}
bool EditColorGradient(const char *key, Json::Value &jsonObject) {
    assert(jsonObject.isArray());
    const size_t size = jsonObject.size();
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
            assert(jsonObject[i].isArray());
            if (!ImGui::TreeNode(Engine::TextFormat("[%i]", i)))
                continue;
            ImGui::SameLine();
            if (ImGui::Button("[X]")) {
                jsonObject.removeIndex(i, nullptr);
                ImGui::TreePop();
                break;
            }
            assert(jsonObject[i][0].isNumeric());
            assert(jsonObject[i][1].isArray());
            EditFloat("t", jsonObject[i][0]);
            const size_t colorSize = jsonObject[i][1].size();
            assert(colorSize == 3 || colorSize == 4);
            if (colorSize == 3)
                EditColor32RGB("color", jsonObject[i][1]);
            else
                EditColor32RGBA("color", jsonObject[i][1]);
            ImGui::TreePop();
        }
        ImGui::TreePop();
        return true;
    }
    return false;
}
bool EditArray(const char *key, Json::Value &jsonObject) {
    assert(jsonObject.isArray());
    const size_t size = jsonObject.size();
    if (HasAllArrayElementsNumeric(jsonObject)) {

        using EditVector = bool (*)(const char *, Json::Value &);
        constexpr EditVector vectorFloatFn[3] = {
            EditVector2, EditVector3, EditVector4};
        constexpr EditVector vectorIntFn[3] = {
            EditVector2Int, EditVector3Int, EditVector4Int};
        constexpr EditVector colorFn[2] = {
            EditColorRGB, EditColorRGBA};
        constexpr EditVector color32Fn[2] = {
            EditColor32RGB, EditColor32RGBA};
        if (size >= 3 && size <= 4) {
            if (HasComment(jsonObject, "COLOR32"))
                return color32Fn[size - 3](key, jsonObject);
            else if (HasComment(jsonObject, "COLOR"))
                return colorFn[size - 3](key, jsonObject);
        }
        if (size >= 2 && size <= 4) {
            // if (jsonObject[0].isIntegral())
            //     return vectorIntFn[size - 2](key, jsonObject);
            return vectorFloatFn[size - 2](key, jsonObject);
        }
    }
    // if (HasComment(jsonObject, "GRADIENT")) {
    //     return EditColorGradient(key, jsonObject);
    // }
    bool isResizable = HasComment(jsonObject, "VECTOR", Json::commentAfterOnSameLine);
    if (ImGui::TreeNode(key)) {
        if (isResizable) {
            if (ImGui::Button("Push back")) {
                // jsonObject.append(Json::Value(Json::nullValue));
                jsonObject.resize(size + 1);
            }
            ImGui::SameLine();
            if (ImGui::Button("Pop back")) {
                jsonObject.resize(size - 1);
            }
        }
        for (int i = 0; i < size; ++i) {
            if (isResizable) {
                if (ImGui::Button("[X]")) {
                    jsonObject.removeIndex(i, nullptr);
                    break;
                }
                ImGui::SameLine();
            }
            bool hasComment = jsonObject[i].hasComment(Json::commentBefore);
            const std::string itemKey = hasComment ? jsonObject[i].getComment(Json::commentBefore) : Engine::TextFormat("[%i]", i);
            Editor::Gui::Edit(itemKey.c_str(), jsonObject[i]);
        }
        ImGui::TreePop();
        return true;
    }
    return false;
}

bool EditObject(const char *key, Json::Value &jsonObject) {
    assert(jsonObject.isObject());
    if (ImGui::TreeNode(key)) {
        const std::vector<std::string> members = jsonObject.getMemberNames();
        for (int i = 0; i < members.size(); ++i) {
            Editor::Gui::Edit(members[i].c_str(), jsonObject[members[i]]);
        }
        ImGui::TreePop();
        return true;
    }
    return false;
}
} // namespace

#pragma endregion

#pragma region Gui
namespace Gui {
void Init(GLFWwindow *window) {
    IMGUI_CHECKVERSION();
    ImGuiContext *context = ImGui::CreateContext();
    ImGui::SetCurrentContext(context);
    ImGuiIO &io = ImGui::GetIO();
    (void)io;
    ImGui::StyleColorsDark();
    ImGui_ImplGlfw_InitForOpenGL(window, true);
    ImGui_ImplOpenGL3_Init("#version 330");
}
void Free() {
    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplGlfw_Shutdown();
    ImGui::DestroyContext();
}

void StartFrame() {
    ImGui_ImplOpenGL3_NewFrame();
    ImGui_ImplGlfw_NewFrame();
    ImGui::NewFrame();
}

void EndFrame() {
    ImGui::Render();
    ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
}

bool Edit(const char *key, Json::Value &jsonObject) {
    Json::ValueType type = jsonObject.type();
    switch (type) {
    case Json::ValueType::booleanValue:
        return EditBool(key, jsonObject);
    case Json::ValueType::uintValue:
    case Json::ValueType::intValue:
        return EditInt(key, jsonObject);
    case Json::ValueType::realValue:
        return EditFloat(key, jsonObject);
    case Json::ValueType::stringValue:
        return EditString(key, jsonObject);
    case Json::ValueType::arrayValue:
        return EditArray(key, jsonObject);
    case Json::ValueType::objectValue:
        return EditObject(key, jsonObject);
    default:
        break;
    }
    return false;
}
#pragma endregion
} // namespace Gui
} // namespace Editor
#endif