cmake_minimum_required(VERSION 3.22)
project(MIXAURA_AT007_EXCLUSIVE VERSION 3.2.0)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
if(NOT CMAKE_BUILD_TYPE)
  set(CMAKE_BUILD_TYPE Release)
endif()
add_library(MixauraDSP STATIC
  Source/DSP/PitchDetector.cpp Source/DSP/PitchShifter.cpp
  Source/DSP/FormantEngine.cpp Source/DSP/AutoKey.cpp Source/DSP/AutotuneEngine.cpp)
target_include_directories(MixauraDSP PUBLIC Source)
enable_testing()
add_executable(mixaura_tests Tests/test_main.cpp)
target_link_libraries(mixaura_tests PRIVATE MixauraDSP)
add_test(NAME mixaura_tests COMMAND mixaura_tests)
add_executable(mixaura_suite Tests/test_suite.cpp)
target_link_libraries(mixaura_suite PRIVATE MixauraDSP)
add_test(NAME mixaura_suite COMMAND mixaura_suite)
option(MIXAURA_BUILD_VST3 "Build JUCE VST3 plugin" OFF)
if(MIXAURA_BUILD_VST3)
  if(NOT DEFINED JUCE_DIR)
    message(FATAL_ERROR "Defina -DJUCE_DIR=C:/JUCE")
  endif()
  add_subdirectory(${JUCE_DIR} JUCE)
  juce_add_plugin(MixauraAT007
    COMPANY_NAME "SONIVEX AUDIO LABS"
    PLUGIN_MANUFACTURER_CODE Snvx
    PLUGIN_CODE Mx07
    FORMATS VST3
    PRODUCT_NAME "MIXAURA AT 007 EXCLUSIVE"
    IS_SYNTH FALSE NEEDS_MIDI_INPUT FALSE NEEDS_MIDI_OUTPUT FALSE
    VST3_CATEGORIES Fx PitchShift)
  juce_generate_juce_header(MixauraAT007)
  juce_add_binary_data(MixauraAssets SOURCES
    Assets/dragon_eye.png
    Presets/Natural_Studio.xml Presets/Modern_Brazilian_Trap.xml
    Presets/Smooth_RnB.xml Presets/Robotic_Effect.xml)
  target_sources(MixauraAT007 PRIVATE
    Source/Plugin/PluginProcessor.cpp
    Source/UI/PluginEditor.cpp Source/UI/DragonEyeComponent.cpp)
  target_compile_definitions(MixauraAT007 PUBLIC
    JUCE_WEB_BROWSER=0 JUCE_USE_CURL=0 JUCE_VST3_CAN_REPLACE_VST2=0)
  target_link_libraries(MixauraAT007 PRIVATE
    MixauraDSP MixauraAssets
    juce::juce_audio_utils juce::juce_dsp
    juce::juce_recommended_config_flags juce::juce_recommended_warning_flags)
endif()
