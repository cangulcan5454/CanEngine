#pragma once
#include <glm/glm.hpp>

namespace CanEngine{
    class Transform
    {
    public:
        Transform();

        void SetPosition(const glm::vec3& position);
        void SetRotation(const glm::vec3& rotation);
        void SetScale(const glm::vec3& scale);

        const glm::vec3& GetPosition() const;
        const glm::vec3& GetRotation() const;
        const glm::vec3& GetScale() const;

        glm::mat4 GetModelMatrix() const;

    private:
        glm::vec3 position;
        glm::vec3 rotation;
        glm::vec3 scale;
    };
}