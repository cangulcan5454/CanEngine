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
         farPlane(100.0f)
    {
        UpdateProjectionMatrix();
    }

    void Camera::SetPosition(const glm::vec3& position){
        this->position = position;
    }

    void Camera::SetForward(const glm::vec3& forward){
        this->forward = glm::normalize(forward);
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
}