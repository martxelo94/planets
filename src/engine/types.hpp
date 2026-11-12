#ifndef ENGINE_TYPES_HPP
#define ENGINE_TYPES_HPP

namespace Engine {

class EnumNameMap : public std::map<int64_t, const char *> {
public:
    using std::map<int64_t, const char *>::map;
    inline const char *const operator[](const int64_t &key) const {
        try {
            return at(key);
        } catch (const std::out_of_range &ex) {
            return "";
        }
    }
};

#define ENUM_NAME_DECL(ENUM_TYPE) \
    const Engine::EnumNameMap::mapped_type &EnumName(ENUM_TYPE enumValue);

#define ENUM_NAME_IMPL(ENUM_TYPE, ENUM_NAME_MAP)                            \
    const Engine::EnumNameMap::mapped_type &EnumName(ENUM_TYPE enumValue) { \
        return ENUM_NAME_MAP.at((Engine::EnumNameMap::key_type)enumValue);  \
    }

} // namespace Engine

#endif