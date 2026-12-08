#pragma once
#include <CanEngine/Engine.h>
#include <CanEngine/Texture.h>
#include <CanEngine/Transform.h>
#include <CanEngine/Camera.h>

namespace CanEngine
{
    class Application
    {
    public:
        bool Start();
        void Run(Texture& textureA, Texture& textureB, Transform& transform, Camera& camera);
        void Shutdown();
    private:
        Engine engine;

    };
}