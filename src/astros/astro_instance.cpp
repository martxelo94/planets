#include "astro_instance.hpp"

namespace TP{

    void AstroInstance::Generate(AstroData *data) {
        this->data = data;
        SetAstroVisuals();
    }

    void AstroInstance::Draw() const {
      // TODO
    }
    } // namespace TP