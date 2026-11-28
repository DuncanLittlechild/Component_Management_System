cmake_minimum_required(VERSION 3.24)
project(COMPONENT_MANAGEMENT_SYSTEM)
set(CMAKE_CXX_STANDARD 23)
# Toggle to set whether this is a prod build (ON) or debug (OFF)
set(PRODUCTION_BUILD OFF CACHE BOOL "Make this a production build" FORCE)

#####################################
##### STATIC LINK RUNTIME LIBS ######
#####################################

# Statically links the c and c++ runtime libraries. This is needed for game development, if the binaries
# are to be distributed on windows, as dynamically linking the c and c++ runtime libraries is sketchy and
# very version dependent on windows.
if(MSVC)
    set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Release>:Release>")
    set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")
    add_compile_options(/arch:AVX2) # Ensures SIMD optimizations. Remove if triggers errors on apple device
else()
    # Removes static compilation for non-production builds, to enable pretty printing in gtest debug mode
    if(PRODUCTION_BUILD)
        add_link_options(-static-libstdc++ -static-libgcc)
    endif()
    add_compile_options(-mavx2 -mfma) # Ensures SIMD optimizations. Remove if triggers errors on apple device
endif()


############################
##### LIBRARY OPTIONS ######
############################

# -- Set Library options --
# Makes raylib build as a static library, rather than a shared library
set(BUILD_SHARED_LIBS OFF CACHE BOOL "Build Raylib as a static library" FORCE)

# Statically linkes cruntime library for gtest
set(gtest_force_shared_crt OFF CACHE BOOL "" FORCE)
# gtest is only needed to build the tests, not to be installed with the program
set(INSTALL_GTEST OFF CACHE BOOL "" FORCE)

######################
##### LIBRARIES ######
######################

# -- Add Libraries --
add_subdirectory(${CMAKE_CURRENT_SOURCE_DIR}/third_party/raylib-6.0)
add_subdirectory(${CMAKE_CURRENT_SOURCE_DIR}/third_party/rlImGui-Raylib_6_0)
add_subdirectory(${CMAKE_CURRENT_SOURCE_DIR}/third_party/googletest)


# AS imgui has no cmake, it must be compiled and statically linked manually
set(IMGUI_DIR "${CMAKE_CURRENT_SOURCE_DIR}/third_party/imgui-1.92.7")
add_library(imgui_lib STATIC
       ${IMGUI_DIR}/imgui.cpp
       ${IMGUI_DIR}/imgui_draw.cpp
       ${IMGUI_DIR}/imgui_demo.cpp
       ${IMGUI_DIR}/imgui_tables.cpp
       ${IMGUI_DIR}/imgui_widgets.cpp
       ${IMGUI_DIR}/backends/imgui_impl_sdl3.cpp
       ${IMGUI_DIR}/backends/imgui_impl_sdlgpu3.cpp
        # Add/remove backends to match what you actually use
)
target_include_directories(imgui_lib PUBLIC
       ${IMGUI_DIR}
       ${IMGUI_DIR}/backends
)

########################################
##### EXECUTABLE INCLUDES AND SRC ######
########################################

#Bundles together all cpp files in src recursively
file(GLOB_RECURSE MY_SOURCES CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp")

# removes project main to allow CMS to be loaded as a library by both the main loop and gtest
list(FILTER MY_SOURCES EXCLUDE REGEX ".*/src/host/main_loop\\.cpp$")

add_library(component_core STATIC
    ${MY_SOURCES}
)

target_include_directories(component_core PUBLIC
    "${CMAKE_CURRENT_SOURCE_DIR}/src/"
    "${CMAKE_CURRENT_SOURCE_DIR}/third_party/"
)

target_link_libraries(component_core PUBLIC
    imgui_lib
    raylib_static
    rlimgui
)

add_executable(${CMAKE_PROJECT_NAME}
    "${CMAKE_CURRENT_SOURCE_DIR}/src/host/main_loop.cpp"
)


####################################
##### PREPROCESSOR DIRECTIVES ######
####################################

if (PRODUCTION_BUILD)
    target_compile_definitions(component_core PUBLIC RESOURCES_PATH="./resources/")
    target_compile_definitions(component_core PUBLIC PRODUCTION_BUILD=1)
else()
    target_compile_definitions(component_core PUBLIC RESOURCES_PATH="${CMAKE_CURRENT_SOURCE_DIR}/resources/")
    target_compile_definitions(component_core PUBLIC PRODUCTION_BUILD=0)
endif()
# Creates the RESOURCES_PATH preprocessor macro which directs all file loading operations to the resources file


############################
##### DISABLE CONSOLE ######
############################

if(MSVC) # If using the VS compiler...
	target_compile_definitions(component_core PUBLIC _CRT_SECURE_NO_WARNINGS)

	if(PRODUCTION_BUILD)
		#YOU CAN REMOVE THE CONSOLE WITH THIS LINE!
		set_target_properties("${CMAKE_PROJECT_NAME}" PROPERTIES LINK_FLAGS "/SUBSYSTEM:WINDOWS /ENTRY:mainCRTStartup") #no console
	endif()

elseif(MINGW) # Windows / MinGW GCC/Clang
	if(PRODUCTION_BUILD)
		# Remove console on Windows under MinGW
		target_link_options("${CMAKE_PROJECT_NAME}" PRIVATE
			-mwindows
		)
	endif()

elseif(APPLE OR UNIX) # macOS / Linux
	if(PRODUCTION_BUILD)
		target_link_options("${CMAKE_PROJECT_NAME}" PRIVATE -s)
	endif()
endif()

####################
##### LINKING ######
####################

# -- Final linking step --
target_link_libraries(${CMAKE_PROJECT_NAME} PRIVATE
    component_core
)


####################
###### TESTS #######
####################

if(NOT PRODUCTION_BUILD)
    enable_testing()

    # Every .cpp in the tests/ folder (kept OUTSIDE src/ so the glob above never picks them up)
    file(GLOB_RECURSE TEST_SOURCES CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/tests/*.cpp")

    add_executable(${CMAKE_PROJECT_NAME}_tests
        ${TEST_SOURCES}
    )

    # The same classes as the app + GoogleTest with its ready-made main()
    target_link_libraries(${CMAKE_PROJECT_NAME}_tests PRIVATE
        component_core
        GTest::gtest_main
    )

    # Registers every TEST() with CTest / IDE test explorers
    include(GoogleTest)
    gtest_discover_tests(${CMAKE_PROJECT_NAME}_tests)
endif()