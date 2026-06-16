
#ifndef SCENE_HPP
#define SCENE_HPP

struct Rectangle;

namespace Game {
class Scene {
public:
  Scene() = default;
  virtual ~Scene() = default;
  virtual void Initialize() = 0;
  virtual void Free() = 0;
  virtual void Update() = 0;
  virtual void Draw() = 0;
  virtual void DrawGui(const Rectangle &rect) = 0;
};
} // namespace Game

#endif