cmake_minimum_required( VERSION 3.5)

project( test C)

#
# MEMO: need better idea for Github CI, then these relative paths
#
add_subdirectory( ../../../../mulle-core/mulle-core  "${CMAKE_CURRENT_BINARY_DIR}/mulle-core")
add_subdirectory( ../../../mulle-gfx                 "${CMAKE_CURRENT_BINARY_DIR}/mulle-gfx")

add_executable( ${PROJECT_NAME} main.c)
set_target_properties( ${PROJECT_NAME} PROPERTIES
    OUTPUT_NAME "package"
    SUFFIX ".exe"
)

target_link_libraries( ${PROJECT_NAME} PRIVATE mulle-gfx)
target_link_libraries( ${PROJECT_NAME} PRIVATE mulle-core)
