#include <CanEngine/Engine.h>
#include <CanEngine/Log.h>
#include <CanEngine/Renderer.h>
#include <CanEngine/PerformanceMonitor.h>
#include <glad/gl.h>
#include <chrono>
#include <GLM/ext.hpp>

namespace CanEngine
{
    Engine::Engine()
        :input(window)
    {
    }


    void Engine::Run(std::function<void(float)> onUpdate, Texture& textureA, Texture& textureB, Transform& transform, Camera& camera)
    {

        if (!initialized)
        {
            Log::Error("Engine is not initialized!");
            return;
        }   


        auto previousTime = std::chrono::steady_clock::now();

        glClearColor(1.0f, 1.0f, 1.0f, 1.0f);

        Renderer renderer;

        int framebufferWidth;
        int framebufferHeight;

        glfwGetFramebufferSize(
            window.GetNativeWindow(),
            &framebufferWidth,
            &framebufferHeight
        );

        glViewport(0, 0, framebufferWidth, framebufferHeight);

        if (framebufferWidth > 0 && framebufferHeight > 0)
        {
            camera.SetAspectRatio(framebufferWidth, framebufferHeight);
        }
        
        window.SetResizeCallback(
            [&camera](int width, int height)
            {
                glViewport(0, 0, width, height);

                if (width > 0 && height > 0)
                {
                    camera.SetAspectRatio(width, height);
                }
            }
        );

        if (!renderer.Initialize())
        {
            renderer.Shutdown();
            return;
        }
        renderer.SetTexture(0, textureA);
        renderer.SetTexture(1, textureB);

        while (!window.ShouldClose())
        {
            window.PollEvents();    
            auto currentTime = std::chrono::steady_clock::now();

            std::chrono::duration<float> elapsed =
                currentTime - previousTime;

            float deltaTime = elapsed.count();
            previousTime = currentTime;

            if (onUpdate){
            onUpdate(deltaTime);}
            
            glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
            renderer.Render(transform.GetModelMatrix(), camera.GetViewMatrix(), camera.GetProjectionMatrix());
            glfwSwapBuffers(window.GetNativeWindow());
            performanceMonitor.Update(deltaTime);
        }
        renderer.Shutdown();
    }
    bool Engine::Initialize(){

        if (initialized){
            return false;
        }
        if(glfwInit()!=GLFW_TRUE){
            Log::Error("GLFW is not initialized");
            return false;
        }

        if(!window.Create(1280, 720, "CanEngine"))
        {
            glfwTerminate();
            return false;
        }
        
        int gladVersion = gladLoadGL((GLADloadfunc)glfwGetProcAddress);
        if(gladVersion == 0)
        {

            Log::Error("GLAD initialization failed");

            window.Destroy();
            glfwTerminate();
            return false;
        }
        glEnable(GL_BLEND);
        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
        int height = window.GetHeight();
        int width = window.GetWidth();
        glfwGetFramebufferSize(
            window.GetNativeWindow(),
            &width,
            &height
        );
        glViewport(0,0,width,height);
        initialized= true;
        Log::Info("CanEngine initialized. Glad version: " + std::to_string(gladVersion));
        return true;
    }

    void Engine::Shutdown(){
        if(!initialized){
            return;
        }

        window.Destroy();
        glfwTerminate();
        initialized=false;
        Log::Info("CanEngine shutdown.");
    }

    bool Engine::IsKeyPressed(int key) const{
        return input.IsKeyPressed(key);
    }

    bool Engine::IsKeyJustPressed(int key){
        return input.IsKeyJustPressed(key);
    }

    void Engine::GetMousePosition(double& x, double& y) const
    {
        input.GetMousePosition(x,y);
    }

    bool Engine::IsMouseButtonPressed(int button) const
    {
        return input.IsMouseButtonPressed(button);
    }
}