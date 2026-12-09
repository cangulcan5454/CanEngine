#include <CanEngine/Camera.h>
#include <glm/gtc/matrix_transform.hpp>

namespace CanEngine{
    Camera::Camera()
        :position(0, 0, 3),
         forward(0, 0, -1),
         up(0, 1, 0),
         projectionMatrix(1.0f),
         aspectRatio(1.777f),
         fieldOfView(45.0f),
         nearPlane(0.1f),
         farPlane(100.0f),
         yaw(-90.0f),
         pitch(0.0f)
    {
        UpdateProjectionMatrix();
    }

    void Camera::SetPosition(const glm::vec3& position){
        this->position = position;
    }

    void Camera::SetForward(const glm::vec3& forward){
        this->forward = glm::normalize(forward);
        yaw = glm::degrees(atan2(forward.z,forward.x));
        pitch = glm::degrees(asin(forward.y));
    }

    void Camera::SetUp(const glm::vec3& up){
        this->up = up;
    }

    glm::mat4 Camera::GetViewMatrix() const{
        return glm::lookAt(
        position,
        position + forward,
        up
        );
    }

    void Camera::SetPerspective(const float fov){
        fieldOfView = fov;
        UpdateProjectionMatrix();
    }

    void Camera::SetAspectRatio(const int width, const int height){
        if (height > 0  && width > 0)
        {
        aspectRatio = static_cast<float>(width) / static_cast<float>(height);
        UpdateProjectionMatrix();
        }
    }

    glm::mat4 Camera::GetProjectionMatrix() const{
        return projectionMatrix;
    }

    void Camera::UpdateProjectionMatrix(){
        projectionMatrix = glm::perspective(
            glm::radians(fieldOfView),
            aspectRatio,
            nearPlane,
            farPlane
        );
    }

    void Camera::UpdateCameraDirection(){
        forward.x = cos(glm::radians(yaw)) * cos(glm::radians(pitch));
        forward.y = sin(glm::radians(pitch));
        forward.z = sin(glm::radians(yaw)) * cos(glm::radians(pitch));
        forward = glm::normalize(forward);
    }

    void Camera::Move(CameraDirection direction, float speed, float deltaTime)
    {
        const glm::vec3 worldUp(0.0f, 1.0f, 0.0f);

        glm::vec3 horizontalForward = forward;
        horizontalForward.y = 0.0f;

        if (glm::length(horizontalForward) > 0.0f)
        {
            horizontalForward = glm::normalize(horizontalForward);
        }

        const glm::vec3 right = glm::normalize(
            glm::cross(horizontalForward, worldUp)
        );

        switch (direction)
        {
            case CameraDirection::Forward:
                position += horizontalForward * speed * deltaTime;
                break;

            case CameraDirection::Backward:
                position -= horizontalForward * speed * deltaTime;
                break;

            case CameraDirection::Left:
                position -= right * speed * deltaTime;
                break;

            case CameraDirection::Right:
                position += right * speed * deltaTime;
                break;
        }
    }

    void Camera::Rotate(float yawOffset, float pitchOffset){
        yaw += yawOffset;
        pitch += pitchOffset;
        pitch = glm::clamp(pitch, -89.0f, 89.0f);
        UpdateCameraDirection();
    }
}