#pragma once
#include <CanEngine/VertexBuffer.h>
#include <CanEngine/VertexArray.h>
#include <CanEngine/IndexBuffer.h>
#include <CanEngine/Shader.h>

namespace CanEngine{
    class Renderer{
        public:
        Renderer();
        bool Initialize();
        void Render(float x,float y, float z, float w);
        void Shutdown();
        private:
            bool initialized = false;
            struct Vertex
            {
                float position[3];
                float texCoord[2];
            };

           Vertex vertices[3] = {
                {{ 0.0f,  0.5f, 0.0f}, {0.5f, 1.0f}},
                {{-0.5f, -0.5f, 0.0f}, {0.0f, 0.0f}},
                {{ 0.5f, -0.5f, 0.0f}, {1.0f, 0.0f}}
            };
            
            unsigned int indices[3] = {0, 1, 2};

            VertexArray vertexArray;
            VertexBuffer vertexBuffer;
            IndexBuffer indexBuffer;
            Shader shader;
    };
}