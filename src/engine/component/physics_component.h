#pragma once
#include "component.h"
#include "glm/vec2.hpp"

namespace engine::physics {
    class PhysicsEngine; ///< 前向声明物理组件
}

namespace engine::component {
class TransformComponent;  ///< 前向声明 TransformComponent

class PhysicsComponent final: public Component {
    friend class engine::object::GameObject;        // 它需要调用Component的init方法
public:
    glm::vec2 velocity_{0.0f, 0.0f}; ///< @brief 速度（像素/秒）
private:
    engine::physics::PhysicsEngine* physics_engine_ = nullptr; ///< @brief 指向物理引擎的指针
    TransformComponent* transform_ = nullptr; ///< @brief 指向 TransformComponent 的指针
    
    glm::vec2 force_ = {0.0f,0.0f}; ///< @brief 作用在物体上的力（牛顿）
    float mass_ = 1.0f;              ///< @brief 质量（千克），不能为0
    bool use_gravity_ = true;  ///< @brief 是否受重力影响
    bool enabled_ = true;    ///< @brief 组件是否激活

public:
    PhysicsComponent(engine::physics::PhysicsEngine* physics_engine, bool use_gravity = true, float mass = 1.0f);
    ~PhysicsComponent() override =default;

    // 禁止拷贝和移动，组件通常不应被拷贝或移动（更改owner_就相当于移动）
    PhysicsComponent(const PhysicsComponent&) = delete;
    PhysicsComponent& operator=(const PhysicsComponent&) = delete;
    PhysicsComponent(PhysicsComponent&&) = delete;
    PhysicsComponent& operator=(PhysicsComponent&&) = delete;

    // PhysicsEngine使用的物理方法
    void addForce(const glm::vec2& force){if(enabled_) force_ += force; }
    void clearForce() { force_ = {0.0f,0.0f}; }
    const glm::vec2& getForce() const { return force_; }
    float getMass() const {return mass_;}
    bool isEnabled() const { return enabled_; }
    bool isUseGravity() const { return use_gravity_; }

    // setters and getters
    void setEnabled(bool enabled) { enabled_ = enabled; }
    void setMass(float mass) { mass_ =(mass>=0.0f)?mass : 1.0f; }
    void setUseGravity(bool use_gravity) { use_gravity_ = use_gravity; }
    void setVelocity(const glm::vec2& velocity) { velocity_ = velocity; }
    const glm::vec2& getVelocity() const { return velocity_; }
    TransformComponent* getTransform() const { return transform_; }

private:
    void init() override;
    void update(float,engine::core::Context&) override{}
    void clean() override;
};
}