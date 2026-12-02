#pragma once

namespace CanEngine{
    class Texture{
        public:
        Texture() = default;
        ~Texture();
        Texture(const Texture&) = delete;  
        Texture& operator=(const Texture&) = delete;
        bool Initialize(const unsigned char* data, int width, int height, int channels);
        void Bind(unsigned int slot);
        void UnBind();
        private:
        unsigned int textureID = 0;
        int width = 0;
        int height = 0;
        int channels = 0;
    };
}