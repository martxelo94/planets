#include "planetas.h"

#include <cassert>
#include <iostream>
#include <json-c/json.h>
#include <json-c/json_object.h>
#include <json-c/json_tokener.h>
#include <json-c/json_types.h>
#include <raylib.h>
// #include <json-c/json_object.h>
// #include <json-c/json_tokener.h>

void planetas() {

#ifdef NDEBUG
  std::cout << "planetas/0.1: Hello World Release!\n";
#else
  std::cout << "planetas/0.1: Hello World Debug!\n";
#endif

// ARCHITECTURES
#ifdef _M_X64
  std::cout << "  planetas/0.1: _M_X64 defined\n";
#endif

#ifdef _M_IX86
  std::cout << "  planetas/0.1: _M_IX86 defined\n";
#endif

#ifdef _M_ARM64
  std::cout << "  planetas/0.1: _M_ARM64 defined\n";
#endif

#if __i386__
  std::cout << "  planetas/0.1: __i386__ defined\n";
#endif

#if __x86_64__
  std::cout << "  planetas/0.1: __x86_64__ defined\n";
#endif

#if __aarch64__
  std::cout << "  planetas/0.1: __aarch64__ defined\n";
#endif

// Libstdc++
#if defined _GLIBCXX_USE_CXX11_ABI
  std::cout << "  planetas/0.1: _GLIBCXX_USE_CXX11_ABI "
            << _GLIBCXX_USE_CXX11_ABI << "\n";
#endif

// MSVC runtime
#if defined(_DEBUG)
#if defined(_MT) && defined(_DLL)
  std::cout << "  planetas/0.1: MSVC runtime: MultiThreadedDebugDLL\n";
#elif defined(_MT)
  std::cout << "  planetas/0.1: MSVC runtime: MultiThreadedDebug\n";
#endif
#else
#if defined(_MT) && defined(_DLL)
  std::cout << "  planetas/0.1: MSVC runtime: MultiThreadedDLL\n";
#elif defined(_MT)
  std::cout << "  planetas/0.1: MSVC runtime: MultiThreaded\n";
#endif
#endif

// COMPILER VERSIONS
#if _MSC_VER
  std::cout << "  planetas/0.1: _MSC_VER" << _MSC_VER << "\n";
#endif

#if _MSVC_LANG
  std::cout << "  planetas/0.1: _MSVC_LANG" << _MSVC_LANG << "\n";
#endif

#if __cplusplus
  std::cout << "  planetas/0.1: __cplusplus" << __cplusplus << "\n";
#endif

#if __INTEL_COMPILER
  std::cout << "  planetas/0.1: __INTEL_COMPILER" << __INTEL_COMPILER << "\n";
#endif

#if __GNUC__
  std::cout << "  planetas/0.1: __GNUC__" << __GNUC__ << "\n";
#endif

#if __GNUC_MINOR__
  std::cout << "  planetas/0.1: __GNUC_MINOR__" << __GNUC_MINOR__ << "\n";
#endif

#if __clang_major__
  std::cout << "  planetas/0.1: __clang_major__" << __clang_major__ << "\n";
#endif

#if __clang_minor__
  std::cout << "  planetas/0.1: __clang_minor__" << __clang_minor__ << "\n";
#endif

#if __apple_build_version__
  std::cout << "  planetas/0.1: __apple_build_version__"
            << __apple_build_version__ << "\n";
#endif

  // SUBSYSTEMS

#if __MSYS__
  std::cout << "  planetas/0.1: __MSYS__" << __MSYS__ << "\n";
#endif

#if __MINGW32__
  std::cout << "  planetas/0.1: __MINGW32__" << __MINGW32__ << "\n";
#endif

#if __MINGW64__
  std::cout << "  planetas/0.1: __MINGW64__" << __MINGW64__ << "\n";
#endif

#if __CYGWIN__
  std::cout << "  planetas/0.1: __CYGWIN__" << __CYGWIN__ << "\n";
#endif
}

void planetas_print_vector(const std::vector<std::string> &strings) {
  for (std::vector<std::string>::const_iterator it = strings.begin();
       it != strings.end(); ++it) {
    std::cout << "planetas/0.1 " << *it << std::endl;
  }
}

bool Planet::Save(const char *filename) {
  // Create JSON
  struct json_object *jsonObject = json_object_new_object();
  // parse variables
  struct json_object *jsonName = json_object_new_string("name");
  json_object_set_string(jsonName, name.c_str());
  json_object_object_add(jsonObject, "name", jsonName);

  // Save to file
  const char *str = json_object_to_json_string(jsonObject);
  int dataSize = json_object_get_string_len(jsonObject);
  char *fileData = (char *)str;
  bool success = SaveFileText(filename, fileData);
  TraceLog(LOG_INFO, "[Save Planet:%s]", success ? "SUCCESS" : "FAILED");
  TraceLog(LOG_INFO, "[Save path] %s", filename);
  TraceLog(LOG_INFO, "[JSON] %s", str);
  // Cleanup
  json_object_put(jsonObject);
  // Esto demuestra que el ownership de la string la tiene y la borra el json_object
  // TraceLog(LOG_INFO, "UNLOADING: %s",fileData); 
  // UnloadFileText(fileData);
  return success;
}
bool Planet::Load(const char *filename) {
  // Load json string
  int dataSize = 0;
  char *fileData = LoadFileText(filename);
  TraceLog(LOG_INFO, "[Load Planet:%s]",
           fileData != NULL ? "SUCCESS" : "FAILED");
  TraceLog(LOG_INFO, "[Load path] %s", filename);
  TraceLog(LOG_INFO, "File exists %s", FileExists(filename)? "YES" : "NO");

  if (fileData == NULL)
    return false;
  struct json_object *jsonObject = json_tokener_parse((const char *)fileData);
  TraceLog(LOG_INFO, "[JSON] %s", json_object_to_json_string(jsonObject));

  // parse variables
  struct json_object **jsonName;
  int result = json_object_object_get_ex(jsonObject, "name", jsonName);
  if(result != 0)
    name = json_object_get_string(*jsonName);

  // Cleanup
  json_object_put(jsonObject);
  TraceLog(LOG_INFO, "UNLOADING: %s",fileData); 
  UnloadFileText(fileData); // creo que tambien se borra al borrar json_object
  return true;
}
