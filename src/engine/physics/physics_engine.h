#pragma once
#include "glm/vec2.hpp"
#include <vector>
namespace engine::component{
    class PhysicsComponent;
}

namespace engine::physics{
/**
 * @brief 负责管理和模拟物理行为及碰撞检查
 */
class PhysicsEngine{
private:
    /// @brief 物理组件容器
    std::vector<engine::component::PhysicsComponent*> components_ ;
    /// @brief gravity_ 重力，y轴方向980.f
    glm::vec2 gravity_ = {0.0f,980.0f}; 
    float max_speed_ = 500.0f; /// @brief 最大速度（像素/秒）
public:
    PhysicsEngine() = default;

    // 禁止拷贝和移动
    PhysicsEngine(const PhysicsEngine&) = delete;
    PhysicsEngine& operator=(const PhysicsEngine&) = delete;
    PhysicsEngine(PhysicsEngine&&) = delete;
    PhysicsEngine& operator=(PhysicsEngine&&) = delete;

    /// @brief 注册物理组件
    /// @param component 物理组件
    void registerComponent(engine::component::PhysicsComponent* component);

    /// @brief 注销物理组件
    /// @param component 
    void unregisterComponent(engine::component::PhysicsComponent* component);
    void update(float delta_time); ///< @brief 更新物理引擎

    // setters and getters
    void setGravity(const glm::vec2& gravity) { gravity_ = gravity; }
    glm::vec2 getGravity() const { return gravity_; }
    void setMaxSpeed(float max_speed) { max_speed_ = max_speed; }
    float getMaxSpeed() const { return max_speed_; }
};
}