cmake_minimum_required(VERSION 3.20)
project(group36)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(wxWidgets REQUIRED COMPONENTS core base)
include(${wxWidgets_USE_FILE})

add_executable(group36
        GameUI.cpp
        Level.cpp
        PlayerState.cpp
        Tile.cpp
        TileMap.cpp
        TowerCombat.cpp
        Projectile.cpp
        WaveManager.cpp
)

target_link_libraries(group36 ${wxWidgets_LIBRARIES})

# Copy the assets folder into the build directory after build
add_custom_command(TARGET group36 POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_directory
        ${CMAKE_SOURCE_DIR}/assets
        $<TARGET_FILE_DIR:group36>/assets
)