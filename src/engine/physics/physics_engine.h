#pragma once
#include "glm/vec2.hpp"
#include <vector>
namespace engine::component{
    class PhysicsComponent;
}
namespace engine::object {
    class GameObject;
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
/// @brief 存储本帧发生的 GameObject 碰撞对 （每次 update 开始时清空）
    std::vector<std::pair<engine::object::GameObject*, engine::object::GameObject*>> collision_pairs_;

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
    void checkObjectCollisions();       ///< @brief 检测并处理对象之间的碰撞，并记录需要游戏逻辑处理的碰撞对。

    // setters and getters
    void setGravity(const glm::vec2& gravity) { gravity_ = gravity; }
    glm::vec2 getGravity() const { return gravity_; }
    void setMaxSpeed(float max_speed) { max_speed_ = max_speed; }
    float getMaxSpeed() const { return max_speed_; }
    const std::vector<std::pair<engine::object::GameObject*, engine::object::GameObject*>>& getCollisionPairs() const {
        return collision_pairs_;
    };
};
}