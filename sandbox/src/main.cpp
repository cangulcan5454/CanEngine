#include <GLM/ext.hpp>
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

        application.Run(textureA,textureB);

    }
    
    glm::mat4 model(1.0f);
    model = glm::translate(model, glm::vec3(3.0f, 0.0f, 0.0f));
    model = glm::rotate(
        model,
        glm::radians(90.0f),
        glm::vec3(0.0f, 0.0f, 1.0f)
    );
    model = glm::scale(model, glm::vec3(2.0f, 2.0f, 1.0f));
    glm::vec4 position(1.0f, 0.0f, 0.0f, 1.0f);
    glm::vec4 result = model * position;
    CanEngine::Log::Info(std::to_string(result.x)+ std::to_string(result.y) +" "+ std::to_string(result.z));

    application.Shutdown();

    return 0;
}
