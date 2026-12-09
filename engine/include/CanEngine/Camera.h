#pragma once
#include <glm/glm.hpp>

namespace CanEngine{
    enum class CameraDirection
    {
        Forward,
        Backward,
        Left,
        Right,
        Up,
        Down
    };

    class Camera{
        public:
        Camera();
        void SetPosition(const glm::vec3& position);
        void SetForward(const glm::vec3& forward);
        void SetUp(const glm::vec3& up);
        glm::mat4 GetViewMatrix() const;
        void SetPerspective(const float fov);
        void SetAspectRatio(const int width, const int height);
        glm::mat4 GetProjectionMatrix() const;
        void Move(CameraDirection direction, float speed, float deltaTime);
        void Rotate(float yawOffset, float pitchOffset);
        private:
        void UpdateProjectionMatrix();
        void UpdateCameraDirection();
        glm::vec3 position;
        glm::vec3 forward;
        glm::vec3 up;
        glm::mat4 projectionMatrix;
        float aspectRatio;
        float fieldOfView;
        float nearPlane;
        float farPlane;
        float yaw;
        float pitch;
    };
}