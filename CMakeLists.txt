cmake_minimum_required(VERSION 3.22)

project(KLEADS VERSION 0.1.0 LANGUAGES C CXX)

include(CTest)
option(KLEADS_BUILD_PLUGIN "Build the JUCE VST3 and Standalone targets" ON)
option(KLEADS_BUILD_TESTS "Build the dependency-free core tests" ${BUILD_TESTING})

add_library(kleads_core STATIC
    Source/Core/Export/MidiExport.cpp
    Source/Core/Generation/MidiGenerator.cpp
    Source/Core/Model/Note.cpp
    Source/Core/Realtime/TimedNoteOff.cpp
    Source/Core/Realtime/TransportScheduler.cpp
    Source/Core/Theory/Theory.cpp
    Source/Shared/Localization/Strings.cpp
)
add_library(KLEADS::Core ALIAS kleads_core)
target_include_directories(kleads_core PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/Source")
target_compile_features(kleads_core PUBLIC cxx_std_17)
set_target_properties(kleads_core PROPERTIES POSITION_INDEPENDENT_CODE ON)

if(KLEADS_BUILD_TESTS)
    enable_testing()
    add_executable(kleads_core_tests Tests/CoreTests.cpp)
    target_link_libraries(kleads_core_tests PRIVATE KLEADS::Core)
    target_compile_features(kleads_core_tests PRIVATE cxx_std_17)
    add_test(NAME kleads.core COMMAND kleads_core_tests)

    add_executable(kleads_theory_tests Tests/TheoryTests.cpp)
    target_link_libraries(kleads_theory_tests PRIVATE KLEADS::Core)
    target_compile_features(kleads_theory_tests PRIVATE cxx_std_17)
    add_test(NAME kleads.theory COMMAND kleads_theory_tests)
endif()

if(KLEADS_BUILD_PLUGIN)
    if(APPLE)
        if(CMAKE_OSX_ARCHITECTURES STREQUAL "arm64")
            set(KLEADS_MACOS_MINIMUM "11.0")
        elseif(CMAKE_OSX_ARCHITECTURES STREQUAL "x86_64")
            set(KLEADS_MACOS_MINIMUM "10.15")
        else()
            message(FATAL_ERROR
                "Choose one macOS architecture per build: "
                "-DCMAKE_OSX_ARCHITECTURES=x86_64 (Catalina 10.15+) or "
                "-DCMAKE_OSX_ARCHITECTURES=arm64 (Big Sur 11.0+).")
        endif()

        if(NOT CMAKE_OSX_DEPLOYMENT_TARGET)
            set(CMAKE_OSX_DEPLOYMENT_TARGET "${KLEADS_MACOS_MINIMUM}" CACHE STRING
                "Minimum macOS deployment version" FORCE)
        elseif("${CMAKE_OSX_DEPLOYMENT_TARGET}" VERSION_LESS "${KLEADS_MACOS_MINIMUM}")
            message(FATAL_ERROR
                "${CMAKE_OSX_ARCHITECTURES} requires macOS ${KLEADS_MACOS_MINIMUM} or newer.")
        endif()
    endif()

    if(NOT EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/external/JUCE/CMakeLists.txt")
        message(FATAL_ERROR
            "JUCE is missing. Initialize the pinned submodule with: "
            "git submodule update --init --recursive")
    endif()

    add_subdirectory(external/JUCE)

    juce_add_plugin(KLEADS
        COMPANY_NAME "KLEADS"
        BUNDLE_ID "fr.kleads.plugin"
        PLUGIN_MANUFACTURER_CODE Klds
        PLUGIN_CODE Klea
        PRODUCT_NAME "KLEADS"
        DESCRIPTION "KLEADS MIDI generator"
        IS_SYNTH TRUE
        NEEDS_MIDI_INPUT FALSE
        NEEDS_MIDI_OUTPUT TRUE
        IS_MIDI_EFFECT FALSE
        EDITOR_WANTS_KEYBOARD_FOCUS FALSE
        COPY_PLUGIN_AFTER_BUILD FALSE
        VST3_CATEGORIES Instrument
        FORMATS VST3 Standalone
    )

    target_sources(KLEADS PRIVATE
        Source/Plugin/JuceMidiFileWriter.cpp
        Source/Plugin/PluginProcessor.cpp
        Source/Plugin/PluginEditor.cpp
    )
    target_compile_features(KLEADS PRIVATE cxx_std_17)
    target_compile_definitions(KLEADS PRIVATE
        JUCE_WEB_BROWSER=0
        JUCE_USE_CURL=0
        JUCE_VST3_CAN_REPLACE_VST2=0
    )
    if(WIN32)
        # Windows 10 and 11 share the Windows 10 API baseline.
        target_compile_definitions(KLEADS PRIVATE WINVER=0x0A00 _WIN32_WINNT=0x0A00)
    endif()
    target_link_libraries(KLEADS PRIVATE
        KLEADS::Core
        juce::juce_audio_utils
        juce::juce_recommended_config_flags
        juce::juce_recommended_lto_flags
        juce::juce_recommended_warning_flags
    )

    if(KLEADS_BUILD_TESTS)
        add_executable(kleads_juce_export_tests Tests/JuceMidiExportTests.cpp
            Source/Plugin/JuceMidiFileWriter.cpp)
        target_include_directories(kleads_juce_export_tests PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/Source")
        target_compile_features(kleads_juce_export_tests PRIVATE cxx_std_17)
        target_link_libraries(kleads_juce_export_tests PRIVATE
            KLEADS::Core
            juce::juce_audio_basics
            juce::juce_recommended_config_flags
            juce::juce_recommended_warning_flags
        )
        add_test(NAME kleads.juce_midi_export COMMAND kleads_juce_export_tests)
    endif()
endif()
