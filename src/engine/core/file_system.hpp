#ifndef FILE_SYSTEM_HPP
#define FILE_SYSTEM_HPP

namespace Engine {
std::string GetApplicationDirectory();
std::string ResourcesPath();
std::string ResourcesPath(const char *relativePath);
std::string ResourcesPath(const std::string &relativePath);
std::string TestResourcesPath();
std::string TestResourcesPath(const char *relativePath);
std::string TestResourcesPath(const std::string &relativePath);
std::vector<std::string> GetDirectoryNames(const char *path);
} // namespace Engine

#endif