#include <CanEngine/Texture.h>
#include <glad/gl.h>

namespace CanEngine{
    Texture::~Texture(){
        if (textureID != 0)
        {
            glDeleteTextures(1, &textureID);
            textureID = 0;
        }
    }

    bool Texture::Initialize(const unsigned char* data, int width, int height, int channels){

        if(data == nullptr || width <= 0 || height <= 0 || (channels != 3 && channels != 4))
        {
            return false;
        }
        this->width = width;
        this->height = height;
        this->channels = channels;

        if (textureID != 0)
        {
            glDeleteTextures(1, &textureID);
        }

        glGenTextures(1, &textureID);
        Bind(0);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

        glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
        if (channels == 3)
        {
            glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, width, height, 0, GL_RGB, GL_UNSIGNED_BYTE, data);
        }
        else if (channels == 4)
        {
            glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, width, height, 0, GL_RGBA, GL_UNSIGNED_BYTE, data);
        }
        glPixelStorei(GL_UNPACK_ALIGNMENT, 4);
        UnBind();
        return true;
    }

    void Texture::Bind(unsigned int slot){
        glActiveTexture(GL_TEXTURE0 + slot);
        glBindTexture(GL_TEXTURE_2D, textureID);
    }
    
    void Texture::UnBind(){
        glBindTexture(GL_TEXTURE_2D, 0);
    }
}