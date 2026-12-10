cmake_minimum_required (VERSION 3.20)

project (Eclips3 VERSION 0.1.0 LANGUAGES CXX)

if (CMAKE_CURRENT_SOURCE_DIR STREQUAL CMAKE_SOURCE_DIR)
   set (ECLIPS3_TOP_LEVEL ON)
else ()
   set (ECLIPS3_TOP_LEVEL OFF)
endif ()

option (ECLIPS3_BUILD_TESTS "Build the Eclips3 tests" ${ECLIPS3_TOP_LEVEL})

add_library (Eclips3 STATIC
   src/Geometry_Double.cpp
   src/Geometry_Float.cpp
   src/Geometry_Convert.cpp
   src/Matrix_Double.cpp
   src/Matrix_Float.cpp
   src/Coordinate_Double.cpp
   src/Coordinate_Float.cpp
   src/Shape_Double.cpp
   src/Shape_Float.cpp
   src/Chrono.cpp
)
add_library (Eclips3::Eclips3 ALIAS Eclips3)

target_compile_features (Eclips3 PUBLIC cxx_std_17)

target_include_directories (Eclips3 PUBLIC
   $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
   $<INSTALL_INTERFACE:include>
)

if (MSVC)
   target_compile_options (Eclips3 PRIVATE /W4 /permissive-)
else ()
   target_compile_options (Eclips3 PRIVATE -Wall -Wextra -Wpedantic)
endif ()

if (ECLIPS3_BUILD_TESTS)
   enable_testing ()

   add_executable (Eclips3GeometryTest tests/GeometryTest.cpp)
   target_link_libraries (Eclips3GeometryTest PRIVATE Eclips3::Eclips3)

   add_executable (Eclips3ChronoTest tests/ChronoTest.cpp)
   target_link_libraries (Eclips3ChronoTest PRIVATE Eclips3::Eclips3)

   add_test (NAME Geometry COMMAND Eclips3GeometryTest)
   add_test (NAME Chrono COMMAND Eclips3ChronoTest)
endif ()

include (GNUInstallDirs)
include (CMakePackageConfigHelpers)

install (TARGETS Eclips3 EXPORT Eclips3Targets
   ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
   INCLUDES DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}
)
install (DIRECTORY include/ DESTINATION ${CMAKE_INSTALL_INCLUDEDIR})
install (EXPORT Eclips3Targets NAMESPACE Eclips3:: DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/Eclips3)

file (WRITE ${CMAKE_CURRENT_BINARY_DIR}/Eclips3Config.cmake "include (\"\${CMAKE_CURRENT_LIST_DIR}/Eclips3Targets.cmake\")\n")
write_basic_package_version_file (${CMAKE_CURRENT_BINARY_DIR}/Eclips3ConfigVersion.cmake COMPATIBILITY SameMinorVersion)
install (FILES ${CMAKE_CURRENT_BINARY_DIR}/Eclips3Config.cmake ${CMAKE_CURRENT_BINARY_DIR}/Eclips3ConfigVersion.cmake DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/Eclips3)
