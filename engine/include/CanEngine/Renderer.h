#pragma once
#include <CanEngine/VertexBuffer.h>
#include <CanEngine/VertexArray.h>
#include <CanEngine/IndexBuffer.h>
#include <CanEngine/Shader.h>
#include <CanEngine/Texture.h>
#include <glm/glm.hpp>

namespace CanEngine{
    class Renderer{
        public:
        Renderer();
        bool Initialize();
        void Render(const glm::mat4& model, const glm::mat4& view, const glm::mat4& projection);
        void SetTexture(unsigned int slot, Texture& texture);
        void Shutdown();
        private:
            bool initialized = false;
            Texture* texture[2] = {nullptr, nullptr};
            struct Vertex
            {
                float position[3];
                float texCoord[2];
            };

           Vertex vertices[24] = {
                {{ -0.5f, 0.5f, 0.5f}, {0.0f, 1.0f}},
                {{ 0.5f, 0.5f, 0.5f}, {1.0f, 1.0f}},
                {{-0.5f, -0.5f, 0.5f}, {0.0f, 0.0f}},
                {{ 0.5f, -0.5f, 0.5f}, {1.0f, 0.0f}},

                {{ -0.5f, 0.5f, -0.5f}, {0.0f, 1.0f}},
                {{ 0.5f, 0.5f, -0.5f}, {1.0f, 1.0f}},
                {{-0.5f, -0.5f, -0.5f}, {0.0f, 0.0f}},
                {{ 0.5f, -0.5f, -0.5f}, {1.0f, 0.0f}},

                {{ -0.5f, 0.5f, -0.5f}, {0.0f, 1.0f}},
                {{ -0.5f, 0.5f, 0.5f}, {1.0f, 1.0f}},
                {{-0.5f, -0.5f, -0.5f}, {0.0f, 0.0f}},
                {{ -0.5f, -0.5f, 0.5f}, {1.0f, 0.0f}},

                {{ 0.5f, 0.5f, -0.5f}, {0.0f, 1.0f}},
                {{ 0.5f, 0.5f, 0.5f}, {1.0f, 1.0f}},
                {{0.5f, -0.5f, -0.5f}, {0.0f, 0.0f}},
                {{ 0.5f, -0.5f, 0.5f}, {1.0f, 0.0f}},

                {{ -0.5f, 0.5f, -0.5f}, {0.0f, 1.0f}},
                {{ -0.5f, 0.5f, 0.5f}, {1.0f, 1.0f}},
                {{0.5f, 0.5f, -0.5f}, {0.0f, 0.0f}},
                {{ 0.5f, 0.5f, 0.5f}, {1.0f, 0.0f}},

                {{ -0.5f, -0.5f, -0.5f}, {0.0f, 1.0f}},
                {{ -0.5f, -0.5f, 0.5f}, {1.0f, 1.0f}},
                {{0.5f, -0.5f, -0.5f}, {0.0f, 0.0f}},
                {{ 0.5f, -0.5f, 0.5f}, {1.0f, 0.0f}}
            };
            
            unsigned int indices[36] = {0, 1, 2, 2, 1, 3, 
                                        4, 5, 6, 6, 5, 7, 
                                        8, 9, 10, 10, 9, 11, 
                                        12, 13, 14, 14, 13, 15,
                                        16, 17, 18, 18, 17, 19,
                                        20, 21, 22, 22, 21, 23};

            VertexArray vertexArray;
            VertexBuffer vertexBuffer;
            IndexBuffer indexBuffer;
            Shader shader;
    };
}