#include <CanEngine/Transform.h>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/trigonometric.hpp>

namespace CanEngine{
    Transform::Transform()
        :position(0.0f, 0.0f, 0.0f),
         rotation(0.0f),
         scale(1.0f, 1.0f, 1.0f)
    {

    }

    void Transform::SetPosition(const glm::vec3& position){
        this->position = position;
    }

    void Transform::SetRotation(const glm::vec3& rotation){
        this->rotation =rotation;
    }

    void Transform::SetScale(const glm::vec3& scale){
        this->scale = scale;
    }

    const glm::vec3& Transform::GetPosition() const{
        return position;
    }
        
    const glm::vec3& Transform::GetRotation() const{
        return rotation;
    }

    const glm::vec3& Transform::GetScale() const{
        return scale;
    }
        
    glm::mat4 Transform::GetModelMatrix() const{
        glm::mat4 model(1.0f);
        model = glm::translate(model, position);
        model = glm::rotate(model, glm::radians(rotation.x), glm::vec3(1.0f, 0.0f, 0.0f));
        model = glm::rotate(model, glm::radians(rotation.y), glm::vec3(0.0f, 1.0f, 0.0f));
        model = glm::rotate(model, glm::radians(rotation.z), glm::vec3(0.0f, 0.0f, 1.0f));
        model = glm::scale(model, scale);
        return model;
    }
}