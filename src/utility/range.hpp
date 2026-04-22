#ifndef RANGE_HPP
#define RANGE_HPP

#include "json_utility.hpp"
#include "random.hpp"
#include <raylib.h>

template <typename T> struct Range {
  T start, end;

  // returns a random value in the range [start, end]
  T GetRandomValue() const { return ::GetRandomValue(start, end); }
};


namespace JsonUtility{
  template<typename T>
void FromJson(json_object *jsonObject, Range<T> *object) {
    json_object *jsonStart = json_object_array_get_idx(jsonObject, 0);
    JsonUtility::FromJson(jsonStart, &object->start);
    json_object *jsonEnd = json_object_array_get_idx(jsonObject, 1);
    JsonUtility::FromJson(jsonEnd, &object->end);
  }
  template<typename T>
  json_object *ToJson(const Range<T>& object) {
    json_object *jsonObject = json_object_new_array_ext(2);
    json_object *jsonStart = JsonUtility::ToJson(object.start);
    json_object_array_add(jsonObject, jsonStart);
    json_object *jsonEnd = JsonUtility::ToJson(object.end);
    json_object_array_add(jsonObject, jsonEnd);
    return jsonObject;
  }
}
#endif
