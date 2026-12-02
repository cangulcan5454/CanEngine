#pragma once
#include <CanEngine/Engine.h>
#include <CanEngine/Texture.h>

namespace CanEngine
{
    class Application
    {
    public:
        bool Start();
        void Run(Texture& textureA, Texture& textureB);
        void Shutdown();
    private:
        Engine engine;

    };
}