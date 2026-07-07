
#ifndef SCENE_HPP
#define SCENE_HPP

namespace Engine {
class Scene {
public:
    // Scene() = default;
    virtual ~Scene() = default;

    virtual void Init() = 0;
    virtual void Free() = 0;
    virtual void Update() = 0;
    virtual void Draw() = 0;
};
} // namespace Engine

#endif