#include <CanEngine/Application.h>
#include <CanEngine/Image.h>
#include <CanEngine/Log.h>

int main()
{
    CanEngine::Application application;
    CanEngine::Image image;
    application.Start();
    image.Load("assets/images/test.png");
    CanEngine::Log::Info(std::to_string(image.GetWidth()));
    CanEngine::Log::Info(std::to_string(image.GetHeight()));
    CanEngine::Log::Info(std::to_string(image.GetChannels()));
    image.UnLoad();
    application.Run();

    return 0;
}
