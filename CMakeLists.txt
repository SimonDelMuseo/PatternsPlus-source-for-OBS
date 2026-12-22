cmake_minimum_required(VERSION 3.22)
project(Patterns-Plus)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

if (MSVC)
    add_compile_options(/permissive- /Zc:__cplusplus /utf-8)
    set(CMAKE_CXX_FLAGS_RELEASE "${CMAKE_CXX_FLAGS_RELEASE} /Zi")
    set(CMAKE_SHARED_LINKER_FLAGS_RELEASE
        "${CMAKE_SHARED_LINKER_FLAGS_RELEASE} /DEBUG /OPT:REF /OPT:ICF")
endif()

set(OBS_PATH "${CMAKE_CURRENT_SOURCE_DIR}/../obs-studio-33" CACHE PATH
    "Codigo fuente de OBS Studio")
set(OBS_BUILD "${OBS_PATH}/build_x64" CACHE PATH
    "Directorio build de OBS Studio")
set(QT6_PATH "C:/Qt/6.11.1/msvc2022_64" CACHE PATH
    "Instalacion de Qt6 (carpeta msvc2022_64)")

set(CMAKE_PREFIX_PATH "${QT6_PATH}")

set(CMAKE_AUTORCC ON)
find_package(Qt6 REQUIRED COMPONENTS Widgets)

add_library(libobs SHARED IMPORTED)
set_target_properties(libobs PROPERTIES
    IMPORTED_LOCATION "${OBS_BUILD}/libobs/Release/obs.dll"
    IMPORTED_IMPLIB   "${OBS_BUILD}/libobs/Release/obs.lib"
    INTERFACE_INCLUDE_DIRECTORIES
        "${OBS_PATH}/libobs;${OBS_BUILD}/libobs")

add_library(obs-frontend-api SHARED IMPORTED)
set_target_properties(obs-frontend-api PROPERTIES
    IMPORTED_LOCATION "${OBS_BUILD}/frontend/api/Release/obs-frontend-api.dll"
    IMPORTED_IMPLIB   "${OBS_BUILD}/frontend/api/Release/obs-frontend-api.lib"
    INTERFACE_INCLUDE_DIRECTORIES
        "${OBS_PATH}/frontend/api;${OBS_BUILD}/frontend/api;${OBS_BUILD}/config")

add_library(Patterns SHARED
    plugin.cpp

    patterns-source.cpp
    patterns-source.hpp

    background.cpp
    background.hpp
    shapes.cpp
    shapes.hpp
    mixer.cpp
    mixer.hpp

    shapes-properties/style.cpp
    shapes-properties/style.hpp
    shapes-properties/geometry.cpp
    shapes-properties/geometry.hpp
    shapes-properties/motion.cpp
    shapes-properties/motion.hpp
    shapes-properties/variation.cpp
    shapes-properties/variation.hpp

    global-properties/general.cpp
    global-properties/general.hpp
    global-properties/motion.cpp
    global-properties/motion.hpp

    textures.cpp
    textures.hpp

    audio-reactive.cpp
    audio-reactive.hpp

    slider-reset.cpp
    slider-reset.hpp

    group-reset.cpp
    group-reset.hpp

    presets.cpp
    presets.hpp
    presets.qrc
)

set_target_properties(Patterns PROPERTIES
    OUTPUT_NAME "Patterns+")

target_include_directories(Patterns PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}")

target_link_libraries(Patterns PRIVATE
    libobs
    obs-frontend-api
    Qt6::Widgets
)

set(OBS_INSTALL_PATH "C:/Program Files/obs-studio" CACHE PATH
    "Carpeta de instalacion de OBS Studio")
if (CMAKE_INSTALL_PREFIX_INITIALIZED_TO_DEFAULT)
    set(CMAKE_INSTALL_PREFIX "${OBS_INSTALL_PATH}" CACHE PATH
        "Prefijo de instalacion" FORCE)
endif()

install(TARGETS Patterns
    RUNTIME DESTINATION "plugins/Patterns+"
    LIBRARY DESTINATION "plugins/Patterns+"
    ARCHIVE DESTINATION "lib")

install(DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}/data/locale"
        DESTINATION "plugins/Patterns+/data")
