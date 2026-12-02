#pragma once
#include <CanEngine/Engine.h>
#include <CanEngine/Texture.h>

namespace CanEngine
{
    class Application
    {
    public:
        bool Start();
        void Run(Texture& texture);
        void Shutdown();
    private:
        Engine engine;

    };
}