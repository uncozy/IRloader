cmake_minimum_required(VERSION 3.15)

project(Loader VERSION 0.0.1)

# Add JUCE from the path provided
# We must specify a binary directory because the source is outside the project tree
add_subdirectory("/Users/quack/Downloads/JUCE" "build/JUCE")

# Create the plugin target
juce_add_plugin(Loader
    COMPANY_NAME "MyCompany"           # TODO: Change this
    IS_SYNTH FALSE                     # Set to TRUE if making an instrument
    NEEDS_MIDI_INPUT TRUE              # Set to TRUE if you want MIDI
    NEEDS_MIDI_OUTPUT TRUE             # Set to TRUE if you want MIDI
    IS_MIDI_EFFECT FALSE               # Set to TRUE if making a MIDI effect
    EDITOR_WANTS_KEYBOARD_FOCUS TRUE   # Set to TRUE if you need key input
    COPY_PLUGIN_AFTER_BUILD TRUE       # Install plugin to system folder
    PLUGIN_MANUFACTURER_CODE "MyCo"    # 4-char manufacturer code
    PLUGIN_CODE "Load"                 # 4-char plugin code
    FORMATS AU Standalone              # Formats to build
    PRODUCT_NAME "Loader")             # The name of the final product

# Add source files
target_sources(Loader PRIVATE
    Source/PluginProcessor.cpp
    Source/PluginProcessor.h
    Source/PluginEditor.cpp
    Source/PluginEditor.h)

target_include_directories(Loader PRIVATE
    Source
    JuceLibraryCode)

# Link necessary libraries
target_compile_definitions(Loader
    PUBLIC
        JUCE_WEB_BROWSER_WORKAROUND=1
        JUCE_USE_CURL=1
        JUCE_VST3_CAN_REPLACE_VST2=0)

target_link_libraries(Loader
    PRIVATE
        juce::juce_audio_utils
        juce::juce_dsp
        juce::juce_recommended_config_flags
        juce::juce_recommended_lto_flags
        juce::juce_recommended_warning_flags)
