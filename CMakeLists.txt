cmake_minimum_required(VERSION 3.24)
project(ALPHA-Studio-LT VERSION 0.1.0 LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# --- JUCE 7 via FetchContent ---
include(FetchContent)
FetchContent_Declare(
  juce
  GIT_REPOSITORY https://github.com/juce-framework/JUCE.git
  GIT_TAG        7.0.12
  GIT_SHALLOW    TRUE
)
FetchContent_MakeAvailable(juce)

# --- ASIO SDK (optionnel, Windows) ---
# cmake -DASIO_SDK_PATH=C:/ASIO_SDK ...  (SDK Steinberg téléchargé manuellement)
if(DEFINED ASIO_SDK_PATH AND EXISTS "${ASIO_SDK_PATH}")
  message(STATUS "ASIO SDK trouvé : ${ASIO_SDK_PATH}")
  target_compile_definitions(juce_audio_devices INTERFACE JUCE_ASIO=1)
  target_include_directories(juce_audio_devices INTERFACE
    "${ASIO_SDK_PATH}/common"
    "${ASIO_SDK_PATH}/host"
    "${ASIO_SDK_PATH}/host/mac")
endif()

# --- Application DAW (juce_add_gui_app = commande correcte JUCE 6/7) ---
juce_add_gui_app(ALPHA-Studio-LT
  COMPANY_NAME "ALPHA"
  DESCRIPTION "ALPHA Studio LT — DAW type Cubase sans vidéo"
  VERSION 0.1.0
)

target_sources(ALPHA-Studio-LT PRIVATE
  Source/Main.cpp
)

# MSVC : sources et chaînes en UTF-8
if(MSVC)
  target_compile_options(ALPHA-Studio-LT PRIVATE /utf-8)
endif()

target_compile_definitions(ALPHA-Studio-LT PUBLIC
  JUCE_WEB_BROWSER=0
  JUCE_USE_CURL=0
  JUCE_VST3_CAN_REPLACE_VST2=0
  JUCE_APPLICATION_NAME_STRING="$<TARGET_PROPERTY:ALPHA-Studio-LT,JUCE_PRODUCT_NAME>"
  JUCE_APPLICATION_VERSION_STRING="$<TARGET_PROPERTY:ALPHA-Studio-LT,JUCE_VERSION>"
)

# Modules JUCE (liaison explicite)
target_link_libraries(ALPHA-Studio-LT PRIVATE
  juce::juce_audio_utils
  juce::juce_audio_devices
  juce::juce_audio_basics
  juce::juce_audio_formats
  juce::juce_audio_processors
  juce::juce_gui_basics
  juce::juce_gui_extra
  juce::juce_data_structures
  juce::juce_events
  juce::juce_graphics
  juce::juce_core
  juce_recommended_config_flags
)

# Phase 3 : effets VST3 (14 FX) + hôte VST3 — fichiers .cpp ajoutés à target_sources
