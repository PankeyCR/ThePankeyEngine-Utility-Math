cmake_minimum_required(VERSION 3.15)

project(PankeyEngine_Utility_Math)

if(NOT TARGET ThePankeyEngine_Utility_Math)

    add_library(ThePankeyEngine_Utility_Math INTERFACE)

    target_include_directories(
        ThePankeyEngine_Utility_Math
          INTERFACE
            ${CMAKE_CURRENT_SOURCE_DIR}
    )

endif()