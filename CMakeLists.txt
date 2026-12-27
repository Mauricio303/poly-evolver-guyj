cmake_minimum_required(VERSION 3.22)

project(PolyEvolverClone VERSION 1.0.0 LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Export compile commands for IDEs
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Fetch JUCE 8.0.9 automatically (can be overridden with -DFETCHCONTENT_SOURCE_DIR_JUCE=/path/to/JUCE)
include(FetchContent)
FetchContent_Declare(
    JUCE
    GIT_REPOSITORY https://github.com/juce-framework/JUCE.git
    GIT_TAG 8.0.9
    GIT_SHALLOW TRUE
)
FetchContent_MakeAvailable(JUCE)

# Configure plugin formats per platform
if(APPLE)
    set(PLUGIN_FORMATS AU VST3 Standalone)
elseif(WIN32)
    set(PLUGIN_FORMATS VST3 Standalone)
else()
    set(PLUGIN_FORMATS VST3 Standalone)
endif()

juce_add_plugin(PolyEvolverClone
    COMPANY_NAME "EvolverLabs"
    IS_SYNTH TRUE
    NEEDS_MIDI_INPUT TRUE
    NEEDS_MIDI_OUTPUT FALSE
    IS_MIDI_EFFECT FALSE
    EDITOR_WANTS_KEYBOARD_FOCUS TRUE
    COPY_PLUGIN_AFTER_BUILD FALSE
    PLUGIN_MANUFACTURER_CODE EvLb
    PLUGIN_CODE PlEv
    FORMATS ${PLUGIN_FORMATS}
    PRODUCT_NAME "Poly Evolver"
    BUNDLE_ID "com.evolverlabs.polyevolver"
    AU_MAIN_TYPE kAudioUnitType_MusicDevice
)

target_sources(PolyEvolverClone
    PRIVATE
        Source/PluginProcessor.cpp
        Source/PluginEditor.cpp
)

target_include_directories(PolyEvolverClone
    PRIVATE
        Source
)

target_compile_definitions(PolyEvolverClone
    PUBLIC
        JUCE_WEB_BROWSER=0
        JUCE_USE_CURL=0
        JUCE_VST3_CAN_REPLACE_VST2=0
        JUCE_MODAL_LOOPS_PERMITTED=1
        DONT_SET_USING_JUCE_NAMESPACE=1
)

target_link_libraries(PolyEvolverClone
    PRIVATE
        juce::juce_audio_utils
        juce::juce_dsp
        juce::juce_gui_extra
    PUBLIC
        juce::juce_recommended_config_flags
        juce::juce_recommended_lto_flags
        juce::juce_recommended_warning_flags
)

# Standalone C++ DSP verification test executable (no GUI required)
option(BUILD_DSP_TESTS "Build DSP verification tests" ON)
if(BUILD_DSP_TESTS)
    add_executable(PolyEvolverDSPTests
        Tests/DSPTests.cpp
    )
    target_include_directories(PolyEvolverDSPTests
        PRIVATE
            Source
    )
    target_compile_features(PolyEvolverDSPTests PRIVATE cxx_std_20)
    if(NOT MSVC)
        target_compile_options(PolyEvolverDSPTests PRIVATE -O2 -Wall -Wextra)
    endif()
endif()

option(BUILD_UI_SNAPSHOT "Build headless UI snapshot preview tool" OFF)
if(BUILD_UI_SNAPSHOT)
    add_executable(RenderUISnapshot
        Tests/RenderUISnapshot.cpp
    )
    target_include_directories(RenderUISnapshot PRIVATE Source)
    target_link_libraries(RenderUISnapshot
        PRIVATE
            PolyEvolverClone
            juce::juce_audio_utils
            juce::juce_dsp
            juce::juce_gui_extra
    )
    target_compile_definitions(RenderUISnapshot
        PRIVATE
            JUCE_WEB_BROWSER=0
            JUCE_USE_CURL=0
            DONT_SET_USING_JUCE_NAMESPACE=1
    )
endif()
