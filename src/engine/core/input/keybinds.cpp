#include "keybinds.hpp"
#include "core/debug.hpp"
#include "core/file_system.hpp"
#include "keyboard_device.hpp"
#include "mouse_device.hpp"
#include <algorithm>
#include <json/value.h>
#include <stdexcept>

#define PRESSED_CALLBACK_IDX  0
#define DOWN_CALLBACK_IDX     1
#define RELEASED_CALLBACK_IDX 2
#define UP_CALLBACK_IDX       3

#define JSON_PATH "json/input/keybinds.json"

namespace Engine {
Keybinds keybinds;

Keybinds::Keybinds()
    : deviceCheckCallbacks(
          {{{std::bind(&KeyboardDevice::Pressed, &keyboard,
                       std::placeholders::_1),
             std::bind(&KeyboardDevice::Triggered, &keyboard,
                       std::placeholders::_1),
             std::bind(&KeyboardDevice::Released, &keyboard,
                       std::placeholders::_1),
             std::bind(&KeyboardDevice::Up, &keyboard, std::placeholders::_1)},
            {std::bind(&MouseDevice::Pressed, &mouse, std::placeholders::_1),
             std::bind(&MouseDevice::Triggered, &mouse, std::placeholders::_1),
             std::bind(&MouseDevice::Released, &mouse, std::placeholders::_1),
             std::bind(&MouseDevice::Up, &mouse, std::placeholders::_1)}}}) {}

void Keybinds::Init() {
    FromFile(ResourcesPath(JSON_PATH).c_str());
}
void Keybinds::Free() {
    ToFile(ResourcesPath(JSON_PATH).c_str());
}

bool Keybinds::IsKey(const std::string &keyAction, int callbackIdx) const {
    try {
        const KeyOptions &keyOptions = keymap.at(keyAction);
        bool anyPass = false;
        for (int i = 0; i < keyOptions.size(); ++i) {
            bool allPass = true;
            const KeyCombination &keyCombos = keyOptions[i];
            for (int j = 0; j < keyCombos.size() - 1; ++j) {
                const DeviceKey &dk = keyCombos[j];
                allPass &=
                    deviceCheckCallbacks[dk.first][PRESSED_CALLBACK_IDX](dk.second);
                if (!allPass)
                    break;
            }
            allPass &= deviceCheckCallbacks[keyCombos.back().first][callbackIdx](
                keyCombos.back().second);
            anyPass |= allPass;
            if (anyPass)
                break;
        }
        return anyPass;
    } catch (const std::out_of_range &ex) {
        debug.error("'%s' keyAction not defined!", keyAction.c_str());
        return false;
    }
}

bool Keybinds::IsKeyPressed(const std::string &keyAction) const {
    return IsKey(keyAction, PRESSED_CALLBACK_IDX);
}

bool Keybinds::IsKeyTriggered(const std::string &keyAction) const {
    return IsKey(keyAction, DOWN_CALLBACK_IDX);
}

bool Keybinds::IsKeyReleased(const std::string &keyAction) const {
    return IsKey(keyAction, RELEASED_CALLBACK_IDX);
}

bool Keybinds::IsKeyUp(const std::string &keyAction) const {
    return IsKey(keyAction, UP_CALLBACK_IDX);
}
bool CheckKeyCombinationDuplicates(const std::string &keyAction,
                                   const Keybinds::KeyOptions &keyOptions,
                                   const Keybinds::KeyCombination &keyCombo) {
    for (int i = 0; i < keyOptions.size(); ++i) {
        if (keyOptions[i] != keyCombo)
            continue;
        debug.error("KeyCombination already exist for keyAction '%s'",
                    keyAction.c_str());
        return false;
    }
    return true;
}
bool Keybinds::AddKeyCombination(const std::string &keyAction,
                                 const KeyCombination &keyCombination) {
    {
        KeyCombination keyComboCopy = keyCombination;
        std::sort(keyComboCopy.begin(), keyComboCopy.end());
        if (std::adjacent_find(keyComboCopy.begin(), keyComboCopy.end()) !=
            keyComboCopy.end()) {
            debug.error("Duplicated Keys found in input KeyCombination");
            return false;
        }
    }
    if (!allowDuplicateKeyCombos)
        for (KeyMap::const_iterator it = keymap.cbegin(); it != keymap.cend(); ++it) {
            if (!CheckKeyCombinationDuplicates(it->first, it->second, keyCombination))
                return false;
        }
    KeyOptions &keyOptions = keymap[keyAction];
    keyOptions.push_back(keyCombination);
    return true;
}
bool Keybinds::RemoveKeyAction(const std::string &keyAction) {
    try {
        size_t removedCount = keymap.erase(keyAction);
        return removedCount > 0;
    } catch (const std::out_of_range &ex) {
        return false;
    }
}
bool Keybinds::HasAction(const std::string &keyAction) const {
    return keymap.find(keyAction) != keymap.cend();
}
bool Keybinds::ToFile(const char *path) const {
    Json::Value jsonObject = Json::Value(Json::objectValue);
    jsonObject[VAR_NAME(allowDuplicateKeyCombos)] = JsonUtility::ToJson(allowDuplicateKeyCombos);
    jsonObject[VAR_NAME(keymap)] = Json::Value(Json::objectValue);
    Json::Value &keymapJsonObject = jsonObject[VAR_NAME(keymap)];
    for (KeyMap::const_iterator it = keymap.cbegin(); it != keymap.cend(); ++it) {
        keymapJsonObject[it->first] = JsonUtility::ToJson(it->second);
    }
    return JsonUtility::ToFile(path, jsonObject);
}
bool Keybinds::FromFile(const char *path) {
    Json::Value jsonObject = JsonUtility::FromFile(path);
    if (jsonObject.isNull())
        return false;
    JsonUtility::FromJson(jsonObject[VAR_NAME(allowDuplicateKeyCombos)], allowDuplicateKeyCombos);
    Json::Value &keymapJsonObject = jsonObject[VAR_NAME(keymap)];
    Json::Value::Members members = keymapJsonObject.getMemberNames();
    for (int i = 0; i < members.size(); ++i) {
        KeyOptions &keyOptions = keymap[members[i]];
        JsonUtility::FromJson(keymapJsonObject[members[i]], keyOptions);
    }
    return true;
}

} // namespace Engine
