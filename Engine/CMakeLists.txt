# ---------------------------------------------------------------------------
# Neyrx Core
# ---------------------------------------------------------------------------

add_library(
    NeyrxCore
    STATIC

    # Logger
    Core/Private/Logger/LogDataStructures.cpp
    Core/Private/Logger/Logger.cpp
    Core/Private/Logger/Sink.cpp

    # Filesystem
    Core/Private/Filesystem/Path.cpp

    # Time
    Core/Private/Time/Time.cpp
    )

target_include_directories(
    NeyrxCore
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/Core/Public
)

# Definitions
target_compile_definitions(
    NeyrxCore
    PUBLIC
        $<$<CONFIG:Debug>:NEYRX_ENABLE_LOGGING>
        $<$<CONFIG:Debug>:NEYRX_ENABLE_DEVELOPMENT>

        $<$<CONFIG:Development>:NEYRX_ENABLE_LOGGING>
        $<$<CONFIG:Development>:NEYRX_ENABLE_DEVELOPMENT>
    PRIVATE
        NEYRX_ENGINE_ROOT="${CMAKE_SOURCE_DIR}"
)

# Preprocessors
if(MSVC)
    target_compile_options(
        NeyrxCore
        PUBLIC
            /Zc:preprocessor
    )
endif()


# Platform
if(WIN32)
    target_sources(
        NeyrxCore
        PRIVATE
        # Filesystem
        Core/Private/Filesystem/FileWindows.cpp

        # Time
        Core/Private/Time/HighResTimerWindows.cpp
    )

    target_compile_definitions(
        NeyrxCore
        PUBLIC
        define NX_PLATFORM_WINDOWS=1
        define NX_PLATFORM_LINUX=0

        PRIVATE
        NOMINMAX
        WIN32_LEAN_AND_MEAN
    )
else()
    message(FATAL_ERROR "Unsupported platform: ${CMAKE_SYSTEM_NAME}")
endif()