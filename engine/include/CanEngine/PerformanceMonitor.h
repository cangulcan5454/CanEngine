#pragma once

namespace CanEngine{
    class PerformanceMonitor{
        public:
        void Update(float deltaTime);
        float GetFPS() const;
        float GetFrameTime() const;
        private:
        float fps = 0;
        float frameTime = 0;
        int frameCount = 0;
        float totalDeltaTime = 0;
    };
}