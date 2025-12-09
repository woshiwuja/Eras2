cmake_minimum_required(VERSION 4.1)
project(Eras2)

set(CMAKE_CXX_STANDARD 20)
add_custom_target(copy_assets
        COMMAND ${CMAKE_COMMAND} -E copy_directory ${CMAKE_CURRENT_LIST_DIR}/resources ${CMAKE_CURRENT_BINARY_DIR}/resources
)
add_custom_target(copy_steamid
        COMMAND ${CMAKE_COMMAND} -E copy steam_appid.txt ${CMAKE_CURRENT_BINARY_DIR}
)
add_executable(
        Eras2
        main.cpp
        game.h
        rlImGui/rlImGui.h
        rlImGui/rlImGui.cpp
        gui.h
        cube.h
        entity.h
        commons.h
        player.h
        model.h
        nbnet.h
        camera.h
        movement.h
        pipelines.h
        input.h
        steam/steam_api.h
        server.h
        TextEditor.h
        TextEditor.cpp
        txtedit.h
)
add_subdirectory(flecs)
target_link_libraries(Eras2 PRIVATE flecs::flecs_static)
target_link_libraries(Eras2 PRIVATE raylib)
target_link_libraries(Eras2 PRIVATE imgui)
target_link_directories(Eras2 PRIVATE sdk/redistributable_bin/linux64)
target_link_libraries(Eras2 PRIVATE steam_api)
add_dependencies(Eras2 copy_assets)
add_dependencies(Eras2 copy_steamid)
