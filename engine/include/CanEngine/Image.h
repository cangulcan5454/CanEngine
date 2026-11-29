#pragma once
#include <string>

namespace CanEngine{
    class Image{
        public:
        Image() = default;
        ~Image();
        Image(const Image&) = delete;  
        Image& operator=(const Image&) = delete; 
        bool Load(const std::string& filepath);
        void UnLoad();
        int GetWidth() const;
        int GetHeight() const;
        int GetChannels() const;
        const unsigned char* GetData() const;
        private:
        int width = 0;
        int height = 0;
        int channels = 0;
        unsigned char* data = nullptr;
    };
}