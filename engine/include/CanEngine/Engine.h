#pragma once
#include <functional>
#include <CanEngine/Window.h>
#include <CanEngine/Input.h>
#include <CanEngine/Texture.h>
#include <CanEngine/Transform.h>
#include <CanEngine/Camera.h>
#include <CanEngine/PerformanceMonitor.h>
#include <GLM/glm.hpp>

namespace CanEngine
{
    class Engine
    {
    public:
        Engine();
        bool Initialize();
        void Run(std::function<void(float)> onUpdate, Texture& textureA, Texture& textureB, Transform& transform, Camera& camera);
        void Shutdown();
        bool IsKeyPressed(int key) const;
        bool IsKeyJustPressed(int key);
        void GetMousePosition(double& x, double& y) const;
        bool IsMouseButtonPressed(int button) const;
    private:
        bool initialized = false;
        Window window;
        Input input;
        PerformanceMonitor performanceMonitor;

    };
}
