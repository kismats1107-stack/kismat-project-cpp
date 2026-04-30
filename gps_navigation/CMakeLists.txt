cmake_minimum_required(VERSION 3.10)
project(GPSNavigationSimulator)

set(CMAKE_CXX_STANDARD 17)

# Ensure assets directory and download a sample font if missing
set(ASSETS_DIR "${CMAKE_SOURCE_DIR}/assets")
file(MAKE_DIRECTORY ${ASSETS_DIR})
set(FONT_PATH "${ASSETS_DIR}/DejaVuSans.ttf")
if(NOT EXISTS ${FONT_PATH})
    set(FONT_URL "https://github.com/dejavu-fonts/dejavu-fonts/raw/master/ttf/DejaVuSans.ttf")
    message(STATUS "Downloading sample font for HUD: ${FONT_URL}")
    file(DOWNLOAD ${FONT_URL} ${FONT_PATH} SHOW_PROGRESS STATUS download_status LOG download_log)
    list(GET download_status 0 download_code)
    if(NOT download_code EQUAL 0)
        message(WARNING "Failed to download font: ${download_log}")
    else()
        message(STATUS "Downloaded font to ${FONT_PATH}")
    endif()
endif()

find_package(SFML 2.5 COMPONENTS graphics window system REQUIRED)

add_executable(gps_sim
    src/main.cpp
    src/Graph.cpp
    src/Pathfinding.cpp
    src/Simulator.cpp
    src/MapRenderer.cpp
    src/MapLoader.cpp
)

target_include_directories(gps_sim PRIVATE src)
target_link_libraries(gps_sim PRIVATE sfml-graphics sfml-window sfml-system)
