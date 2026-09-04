#
# You rarely need to edit this file. To add or remove files in your
# project edit the "mulle-gfx" folders contents and run `mulle-sde reflect`
#
#
# A convenient way to add a new source file is:
#    mulle-sde add mulle-gfx/foo.c
#
cmake_minimum_required( VERSION 3.15...99.99)

project( mulle-gfx VERSION 0.7.57 LANGUAGES C)


### mulle-sde environment

# add cmake module paths to search path
list( INSERT CMAKE_MODULE_PATH 0 "${CMAKE_CURRENT_SOURCE_DIR}/cmake/share")
list( INSERT CMAKE_MODULE_PATH 0 "${CMAKE_CURRENT_SOURCE_DIR}/cmake/reflect")
list( INSERT CMAKE_MODULE_PATH 0 "${CMAKE_CURRENT_SOURCE_DIR}/cmake")

include( Environment)

include( Files)

include( IDESupport OPTIONAL)


if( NOT CACHE{SUB_PROJECT_NAMES})
   unset( SUB_PROJECT_NAMES)
   file( GLOB SUB_PROJECT_PATHS mulle-gfx/mulle-*)

   foreach( SUB_PROJECT_PATH ${SUB_PROJECT_PATHS})
      if( IS_DIRECTORY "${SUB_PROJECT_PATH}")
         get_filename_component( SUB_PROJECT_NAME "${SUB_PROJECT_PATH}" NAME)
         list( APPEND SUB_PROJECT_NAMES "${SUB_PROJECT_NAME}")
         message( STATUS "SUB_PROJECT_NAME = ${SUB_PROJECT_NAME}")
      endif()
   endforeach()
   set( SUB_PROJECT_NAMES ${SUB_PROJECT_NAMES} CACHE INTERNAL "sub-project names")
endif()



if( HEADER_PHASE)
   #
   # need to install like the embedded subprojects would
   #
   unset( REMAINING_HEADER)
   foreach( TMP_HEADER ${INSTALL_PUBLIC_HEADERS})
      get_filename_component( TMP_PROJECT_NAME "${TMP_HEADER}" DIRECTORY)
      get_filename_component( TMP_PROJECT_NAME "${TMP_PROJECT_NAME}" NAME)
      list( FIND SUB_PROJECT_NAMES "${TMP_PROJECT_NAME}" TMP_INDEX)
      # can't stay as a symlink, otherwise symlinks get installed which
      # fail, as they are relative
      file( REAL_PATH "${TMP_HEADER}" TMP_HEADER)
      if( NOT( "${TMP_INDEX}" EQUAL -1))
         install( FILES ${TMP_HEADER} DESTINATION "include/${TMP_PROJECT_NAME}")
         message( STATUS "Install ${TMP_HEADER} into include/${TMP_PROJECT_NAME}")
      else()
         list( APPEND REMAINING_HEADER "${TMP_HEADER}")
      endif()
   endforeach()

   #
   # special treatment for stb-image.h and stb_image_resize2.h
   # stb-image.h is exposed for nanovg, so do the same for the resize
   # header as well...
   #
   # TODO: maybe needs own library ? :)
   #
   list( REMOVE_ITEM REMAINING_HEADER "mulle-gfx/mulle-bitmap/stb_image.h")
   list( REMOVE_ITEM REMAINING_HEADER "mulle-gfx/mulle-bitmap/stb_image_resize2.h")
   install( FILES "mulle-gfx/mulle-bitmap/stb_image.h" DESTINATION "include")
   install( FILES "mulle-gfx/mulle-bitmap/stb_image_resize2.h" DESTINATION "include")

   install( FILES ${REMAINING_HEADER} DESTINATION "include/${PROJECT_NAME}")
   install( FILES ${INSTALL_CMAKE_INCLUDES} DESTINATION "include/${PROJECT_NAME}/cmake")

   # short cut out
   if( NOT COMPILE_PHASE AND NOT LINK_PHASE)
      return()
   endif()
endif()

if( LINK_PHASE)
   include( Dependencies OPTIONAL)
endif()

include( Library)

# use LIBRARY_COMPILE_TARGET for compiler options
target_compile_definitions( "${LIBRARY_COMPILE_TARGET}" PUBLIC)
target_compile_options( "${LIBRARY_COMPILE_TARGET}" PUBLIC)
# use LIBRARY_LINK_TARGET for linker options
if( LINK_PHASE)
   target_link_options( "${LIBRARY_LINK_TARGET}" PUBLIC)
endif()

include( InstallLibrary)

# Install the API TOC of each constituent library.
# clib flattens paths to basename, so "asset/dox/api/toc/index.md" arrives as
# "mulle-gfx/<name>/index.md" and legacy "asset/dox/TOC.md" as "mulle-gfx/<name>/TOC.md".
# Always install into the canonical path mulle-sde api expects.
if( LINK_PHASE)
   foreach( SUB_PROJECT_NAME ${SUB_PROJECT_NAMES})
      set( SUB_ASSETS_TOC "${CMAKE_CURRENT_SOURCE_DIR}/mulle-gfx/${SUB_PROJECT_NAME}/index.md")
      if( NOT EXISTS "${SUB_ASSETS_TOC}")
         set( SUB_ASSETS_TOC "${CMAKE_CURRENT_SOURCE_DIR}/mulle-gfx/${SUB_PROJECT_NAME}/TOC.md")
      endif()
      if( EXISTS "${SUB_ASSETS_TOC}")
         message( STATUS "Installing API TOC from ${SUB_PROJECT_NAME}")
         install( FILES "${SUB_ASSETS_TOC}"
                  DESTINATION "share/${SUB_PROJECT_NAME}/dox/api/toc"
                  RENAME "index.md"
                  PERMISSIONS OWNER_WRITE OWNER_READ
                              GROUP_READ
                              WORLD_READ)
      endif()
   endforeach()
endif()

if( LINK_PHASE)
   include( InstallCMakeInclude)
   include( InstallCMakePackage)
endif()

include( FinalOutput OPTIONAL)
