#ifndef KEYBINDS_HPP
#define KEYBINDS_HPP

#include <sys/types.h>
#include <vector>
#include <string>
#include <array>
#include <map>
#include <raylib.h>

#include "engine/defines.hpp"
#include "engine/core/json_utility.hpp"

#define FN_CALLBACK_COUNT 4

class Keybinds {
public:
  typedef int KeyType;
  typedef uint8_t DeviceType;
  typedef std::pair<DeviceType, KeyType> DeviceKey;
  typedef std::vector<DeviceKey> KeyCombination;
  typedef std::vector<KeyCombination> KeyOptions;
  typedef bool (*CheckKeyFn)(KeyType);
  typedef std::map<std::string, KeyOptions> KeyMap;

  enum InputDevice : DeviceType { KEYBOARD, MOUSE, Count };

private:
  KeyMap keymap;
  const std::string jsonPath = RESOURCES_PATH "json/input/keybinds.json";
  const std::array<std::array<CheckKeyFn, FN_CALLBACK_COUNT>,
                   InputDevice::Count>
      deviceCheckCallbacks;

public:
  Keybinds();
  ~Keybinds();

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

#undef FN_CALLBACK_COUNT

#endif