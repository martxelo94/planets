#include "file_system.hpp"

#include <filesystem>
#include <stdio.h>
#ifdef _WIN32
#include <windows.h>
#else
#include <unistd.h>
#define GetCurrentDir _getcwd
#endif

namespace Engine {
// https://stackoverflow.com/questions/143174/how-do-i-get-the-directory-that-a-program-is-running-from
std::string GetApplicationDirectory() {
#if _WIN32
    std::array<TCHAR, FILENAME_MAX> result;
    DWORD count = GetModuleFileName(NULL, result.data(), FILENAME_MAX);
    return std::string(result.begin(), result.end());
#else
    char result[FILENAME_MAX];
    ssize_t count = readlink("/proc/self/exe", result, FILENAME_MAX);
    return std::string(result, (count > 0) ? count : 0);
#endif
}
std::string ResourcesPath() {
    return
#if DEVELOP_MODE
        std::string(PROJECT_DIR)
#else
        GetApplicationDirectory()
#endif
        + "/resources/";
}
std::string ResourcesPath(const char *relativePath) {
    return ResourcesPath() + relativePath;
}
std::string ResourcesPath(const std::string &relativePath) {
    return ResourcesPath() + relativePath;
}
std::string TestResourcesPath() {
    return
#if DEVELOP_MODE
        std::string(PROJECT_DIR)
#else
        GetApplicationDirectory()
#endif
        + "/resources_test/";
}
std::string TestResourcesPath(const char *relativePath) {
    return TestResourcesPath() + relativePath;
}
std::string TestResourcesPath(const std::string &relativePath) {
    return TestResourcesPath() + relativePath;
}
std::vector<std::string> GetDirectoryNames(const char *path) {
    const std::filesystem::directory_entry dir(path);
    std::filesystem::directory_iterator dirIt(dir);
    assert(dir.is_directory());
    assert(dir.exists());
    size_t folderCount = 0;
    for (const std::filesystem::directory_entry &entry : dirIt) {
        if (!entry.is_directory())
            continue;
        folderCount++;
    }
    dirIt = std::filesystem::directory_iterator(dir);   // reset iterator
    std::vector<std::string> names;
    names.reserve(folderCount);
    for (const std::filesystem::directory_entry &entry : dirIt) {
        if (!entry.is_directory())
            continue;
        names.push_back(entry.path().filename().string());
    }
    return names;
}
} // namespace Engine