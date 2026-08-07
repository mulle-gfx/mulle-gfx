### Custom InstallCMakeInclude for amalgamated mulle-gfx
###
### Headers like mulle-gfx/mulle-bitmap/mulle-bitmap.h should end up as
### include/mulle-bitmap/mulle-bitmap.h (not include/mulle-gfx/mulle-bitmap.h).
### Top-level headers like mulle-gfx/mulle-gfx.h go to include/mulle-gfx/.

if( NOT __INSTALL_CMAKE_INCLUDE__CMAKE__)
   set( __INSTALL_CMAKE_INCLUDE__CMAKE__ ON)

   if( MULLE_TRACE_INCLUDE)
      message( STATUS "# Include \"${CMAKE_CURRENT_LIST_FILE}\"" )
   endif()

   #
   # Only do this when we are added as a subdirectory
   #
   if( NOT CMAKE_SOURCE_DIR STREQUAL CMAKE_CURRENT_SOURCE_DIR)

      list( APPEND INSTALL_TMP_HEADERS ${INSTALL_PUBLIC_HEADERS} ${INSTALL_PRIVATE_HEADERS})

      if( INSTALL_TMP_HEADERS)
         unset( HEADER_OUTPUTS)

         foreach( HEADER ${INSTALL_TMP_HEADERS})
             get_filename_component( HEADER_FILENAME ${HEADER} NAME)

             # Get relative dir: e.g. "mulle-gfx/mulle-bitmap" from
             # "mulle-gfx/mulle-bitmap/CGBitmap.h"
             get_filename_component( HEADER_DIR ${HEADER} DIRECTORY)

             # Strip the leading project directory (mulle-gfx/) to get
             # the constituent subdir
             string( REGEX REPLACE "^${LIBRARY_NAME}/" "" HEADER_REL_DIR "${HEADER_DIR}")

             if( HEADER_FILENAME MATCHES "^stb_")
                 # stb headers go to include/ directly
                 set( DEST_DIR "${CMAKE_BINARY_DIR}/include")
             elseif( HEADER_REL_DIR MATCHES "^mulle-")
                 # Constituent headers: include/mulle-bitmap/, include/mulle-geometry/ etc.
                 set( DEST_DIR "${CMAKE_BINARY_DIR}/include/${HEADER_REL_DIR}")
             else()
                 # Top-level and generic headers: include/mulle-gfx/
                 set( DEST_DIR "${CMAKE_BINARY_DIR}/include/${LIBRARY_NAME}")
             endif()

             set( OUTPUT_FILE "${DEST_DIR}/${HEADER_FILENAME}")
             list( APPEND HEADER_OUTPUTS ${OUTPUT_FILE})

             add_custom_command(
                 OUTPUT ${OUTPUT_FILE}
                 COMMAND ${CMAKE_COMMAND} -E make_directory "${DEST_DIR}"
                 COMMAND ${CMAKE_COMMAND} -E copy_if_different ${HEADER} "${OUTPUT_FILE}"
                 DEPENDS ${HEADER}
                 WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}
                 COMMENT "Copying ${HEADER} to ${DEST_DIR}/${HEADER_FILENAME}"
             )
         endforeach()

         add_custom_target( ${LIBRARY_NAME}-headers ALL DEPENDS ${HEADER_OUTPUTS})
         add_dependencies( ${LIBRARY_NAME} ${LIBRARY_NAME}-headers)

         target_include_directories( ${LIBRARY_NAME} INTERFACE
             $<BUILD_INTERFACE:${CMAKE_BINARY_DIR}/include>
             $<INSTALL_INTERFACE:include>
         )
      endif()

   endif()
endif()
