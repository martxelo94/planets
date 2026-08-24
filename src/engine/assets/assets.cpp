#include "assets.hpp"
#include "graphics/mesh_buffer.hpp"
#include "graphics/texture_buffer.hpp"

#define IMPL_ASSET(TYPE)                                                                                                  \
    template <>                                                                                                          \
    bool Assets::Add<TYPE>(const std::string &key, TYPE &&value) { return Add(key, std::move(value), _##TYPE##Storage); } \
    template <>                                                                                                          \
    bool Assets::Remove<TYPE>(const std::string &key) { return Remove(key, _##TYPE##Storage); }                           \
    template <>                                                                                                          \
    const TYPE *Assets::Get<TYPE>(const std::string &key) const { return Get(key, _##TYPE##Storage); }


namespace Engine {
Assets assets;

IMPL_ASSET(MeshBuffer)
IMPL_ASSET(TextureBuffer)

} // namespace Engine

#undef IMPL_ASSET