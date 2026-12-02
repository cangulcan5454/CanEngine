#include <CanEngine/Renderer.h>
#include <glad/gl.h>
#include <cstddef>


namespace CanEngine{

    Renderer::Renderer()
        : vertexBuffer(vertices, sizeof(vertices)),
        indexBuffer(indices, sizeof(indices) / sizeof(indices[0])),
        shader("assets/shaders/Basic.vert", "assets/shaders/Basic.frag")
    {
    }

    bool Renderer::Initialize(){
        if (initialized)
        {
            return false;
        }
        vertexArray.SetAttribute(0, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, position));
        vertexArray.SetAttribute(1, 2, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, texCoord));
        if (!shader.Initialize())
        {
            return false;
        }

        initialized = true;
        return true;
    }

    void Renderer::Render(float x, float y, float z, float w){
            shader.Use();
            //shader.SetUniform4f("uColor", x, y, z, w);
            glActiveTexture(GL_TEXTURE0);
            if(texture == nullptr)
            {
                return;
            }
            texture->Bind();
            shader.SetUniform1i("uTexture", 0);
            vertexArray.Bind();
            glDrawElements(
                GL_TRIANGLES,
                indexBuffer.GetCount(),
                GL_UNSIGNED_INT,
                nullptr
            );
    }

    void Renderer::SetTexture(Texture& texture){
        this->texture = &texture;
    }

    void Renderer::Shutdown(){
        initialized = false;
        shader.Shutdown();
    }
}