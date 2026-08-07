#ifndef ASSETS_HPP
#define ASSETS_HPP

#include <map>

#include "graphics/mesh_buffer.hpp"
#include "graphics/texture_buffer.hpp"

#define ADD_ASSET(TYPE)                                                                                                  \
private:                                                                                                                 \
    Map<TYPE> _##TYPE##Storage;                                                                                          \
                                                                                                                         \
public:                                                                                                                  \
    template <>                                                                                                          \
    inline bool Add<TYPE>(const std::string &key, TYPE &&value) { return Add(key, std::move(value), _##TYPE##Storage); } \
    template <>                                                                                                          \
    inline bool Remove<TYPE>(const std::string &key) { return Remove(key, _##TYPE##Storage); }                           \
    template <>                                                                                                          \
    inline const TYPE *Get<TYPE>(const std::string &key) const { return Get(key, _##TYPE##Storage); }

#define NOT_IMPLEMENTED(RETURN_VALUE)                       \
    static_assert(0, "Make specific asset implementation"); \
    return RETURN_VALUE;

namespace Engine {

class Assets {
public:
    template <typename T>
    using Map = std::map<std::string, T>;

private:
    template <typename T>
    bool Add(const std::string &key, T &&value) {
        NOT_IMPLEMENTED(false)
    }
    template <typename T>
    static bool Add(const std::string &key, T &&value, Map<T> &storage) {
        const auto result = storage.try_emplace(key, value);
        return result.second;
    }
    template <typename T>
    bool Remove(const std::string &key) {
        NOT_IMPLEMENTED(false)
    }
    template <typename T>
    static bool Remove(const std::string &key, Map<T> &storage) {
        return storage.erase(key) > 0;
    }
    template <typename T>
    const T *Get(const std::string &key) const {
        NOT_IMPLEMENTED(nullptr)
    }
    template <typename T>
    static const T *Get(const std::string &key, const Map<T> &storage) {
        try {
            return &storage.at(key);
        } catch (const std::out_of_range &ex) {
            return nullptr;
        }
    }
    ADD_ASSET(MeshBuffer)
    ADD_ASSET(TextureBuffer)
};
extern Assets assets;

} // namespace Engine

#undef ADD_ASSET
#undef NOT_IMPLEMENTED
#endif