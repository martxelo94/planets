#include "json_utility.hpp"
#include <json-c/json_object.h>

namespace JsonUtility{

    void Load(json_object *jsonObject, int *object) {
        *object = json_object_get_int(jsonObject);
    }
    void Load(json_object *jsonObject, float *object) {
        *object = json_object_get_double(jsonObject);
    }
    void Load(json_object *jsonObject, std::string *object) {
        *object = json_object_get_string(jsonObject);
    }
    
    json_object *Save(int object){
        return json_object_new_int(object);
    }
    json_object *Save(float object){
        return json_object_new_double(object);
    }
    json_object *Save(const std::string &object){
        return json_object_new_string(object.c_str());
    }
    json_object *Save(const char *object){
        return json_object_new_string(object);
    }
    
}