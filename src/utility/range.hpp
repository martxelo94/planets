#ifndef RANGE_HPP
#define RANGE_HPP

#include <raylib.h>
#include "json_utility.hpp"
#include <json-c/json_object.h>
#include "random.hpp"

template <typename T>
struct Range
{
  T start, end;

  // returns a random value in the range [start, end]
  T GetRandomValue() const { return ::GetRandomValue(start, end); }
};

namespace JsonUtility
{

  template <typename T>
  void Load(json_object *jsonObject, Range<T> *object)
  {
    json_object *jsonStart = json_object_array_get_idx(jsonObject, 0);
    Load(jsonStart, &object->start);
    json_object *jsonEnd = json_object_array_get_idx(jsonObject, 1);
    Load(jsonEnd, &object->end);
  }

  template <typename T>
  json_object *Save(const Range<T> &object)
  {
    json_object *jsonObject = json_object_new_array();
    json_object *jsonStart = Save(object.start);
    json_object_array_add(jsonObject, jsonStart);
    json_object *jsonEnd = Save(object.end);
    json_object_array_add(jsonObject, jsonEnd);
    return jsonObject;
  }

} // namespace JsonUtility
#endif
