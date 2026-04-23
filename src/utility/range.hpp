#ifndef RANGE_HPP
#define RANGE_HPP

// #include "json_utility.hpp"
#include "json_utility.hpp"
#include "random.hpp"
#include <json/value.h>
#include <raylib.h>

template <typename T> struct Range {
  T start, end;

  // returns a random value in the range [start, end]
  T GetRandomValue() const { return ::GetRandomValue(start, end); }

  JSON_PARSE_DECL(Range)
};

template<typename T>
Json ::Value Range<T>::ToJson() const {
  Json ::Value jsonObject = Json::Value(Json::arrayValue);
  jsonObject.resize(2);
  jsonObject.append(start);
  jsonObject.append(end);
  return jsonObject;
}
template<typename T>
void Range<T>::FromJson(const Json ::Value &jsonObject) {
  start = jsonObject[0].as<T>();
  end = jsonObject[1].as<T>();
}
#endif
