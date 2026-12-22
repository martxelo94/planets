#include "shader.hpp"
#include "core/debug.hpp"
// #include <glad/gl.h>
#include <filesystem>
#include <fstream>
#include <numeric>

namespace Engine {

// namespace {
// std::string ReadShaderFile(const char *path) {
//     std::ifstream file;
//     file.exceptions(std::ifstream::failbit | std::ifstream::badbit);
//     try {
//         file.open(path);
//         std::string res((std::istreambuf_iterator<char>(file)),
//                         std::istreambuf_iterator<char>());
//         file.close();
//         return res;
//     } catch (std::ifstream::failure e) {
//         debug.error("Exception opening/reading/closing file \"%s\"", path);
//         return "";
//     }
// }
// } // namespace

Shader::Shader(Shader &&other)
    : _id(std::exchange(other._id, 0))
    , _type(other._type) {}
Shader::~Shader() {
    assert(_id == 0);
}
bool Shader::Compile(const char *file, unsigned int type) {
    assert(_id == 0);
    std::string source;
    {
        std::vector<std::string> lines;
        std::set<std::string> filesIncludedAlready;
        bool result = GetLinesFromFile(file, lines, filesIncludedAlready);
        if (!result)
            return false;
        int strCapacity = 0;
        std::for_each(lines.begin(), lines.end(), [&strCapacity](const std::string &s) { strCapacity += s.length(); });
        source.reserve(strCapacity);
        std::for_each(lines.begin(), lines.end(), [&source](const std::string &s) { source.append(s); });
    }
    _type = type;
    _id = glCreateShader(type);
    const char *cSource = source.c_str();
    glShaderSource(_id, 1, &cSource, NULL);
    glCompileShader(_id);

    // Check errors
    GLint status = GL_FALSE;
    glGetShaderiv(_id, GL_COMPILE_STATUS, &status);
    if (status == GL_TRUE)
        return true;
    int infoLogLength = 0, maxLength = 0;
    glGetShaderiv(_id, GL_INFO_LOG_LENGTH, &maxLength);
    std::string infoLog(maxLength, 0);
    glGetShaderInfoLog(_id, maxLength, &infoLogLength, &infoLog[0]);
    debug.error("Shader compile error: '%s'\n%s\n%s", file, infoLog.c_str(),
                cSource);
    return false;
}

void Shader::Free() {
    assert(_id != 0);

    glDeleteShader(_id);
    _id = 0;
    debug.PopGlErrors(CODE_LOCATION_TEXT_FORMAT);
}
// https://github.com/michalbb1/opengl4-tutorials-mbsoftworks/blob/dev/common_classes/shader.cpp
bool Shader::GetLinesFromFile(const std::string fileName, std::vector<std::string> &result, std::set<std::string> &filesIncludedAlready, bool isReadingIncludeFile) const {
    std::ifstream file(fileName);
    if (!file.good()) {
        debug.error("File '%s' not found!", fileName.c_str());
        return false;
    }
    std::filesystem::path filePath{fileName};
    std::string startDirectory{filePath.parent_path().string()};

    // get all lines from a file
    std::string line;
    bool isInsideIncludePart = false;
    bool recursiveResult = true;

    while (std::getline(file, line)) {
        line += '\n'; // getline does not keep newline character
        std::stringstream ss(line);
        std::string firstToken, secondToken;
        ss >> firstToken;
        ss >> secondToken;
        if ("#include" == firstToken) {
            const std::string& includeFileName = secondToken;
            if (includeFileName.empty() || ((includeFileName[0] != '\"') && (includeFileName.back() != '\"'))) {
                debug.error("'%s' is not a valid include path!");
                return false;
            }
            std::filesystem::path includeFilePath{includeFileName.substr(1, includeFileName.size() - 2)};
            const std::filesystem::path combinedIncludePath =
                std::filesystem::path(startDirectory) /= includeFilePath;
            if (filesIncludedAlready.find(combinedIncludePath.string()) != filesIncludedAlready.end())
                continue;
            filesIncludedAlready.insert(combinedIncludePath.string());
            recursiveResult &= GetLinesFromFile(combinedIncludePath.string(), result, filesIncludedAlready, true);
        } else if ("#define" == firstToken && "INCLUDE" == secondToken)
            isInsideIncludePart = true;
        else if ("#undef" == firstToken && "INCLUDE" == secondToken)
            isInsideIncludePart = false;
        else if (!isReadingIncludeFile || (isReadingIncludeFile && isInsideIncludePart))
            result.push_back(line);
    }
    file.close();
    return true;
}

} // namespace Engine