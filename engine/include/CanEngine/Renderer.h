#pragma once
#include <CanEngine/VertexBuffer.h>
#include <CanEngine/VertexArray.h>
#include <CanEngine/IndexBuffer.h>
#include <CanEngine/Shader.h>
#include <CanEngine/Texture.h>

namespace CanEngine{
    class Renderer{
        public:
        Renderer();
        bool Initialize();
        void Render(float x,float y, float z, float w);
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

           Vertex vertices[4] = {
                {{ -0.5f, 0.5f, 0.0f}, {0.0f, 1.0f}},
                {{ 0.5f, 0.5f, 0.0f}, {1.0f, 1.0f}},
                {{-0.5f, -0.5f, 0.0f}, {0.0f, 0.0f}},
                {{ 0.5f, -0.5f, 0.0f}, {1.0f, 0.0f}}
            };
            
            unsigned int indices[6] = {0, 1, 2, 2, 1, 3};

            VertexArray vertexArray;
            VertexBuffer vertexBuffer;
            IndexBuffer indexBuffer;
            Shader shader;
    };
}