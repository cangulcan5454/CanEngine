#pragma once
#include <CanEngine/Engine.h>

namespace CanEngine
{
    class Application
    {
    public:
        bool Start();
        void Run();
        void Shutdown();
    private:
        Engine engine;

    };
}