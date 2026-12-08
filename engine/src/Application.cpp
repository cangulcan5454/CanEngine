#include <CanEngine/Application.h>
#include <CanEngine/Log.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <string>


namespace CanEngine
{
   bool Application::Start()
   {
        if (!engine.Initialize())
        {
            Log::Error("Engine initialization failed!");
            return false;
        }
        Log::Info("Application started");
        return true;
   }

   void Application::Run(Texture& textureA, Texture& textureB, Transform& transform, Camera& camera)
   {
        engine.Run(
            [&](float deltaTime)
            {
                if (engine.IsKeyPressed(GLFW_KEY_W))
                {
                    camera.Move(CanEngine::CameraDirection::Forward, 5.0f, deltaTime);
                }
                if (engine.IsKeyPressed(GLFW_KEY_S))
                {
                    camera.Move(CanEngine::CameraDirection::Backward, 5.0f, deltaTime);
                }
                if (engine.IsKeyPressed(GLFW_KEY_A))
                {
                    camera.Move(CanEngine::CameraDirection::Left, 5.0f, deltaTime);
                }
                if (engine.IsKeyPressed(GLFW_KEY_D))
                {
                    camera.Move(CanEngine::CameraDirection::Right, 5.0f, deltaTime);
                }

                if (engine.IsKeyJustPressed(GLFW_KEY_E))
                {
                    Log::Info("E key is just pressed!");
                } 

                double mouseX;
                double mouseY;
                
                engine.GetMousePosition(mouseX,mouseY);

                if(engine.IsMouseButtonPressed(GLFW_MOUSE_BUTTON_LEFT))
                {
                    Log::Info("Left click is pressed");
                    Log::Info("mouseX = " + std::to_string(mouseX) + "mouseY = " + std::to_string(mouseY));
                }
                glm::vec3 rotation = transform.GetRotation();

                rotation.z += 90.0f * deltaTime;

                transform.SetRotation(rotation);
            
            }, textureA, textureB, transform, camera);
    }

    void Application::Shutdown(){
         engine.Shutdown();
    }
}