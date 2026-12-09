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
        const float rotationSpeed = 60.0f;
        const float cameraSpeed = 5.0f;
        engine.Run(
            [&](float deltaTime)
            {

                if (engine.IsKeyPressed(GLFW_KEY_W))
                {
                    camera.Move(CanEngine::CameraDirection::Forward, cameraSpeed, deltaTime);
                }
                if (engine.IsKeyPressed(GLFW_KEY_S))
                {
                    camera.Move(CanEngine::CameraDirection::Backward, cameraSpeed, deltaTime);
                }
                if (engine.IsKeyPressed(GLFW_KEY_A))
                {
                    camera.Move(CanEngine::CameraDirection::Left, cameraSpeed, deltaTime);
                }
                if (engine.IsKeyPressed(GLFW_KEY_D))
                {
                    camera.Move(CanEngine::CameraDirection::Right, cameraSpeed, deltaTime);
                }

                if (engine.IsKeyPressed(GLFW_KEY_UP))
                {
                    camera.Rotate(0.0f, rotationSpeed * deltaTime);
                }
                if (engine.IsKeyPressed(GLFW_KEY_DOWN))
                {
                    camera.Rotate(0.0f, -rotationSpeed * deltaTime);
                }
                if (engine.IsKeyPressed(GLFW_KEY_RIGHT))
                {
                    camera.Rotate(rotationSpeed * deltaTime, 0.0f);
                }
                if (engine.IsKeyPressed(GLFW_KEY_LEFT))
                {
                    camera.Rotate(-rotationSpeed * deltaTime, 0.0f);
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