#ifndef KEYBINDS_HPP
#define KEYBINDS_HPP

#include <array>
#include <map>
#include <string>
#include <sys/types.h>
#include <vector>
#include <functional>
#include "engine/core/json_utility.hpp"
#include "engine/defines.hpp"

#define FN_CALLBACK_COUNT 4

namespace Engine {

class Keybinds {
public:
    typedef unsigned KeyType;
    typedef uint8_t DeviceType;
    typedef std::pair<DeviceType, KeyType> DeviceKey;
    typedef std::vector<DeviceKey> KeyCombination;
    typedef std::vector<KeyCombination> KeyOptions;
    typedef std::function<bool(KeyType)> CheckKeyFn;
    typedef std::map<std::string, KeyOptions> KeyMap;

    enum InputDeviceType : DeviceType { KEYBOARD,
                                        MOUSE,
                                        Count };

private:
    KeyMap keymap;
    const std::string jsonPath = RESOURCES_PATH "json/input/keybinds.json";
    const std::array<std::array<CheckKeyFn, FN_CALLBACK_COUNT>,
                     InputDeviceType::Count>
        deviceCheckCallbacks;

public:
    Keybinds();
    
    void Init();
    void Free();

private:
    bool IsKey(const std::string &keyAction, int callbackIdx) const;

public:
    bool IsKeyPressed(const std::string &keyAction) const;
    bool IsKeyDown(const std::string &keyAction) const;
    bool IsKeyReleased(const std::string &keyAction) const;
    bool IsKeyUp(const std::string &keyAction) const;

    bool AddKeyCombination(const std::string &keyAction,
                           const KeyCombination &keyCombination);
    bool RemoveKeyAction(const std::string &keyAction);
    bool HasAction(const std::string &keyAction) const;

    JSON_FILE_IO_DECL(Keybinds)
};

extern Keybinds keybinds;

} // namespace Engine

#undef FN_CALLBACK_COUNT

#endif