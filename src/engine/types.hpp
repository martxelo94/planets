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
} // namespace Engine

#endif