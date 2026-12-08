#include <CanEngine/Application.h>
#include <CanEngine/Image.h>
#include <CanEngine/Texture.h>  
#include <CanEngine/Log.h>
#include <CanEngine/Transform.h>
#include <CanEngine/Camera.h>

int main()
{
    CanEngine::Application application;

    if (!application.Start())
    {
        return -1;
    }

    {
        CanEngine::Image imageA;
        CanEngine::Image imageB;

        if (!imageA.Load("assets/images/test.png") || !imageB.Load("assets/images/test2.png"))
        {
            CanEngine::Log::Error("Image cannot be loaded");
            application.Shutdown();
            return -1;
        }

        CanEngine::Texture textureA;
        CanEngine::Texture textureB;

        if (!textureA.Initialize(
            imageA.GetData(),
            imageA.GetWidth(),
            imageA.GetHeight(),
            imageA.GetChannels()
        ))
        {
            CanEngine::Log::Error("Texture cannot be initialized");
            application.Shutdown();
            return -1;
        }

        if (!textureB.Initialize(
            imageB.GetData(),
            imageB.GetWidth(),
            imageB.GetHeight(),
            imageB.GetChannels()
        ))
        {
            CanEngine::Log::Error("Texture cannot be initialized");
            application.Shutdown();
            return -1;
        }

        imageA.UnLoad();
        imageB.UnLoad();

        CanEngine::Transform transform;
        CanEngine::Camera camera;

        application.Run(textureA,textureB, transform, camera);

    }

    application.Shutdown();

    return 0;
}
