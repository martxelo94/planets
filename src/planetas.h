#pragma once

#include <vector>
#include <string>


#ifdef _WIN32
  #define PLANETAS_EXPORT __declspec(dllexport)
#else
  #define PLANETAS_EXPORT
#endif

PLANETAS_EXPORT void planetas();
PLANETAS_EXPORT void planetas_print_vector(const std::vector<std::string> &strings);

class Planet{
  public:
  bool Save(const char* filename);
  bool Load(const char* filename);
  std::string name;
  private:
};