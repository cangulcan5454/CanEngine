#include <CanEngine/PerformanceMonitor.h>
#include <CanEngine/Log.h>

namespace CanEngine{
    void PerformanceMonitor::Update(float deltaTime){
        frameCount++;
        totalDeltaTime += deltaTime;
        if (totalDeltaTime >= 1)
        {
            fps = frameCount/totalDeltaTime;
            frameTime = 1000.0f/fps;
            Log::Info(std::to_string(fps)+ "(" + std::to_string(frameTime) + "ms)");
            totalDeltaTime -= 1.0f;
            frameCount = 0;
        }
        
    }

    float PerformanceMonitor::GetFPS() const{
        return fps;
    }
    
    float PerformanceMonitor::GetFrameTime() const{
        return frameTime;
    }
}