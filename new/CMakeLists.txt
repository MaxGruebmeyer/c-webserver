cmake_minimum_required(VERSION 3.12)
project(webserver C)

# --- BEGIN SECTION RUST SUBPROJECT ---
set(RUST_PROJECT_DIR ${CMAKE_SOURCE_DIR}/src/ext)
set(RUST_TARGET_DIR ${RUST_PROJECT_DIR}/target/release)

set(RUST_LIB_NAME ext)
set(RUST_LIB ${RUST_TARGET_DIR}/lib${RUST_LIB_NAME}.so)

add_custom_target(
    rustext ALL
    COMMAND cargo build --release
    WORKING_DIRECTORY ${RUST_PROJECT_DIR}
    COMMENT "Building Rust library"
)

add_library(rustlib SHARED IMPORTED GLOBAL)
set_target_properties(rustlib PROPERTIES
    IMPORTED_LOCATION ${RUST_LIB}
)

add_dependencies(rustlib rustext)
# --- END SECTION RUST SUBPROJECT ---

set(CMAKE_C_STANDARD 23)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_SOURCE_DIR}/bin)

# Recursively find all .c files in src/
file(GLOB_RECURSE SOURCES "src/*.c")

# Recursively find all directories for includes
file(GLOB_RECURSE HEADERS "src/*.h")
foreach(header ${HEADERS})
    get_filename_component(DIR ${header} DIRECTORY)
    list(APPEND INCLUDE_DIRS ${DIR})
endforeach()

list(REMOVE_DUPLICATES INCLUDE_DIRS)
include_directories(${INCLUDE_DIRS})

add_executable(webserver ${SOURCES})
add_dependencies(webserver rustlib)
target_link_libraries(webserver PRIVATE rustlib)

set_target_properties(webserver PROPERTIES
    BUILD_RPATH ${RUST_TARGET_DIR}
)

add_custom_command(TARGET webserver POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
            ${CMAKE_SOURCE_DIR}/src/data
            ${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/data
    COMMENT "Copying data directory to bin/"
)
