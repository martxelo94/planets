#ifndef ASSET_HPP
#define ASSET_HPP

namespace Engine {
template <typename T>
struct Asset : public T {
    Asset() = default;
    Asset(Asset&&rhs)
    : T(std::move(rhs)){
    }
    Asset& operator=(Asset&&rhs){
        *this = std::move(rhs);
        return *this;
    }
    Asset(const Asset &) = delete;
    Asset& operator=(const Asset&) = delete;
    ~Asset() {
        T::Free();
    }
    T &get() { return *this; }
    const T &get() const { return *this; }
};
} // namespace Engine

#endif