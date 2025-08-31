#include "physics_engine.h"
#include "spdlog/spdlog.h"
#include "../component/physics_component.h"
#include "../component/transform_component.h"
#include "glm/glm.hpp"
namespace engine::physics {
void PhysicsEngine::registerComponent(engine::component::PhysicsComponent *component){
    components_.push_back(component);
    spdlog::trace("物理组件注册完成.");
}

void PhysicsEngine::unregisterComponent(engine::component::PhysicsComponent *component)
{
    // 使用 remove-rease 方法安全的移除指针
    // 将要移除的元素放在容器末尾，然后使用 erase 删除
    auto it = std::remove(components_.begin(), components_.end(), component);
    components_.erase(it, components_.end());
    spdlog::trace("物理组件注销完成。");
}
void PhysicsEngine::update(float delta_time)
{
    for(auto* pc :components_){
        if(!pc || !pc->isEnabled()){ 
            continue;
        }

        // 应用重力
        if(pc->isUseGravity()){
            // F = g * m
            pc->addForce(gravity_*pc->getMass());
            //TODO 添加其它力
        }

        //更新 速度 v = a * dt
        pc->velocity_ += (pc->getForce() / pc->getMass()) * delta_time;
        //更新 位置
        pc->clearForce(); //清除当前帧的力

        // 更新位置 S += v * dt
        auto* tc = pc->getTransform();
        if(tc){
            tc->translate(pc->velocity_ * delta_time);
        }

        // 限制最大速度： v = min(v,max_speed)
        pc->velocity_ = glm::clamp(pc->velocity_,-max_speed_,max_speed_);
    }
}
}