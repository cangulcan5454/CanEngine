#include <CanEngine/Shader.h>
#include <CanEngine/Log.h>
#include <glad/gl.h>
#include <glm/gtc/type_ptr.hpp>
#include <vector>
#include <fstream>
#include <sstream>

namespace CanEngine{
    Shader::Shader(const std::string& vertexPath, const std::string& fragmentPath)
        : vertexPath(vertexPath),
        fragmentPath(fragmentPath)
    {
    }

    void Shader::SetUniform4f(const std::string& name, float x, float y, float z, float w){
        int location = glGetUniformLocation(shaderProgram, name.c_str());
        if(location == -1)
        {
            Log::Warning("uniform location could not find");
            return;
        }
        
        glUniform4f(location, x, y, z, w);
    }

    void Shader::SetUniform1i(const std::string& name, int value){
        int location = glGetUniformLocation(shaderProgram, name.c_str());
        if(location == -1)
        {
            Log::Warning("uniform location could not find");
            return;
        }
        
        glUniform1i(location, value);
    }

    void Shader::SetUniformMat4(const std::string& name, const glm::mat4& model){
        int location = glGetUniformLocation(shaderProgram, name.c_str());
        if(location == -1)
        {
            Log::Warning("uniform location could not find");
            return;
        }

        glUniformMatrix4fv(
            location,
            1,
            GL_FALSE,
            glm::value_ptr(model)
        );
    }

    bool Shader::Initialize(){

        if (initialized)
        {
            return false;
        }

        std::ifstream vertexFile(vertexPath);
        if (!vertexFile.is_open())
        {
            Log::Error("Failed to open vertex shader: " + vertexPath);
            return false;
        }
        std::stringstream vertexBuffer;
        vertexBuffer << vertexFile.rdbuf();
        std::string vertexSource = vertexBuffer.str();
        const char* vertexShaderSource = vertexSource.c_str();

        std::ifstream fragmentFile(fragmentPath);
        if (!fragmentFile.is_open())
        {
            Log::Error("Failed to open fragment shader: " + fragmentPath);
            return false;
        }
        std::stringstream fragmentBuffer;
        fragmentBuffer << fragmentFile.rdbuf();
        std::string fragmentSource = fragmentBuffer.str();
        const char* fragmentShaderSource = fragmentSource.c_str();

        unsigned int vertexShader;
        vertexShader = glCreateShader(GL_VERTEX_SHADER);
        if (vertexShader == 0) {
            return false;
        }
        glShaderSource(vertexShader, 1, &vertexShaderSource, nullptr);
        glCompileShader(vertexShader);
        int success;
        glGetShaderiv(vertexShader, GL_COMPILE_STATUS, &success);
        if (success == GL_FALSE)
        {
            int logLength = 0;
            glGetShaderiv(vertexShader, GL_INFO_LOG_LENGTH, &logLength);
            std::vector<char> infoLog(logLength);
            
            glGetShaderInfoLog(
                vertexShader,
                logLength,
                nullptr,
                infoLog.data()
            );

            Log::Error(infoLog.data());
            glDeleteShader(vertexShader);
            return false;
        }

        unsigned int fragmentShader;
        fragmentShader = glCreateShader(GL_FRAGMENT_SHADER);
        if (fragmentShader == 0) {
            glDeleteShader(vertexShader);
            return false;
        }
        glShaderSource(fragmentShader, 1, &fragmentShaderSource, nullptr);
        glCompileShader(fragmentShader);
        glGetShaderiv(fragmentShader, GL_COMPILE_STATUS, &success);
        if (success == GL_FALSE)
        {
            int logLength = 0;
            glGetShaderiv(fragmentShader, GL_INFO_LOG_LENGTH, &logLength);
            std::vector<char> infoLog(logLength);

            glGetShaderInfoLog(
                fragmentShader,
                logLength,
                nullptr,
                infoLog.data()
            );

            Log::Error(infoLog.data());
            glDeleteShader(vertexShader);
            glDeleteShader(fragmentShader);
            return false;
        }

        shaderProgram = glCreateProgram();
        if (shaderProgram == 0) {
            glDeleteShader(vertexShader);
            glDeleteShader(fragmentShader);
            return false;
        }
        glAttachShader(shaderProgram, vertexShader);
        glAttachShader(shaderProgram, fragmentShader);
        glLinkProgram(shaderProgram);
        glGetProgramiv(shaderProgram, GL_LINK_STATUS, &success);
        if (success == GL_FALSE)
        {
            int logLength = 0;
            glGetProgramiv(shaderProgram, GL_INFO_LOG_LENGTH, &logLength);
            std::vector<char> infoLog(logLength);

            glGetProgramInfoLog(
                shaderProgram,
                logLength,
                nullptr,
                infoLog.data()
            );

            Log::Error(infoLog.data());
            glDeleteShader(vertexShader);
            glDeleteShader(fragmentShader);
            glDeleteProgram(shaderProgram);
            shaderProgram = 0;
            return false;
        }

        glDeleteShader(vertexShader);
        glDeleteShader(fragmentShader);
    
        initialized = true;

        return true;
    }

    void Shader::Use(){
        if (IsValid())
        {
        glUseProgram(shaderProgram);
        }
    }

    void Shader::Shutdown(){
        glDeleteProgram(shaderProgram);
        shaderProgram = 0;
        initialized = false;
    }

    bool Shader::IsValid() const{

       return initialized && shaderProgram != 0;
    }


        
}