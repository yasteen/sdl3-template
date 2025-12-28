project(ExternalLibraries)

add_library(${PROJECT_NAME} INTERFACE)
set(FETCHCONTENT_BASE_DIR ${CMAKE_SOURCE_DIR}/external)

include(FetchContent)

# SDL3 3.3.7
FetchContent_Declare(
    SDL3
    DOWNLOAD_EXTRACT_TIMESTAMP TRUE
    GIT_REPOSITORY https://github.com/libsdl-org/SDL.git
    GIT_TAG 9fe5c1512fb762f18c567fa4bc78b20c0c440617
)
#FetchContent_Declare(
#    SDL3
#    DOWNLOAD_EXTRACT_TIMESTAMP TRUE
#    URL "https://github.com/libsdl-org/SDL/releases/download/release-3.2.28/SDL3-3.2.28.tar.gz"
#    URL_HASH SHA256=1330671214d146f8aeb1ed399fc3e081873cdb38b5189d1f8bb6ab15bbc04211
#)
FetchContent_MakeAvailable(SDL3)

# SDL_image 3.2.4
FetchContent_Declare(
    SDL3_image
    GIT_REPOSITORY https://github.com/libsdl-org/SDL_image.git
    GIT_TAG release-3.2.4
)
FetchContent_MakeAvailable(SDL3_image)

# SDL_mixer 3.0.0
FetchContent_Declare(
    SDL3_mixer
    GIT_REPOSITORY https://github.com/libsdl-org/SDL_mixer.git
    GIT_TAG d684fe137d44dd112bc86c1db390fcec11f8085f
)
FetchContent_MakeAvailable(SDL3_mixer)

# SDL_ttf 3.2.2
FetchContent_Declare(
    SDL3_ttf
    GIT_REPOSITORY https://github.com/libsdl-org/SDL_ttf.git
    GIT_TAG release-3.2.2
)
FetchContent_MakeAvailable(SDL3_ttf)

# SDL
target_link_libraries(${PROJECT_NAME} INTERFACE SDL3)
target_link_libraries(${PROJECT_NAME} INTERFACE SDL3_image)
target_link_libraries(${PROJECT_NAME} INTERFACE SDL3_mixer)
target_link_libraries(${PROJECT_NAME} INTERFACE SDL3_ttf)
