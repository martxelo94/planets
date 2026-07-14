#ifndef RANGE_HPP
#define RANGE_HPP

// #include "json_utility.hpp"
#include "json_utility.hpp"
#include "random.hpp"

namespace Engine {

template <typename T> struct Range {
  T start = T(), end = T();

  // returns a random value in the range [start, end]
  T GetRandomValue() const { return Engine::GetRandomValue(start, end); }

  JSON_PARSE_DECL(Range)
};

template <typename T> Json::Value Range<T>::ToJson() const {
  Json::Value jsonObject = Json::Value(Json::arrayValue);
  jsonObject.resize(2);
  jsonObject[0] = JsonUtility::ToJson(start);
  jsonObject[1] = JsonUtility::ToJson(end);
  return jsonObject;
}
template <typename T> void Range<T>::FromJson(const Json::Value &jsonObject) {
  JsonUtility::FromJson(jsonObject[0], start);
  JsonUtility::FromJson(jsonObject[1], end);
}
} // namespace Engine
#endif
