
#include <CanEngine/Application.h>
#include <CanEngine/Image.h>
#include <CanEngine/Texture.h>
#include <CanEngine/Log.h>

int main()
{
    CanEngine::Application application;

    if (!application.Start())
    {
        return -1;
    }

    {
        CanEngine::Image image;

        if (!image.Load("assets/images/test.png"))
        {
            CanEngine::Log::Error("Image cannot be loaded");
            application.Shutdown();
            return -1;
        }

        CanEngine::Texture texture;

        if (!texture.Initialize(
            image.GetData(),
            image.GetWidth(),
            image.GetHeight(),
            image.GetChannels()
        ))
        {
            CanEngine::Log::Error("Texture cannot be initialized");
            application.Shutdown();
            return -1;
        }

        image.UnLoad();

        application.Run(texture);

    }

    application.Shutdown();

    return 0;
}
