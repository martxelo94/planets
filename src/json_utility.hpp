#include <json-c/json.h>
#include <cassert>
#include <json-c/json_object.h>
#include <vector>

#ifndef JSON_UTILITY_HPP
#define JSON_UTILITY_HPP


namespace JsonUtility{
    template<typename T>
    bool Load(json_object *jsonObject, T* object){
        assert(0);
    }

    template<typename T>
    bool Load(json_object *jsonObject, std::vector<T> *object){
        int arraySize = json_object_array_length(jsonObject);
        object->reserve(arraySize);
        for(int i = 0; i < arraySize; ++i){
            json_object *jsonArrayElement = json_object_array_get_idx(jsonObject, i);
            T arrayElement;
            Load(jsonArrayElement, &arrayElement);
            object->push_back(arrayElement);
        }
    }
    template<int>
    bool Load(json_object *jsonObject, int *object){
        *object = json_object_get_int(jsonObject);
    }
    template<float>
    bool Load(json_object *jsonObject, float *object){
        *object = json_object_get_double(jsonObject);
    }
}

#endif