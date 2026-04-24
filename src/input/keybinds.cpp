#include "keybinds.hpp"
#include <algorithm>
#include <raylib.h>
#include <stdexcept>

Keybinds keybinds;

Keybinds::Keybinds() { FromFile(jsonPath.c_str()); }

Keybinds::~Keybinds() { ToFile(jsonPath.c_str()); }

bool Keybinds::IsKey(const std::string &keyAction, CheckKeyFn fn) const {
  try {
    const KeyOptions &keyOptions = keymap.at(keyAction);
    bool anyPass = false;
    for (int i = 0; i < keyOptions.size(); ++i) {
      bool allPass = true;
      const KeyCombination &keyCombos = keyOptions[i];
      for (int j = 0; j < keyCombos.size() - 1; ++j) {
        allPass &= ::IsKeyPressed(keyCombos[j]);
        if (!allPass)
          break;
      }
      allPass &= fn(keyCombos.back());
      anyPass |= allPass;
      if (anyPass)
        break;
    }
    return anyPass;
  } catch (const std::out_of_range &ex) {
    TraceLog(LOG_ERROR,
             TextFormat("'%s' keyAction not defined!", keyAction.c_str()));
    return false;
  }
}

bool Keybinds::IsKeyPressed(const std::string &keyAction) const {
  return IsKey(keyAction, &::IsKeyPressed);
}

bool Keybinds::IsKeyDown(const std::string &keyAction) const {
  return IsKey(keyAction, &::IsKeyDown);
}

bool Keybinds::IsKeyReleased(const std::string &keyAction) const {
  return IsKey(keyAction, &::IsKeyReleased);
}

bool Keybinds::IsKeyUp(const std::string &keyAction) const {
  return IsKey(keyAction, &::IsKeyUp);
}

bool Keybinds::AddKeyCombination(const std::string &keyAction,
                                 const KeyCombination &keyCombination) {
  {
    KeyCombination keyComboCopy = keyCombination;
    std::sort(keyComboCopy.begin(), keyComboCopy.end());
    if (std::adjacent_find(keyComboCopy.begin(), keyComboCopy.end()) !=
        keyComboCopy.end()) {
      TraceLog(LOG_ERROR, "Duplicated Keys found in input KeyCombination");
      return false;
    }
  }
  KeyOptions &keyOptions = keymap[keyAction];
  for (int i = 0; i < keyOptions.size(); ++i) {
    if (keyOptions[i] != keyCombination)
      continue;
    TraceLog(LOG_ERROR, "KeyCombination already exist for keyAction '%s'",
             keyAction.c_str());
    return false;
  }
  // TODO: comprobar si KeyCombination esta asignado a otras keyActions
  
  keyOptions.push_back(keyCombination);
  return true;
}
bool Keybinds ::ToFile(const char *path) const {}
bool Keybinds ::FromFile(const char *path) {}
