#ifndef STAR_SYSTEM_EDITOR_SCENE_HPP
#define STAR_SYSTEM_EDITOR_SCENE_HPP

#include "../astros/astro_data.hpp"
#include "../astros/astro_instance.hpp"
#include "../camera/camera_controller.hpp"
#include "scene.hpp"

namespace TP {
class StarSystemEditorScene : public Scene {
  AstroData astroData;
  AstroInstance *astroInstance;
  Camera camera;
  CameraController cameraController = CameraController(camera);
  float sizeLogaritmicScale = 10;
  float distanceLogaritmicScale = 10;
  float modelOrbitRadiusMultiplier = 1;
  float modelMiniatureSizeRatio = 0.1f;
  int showOrbitDepth = 1;
  const static int SEED_MAX_LENGTH = 16;
  char seed[SEED_MAX_LENGTH];

public:
  virtual void Initialize();
  virtual void Free();
  virtual void Update();
  virtual void Draw();
  virtual void DrawGui(const Rectangle &rect);

private:
  void Generate();
  void Clear();

public:
  JSON_FILE_IO_DECL(StarSystemEditorScene)
};
} // namespace TP

#endif