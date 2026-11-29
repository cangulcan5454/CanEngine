#define STB_IMAGE_IMPLEMENTATION
#include<stb_image.h>
#include <CanEngine/Image.h>

namespace CanEngine{
    Image::~Image(){
        UnLoad();
    }
    bool Image::Load(const std::string& filepath){
        UnLoad();

        data = stbi_load(filepath.c_str(), &width, &height, &channels, 0);

        return data != nullptr;

    }

    void Image::UnLoad(){
        if (data != nullptr){
        stbi_image_free(data);
        data = nullptr;
        }
        width = 0;
        height = 0;
        channels = 0;
    }

    int Image::GetWidth() const{
        return width;
    }

    
    int Image::GetHeight() const{
        return height;
    }

    int Image::GetChannels() const{
        return channels;
    }

    const unsigned char* Image::GetData() const{
        return data;
    }
}