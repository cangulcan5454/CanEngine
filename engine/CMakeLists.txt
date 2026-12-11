find_package(glfw3 3.5 CONFIG REQUIRED)
find_package(glm CONFIG REQUIRED)

add_library(CanEngine STATIC
    src/Engine.cpp
    src/Application.cpp
    src/Log.cpp
    src/Window.cpp
    src/Input.cpp
    src/VertexBuffer.cpp
    src/VertexArray.cpp
    src/IndexBuffer.cpp
    src/Renderer.cpp
    src/Shader.cpp
    src/Image.cpp
    src/Texture.cpp
    src/Transform.cpp
    src/Camera.cpp
    src/PerformanceMonitor.cpp
    include/CanEngine/Engine.h
    include/CanEngine/Application.h
    include/CanEngine/Log.h
    include/CanEngine/Window.h
    include/CanEngine/Input.h
    include/CanEngine/VertexBuffer.h
    include/CanEngine/VertexArray.h
    include/CanEngine/IndexBuffer.h
    include/CanEngine/Renderer.h
    include/CanEngine/Shader.h
    include/CanEngine/Image.h
    include/CanEngine/Texture.h
    include/CanEngine/Transform.h
    include/CanEngine/Camera.h
    include/CanEngine/PerformanceMonitor.h
)

target_sources(CanEngine PRIVATE
    third_party/glad/src/gl.c
)

target_link_libraries(CanEngine
    PUBLIC
        glfw
        glm::glm
)

target_compile_features(CanEngine PUBLIC cxx_std_20)

target_include_directories(CanEngine
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/include
        ${CMAKE_CURRENT_SOURCE_DIR}/third_party/glad/include
        ${CMAKE_CURRENT_SOURCE_DIR}/third_party/stb_image
)
