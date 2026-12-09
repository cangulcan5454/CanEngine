#include <CanEngine/Renderer.h>
#include <CanEngine/Log.h>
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
        glEnable(GL_DEPTH_TEST);
        vertexArray.SetAttribute(0, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, position));
        vertexArray.SetAttribute(1, 2, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, texCoord));
        if (!shader.Initialize())
        {
            return false;
        }

        initialized = true;
        return true;
    }

    void Renderer::Render(const glm::mat4& model, const glm::mat4& view, const glm::mat4& projection){
        if (texture[0] == nullptr || texture[1] == nullptr)
        {
            return;
        }
        shader.Use();
        //shader.SetUniform4f("uColor", x, y, z, w);
        shader.SetUniformMat4("uModel", model);
        shader.SetUniformMat4("uView", view);
        shader.SetUniformMat4("uProjection", projection);
        texture[0]->Bind(0);
        texture[1]->Bind(1);

        shader.SetUniform1i("uTexture0", 0);
        shader.SetUniform1i("uTexture1", 1);

        vertexArray.Bind();
        glDrawElements(
            GL_TRIANGLES,
            indexBuffer.GetCount(),
            GL_UNSIGNED_INT,
            nullptr
        );
    }

    void Renderer::SetTexture(unsigned int slot, Texture& texture){
        if (slot >= 2)
        {
            Log::Warning("Invalid texture slot");
            return;
        }
        this->texture[slot] = &texture;
    }

    void Renderer::Shutdown(){
        initialized = false;
        shader.Shutdown();
    }
}