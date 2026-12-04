cmake_minimum_required(VERSION 4.4)
include(Deps.cmake)
include(RELib.cmake)
include(REEngine.cmake)
include(ResourceLib.cmake)

project(RenderEngineLibTest)

add_executable(
        RenderEngineLibTest
        main.cpp
)

target_include_directories(
        RenderEngineLibTest
        PRIVATE
)

target_link_libraries(
        RenderEngineLibTest

        glm::glm
        glfw
        RenderEngineLib
        ResourceLib
)

if( APPLE )
    target_link_libraries(
            RenderEngineLibTest
            "-framework Cocoa"
            "-framework IOKit"
            "-framework CoreVideo"
    )
endif()

project(RenderEngine_Engine_Test)

add_executable(
        RenderEngine_Engine_Test
        engine_main.cpp
)

target_link_libraries(
        RenderEngine_Engine_Test

        glm::glm
        glfw
        RenderEngineLib
        ResourceLib
        RenderEngine_Engine
)

if( APPLE )
    target_link_libraries(
            RenderEngine_Engine_Test
            "-framework Cocoa"
            "-framework IOKit"
            "-framework CoreVideo"
    )
endif()
