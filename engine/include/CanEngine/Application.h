#pragma once
#include <CanEngine/Engine.h>
#include <CanEngine/Texture.h>
#include <CanEngine/Transform.h>

namespace CanEngine
{
    class Application
    {
    public:
        bool Start();
        void Run(Texture& textureA, Texture& textureB, Transform& transform);
        void Shutdown();
    private:
        Engine engine;

    };
}