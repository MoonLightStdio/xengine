#pragma once
#include "../engine/component/component.h"
#include <glm/vec2.hpp>

namespace engine::component {

class LoginComponent : public Component {
private:


public:


private:
    virtual void update(float, engine::core::Context&){}           ///< @brief 更新，必须实现

};

} // namespace engine::component