#ifndef KEYBINDS_HPP
#define KEYBINDS_HPP

#include "../definitions.h"
#include "../utility/json_utility.hpp"
#include <map>
#include <raylib.h>
#include <string>
#include <vector>

class Keybinds {
  public:
  typedef int KeyType;
  typedef std::vector<KeyType> KeyCombination;
  typedef std::vector<KeyCombination> KeyOptions;
  typedef bool (*CheckKeyFn)(KeyType);
private:
  std::map<std::string, KeyOptions> keymap;
  const std::string jsonPath = RESOURCES_PATH"json/input/keybinds.json";

public:
  Keybinds();
  ~Keybinds();

private:
  bool IsKey(const std::string& keyAction, CheckKeyFn fn) const;

public:
  bool IsKeyPressed(const std::string& keyAction) const;
  bool IsKeyDown(const std::string& keyAction) const;
  bool IsKeyReleased(const std::string& keyAction) const;
  bool IsKeyUp(const std::string& keyAction) const;

  bool AddKeyCombination(const std::string& keyAction, const KeyCombination& keyCombination);

  JSON_FILE_IO_DECL(Keybinds)
};

extern Keybinds keybinds;

#endif