#ifndef ASSET_HPP
#define ASSET_HPP

namespace Engine {
template <typename T>
struct Asset : public T {
    Asset(const Asset &) = delete;
    ~Asset() {
        T::Free();
    }
    T &get() { return *this; }
    const T &get() const { return *this; }
};
} // namespace Engine

#endif