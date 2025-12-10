#----------------------------------------------------------------
# Generated CMake target import file for configuration "Release".
#----------------------------------------------------------------

# Commands may need to know the format version.
set(CMAKE_IMPORT_FILE_VERSION 1)

# Import target "MaterialX" for configuration "Release"
set_property(TARGET MaterialX APPEND PROPERTY IMPORTED_CONFIGURATIONS RELEASE)
set_target_properties(MaterialX PROPERTIES
  IMPORTED_LOCATION_RELEASE "${_IMPORT_PREFIX}/lib/libMaterialX.1.39.3.dylib"
  IMPORTED_SONAME_RELEASE "@rpath/libMaterialX.1.dylib"
  )

list(APPEND _cmake_import_check_targets MaterialX )
list(APPEND _cmake_import_check_files_for_MaterialX "${_IMPORT_PREFIX}/lib/libMaterialX.1.39.3.dylib" )

# Commands beyond this point should not need to know the version.
set(CMAKE_IMPORT_FILE_VERSION)
