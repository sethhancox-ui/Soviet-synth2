cmake_minimum_required(VERSION 3.22)

# --------------------------------------------------------------------------
#  SOVIET SYNTH  —  "СПУТНИК-1980"
#  A Soviet-industrial virtual analogue synthesizer (JUCE / AU / VST3)
# --------------------------------------------------------------------------
project(SovietSynth VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_OSX_DEPLOYMENT_TARGET "11.0" CACHE STRING "macOS deployment target")
set(CMAKE_OSX_ARCHITECTURES "arm64;x86_64" CACHE STRING "Universal binary (Apple Silicon + Intel)")

# --------------------------------------------------------------------------
# JUCE — pulled in automatically. If you already have JUCE checked out
# locally, set -DJUCE_LOCAL_PATH=/path/to/JUCE instead and this block
# will use add_subdirectory() on it rather than fetching from GitHub.
# --------------------------------------------------------------------------
if(DEFINED JUCE_LOCAL_PATH)
    add_subdirectory(${JUCE_LOCAL_PATH} JUCE)
else()
    include(FetchContent)
    FetchContent_Declare(
        JUCE
        GIT_REPOSITORY https://github.com/juce-framework/JUCE.git
        GIT_TAG        7.0.12
        GIT_SHALLOW    TRUE
    )
    FetchContent_MakeAvailable(JUCE)
endif()

# --------------------------------------------------------------------------
# Plugin target
# --------------------------------------------------------------------------
juce_add_plugin(SovietSynth
    COMPANY_NAME                  "GlavZvukProm"
    IS_SYNTH                      TRUE
    NEEDS_MIDI_INPUT              TRUE
    NEEDS_MIDI_OUTPUT             FALSE
    IS_MIDI_EFFECT                FALSE
    EDITOR_WANTS_KEYBOARD_FOCUS   FALSE
    COPY_PLUGIN_AFTER_BUILD       TRUE
    PLUGIN_MANUFACTURER_CODE      Gzvp
    PLUGIN_CODE                   Sput
    FORMATS                       AU VST3 Standalone
    PRODUCT_NAME                  "Sputnik-1980"
    BUNDLE_ID                     "com.glavzvukprom.sputnik1980"
    AU_MAIN_TYPE                  kAudioUnitType_MusicDevice
    VST3_CATEGORIES               Instrument Synth
)

juce_generate_juce_header(SovietSynth)

target_sources(SovietSynth PRIVATE
    Source/PluginProcessor.cpp
    Source/PluginProcessor.h
    Source/PluginEditor.cpp
    Source/PluginEditor.h
    Source/DSP/Oscillator.h
    Source/DSP/SynthSound.h
    Source/DSP/SynthVoice.h
    Source/DSP/Arpeggiator.h
    Source/GUI/SovietLookAndFeel.h
    Source/GUI/SovietLookAndFeel.cpp
    Source/Presets/PresetManager.h
    Source/Presets/PresetManager.cpp
)

target_compile_definitions(SovietSynth PUBLIC
    JUCE_ALSA=0
    JUCE_DIRECTSOUND=0
    JUCE_PLUGINHOST_VST3=0
    JUCE_WEB_BROWSER=0
    JUCE_USE_CURL=0
    JUCE_VST3_CAN_REPLACE_VST2=0
)

target_link_libraries(SovietSynth PRIVATE
    juce::juce_audio_utils
    juce::juce_dsp
    juce::juce_gui_extra
    PUBLIC
    juce::juce_recommended_config_flags
    juce::juce_recommended_lto_flags
    juce::juce_recommended_warning_flags
)
