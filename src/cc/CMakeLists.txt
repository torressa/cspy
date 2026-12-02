add_library(BiDirectionalCpp "")

# Configure
configure_file(${CMAKE_CURRENT_SOURCE_DIR}/config.h.in
               ${CMAKE_CURRENT_BINARY_DIR}/config.h)

target_sources(
  BiDirectionalCpp PRIVATE bidirectional.cc digraph.cc labelling.cc
                           preprocessing.cc search.cc ref_callback.cc)

target_include_directories(
  BiDirectionalCpp
  PUBLIC $<BUILD_INTERFACE:${PROJECT_SOURCE_DIR}>
         $<BUILD_INTERFACE:${PROJECT_BINARY_DIR}>
         $<BUILD_INTERFACE:${spdlog_SOURCE_DIR}/include>
         $<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}/cspy>)

target_compile_features(BiDirectionalCpp PUBLIC cxx_std_20)

# spdlog's bundled fmt requires UTF-8
target_compile_options(BiDirectionalCpp
                       PUBLIC "$<$<CXX_COMPILER_ID:MSVC>:/utf-8>")

set_target_properties(BiDirectionalCpp PROPERTIES CXX_EXTENSIONS TRUE
                                                  VERSION ${PROJECT_VERSION})

# LEMON headers are part of the public headers
target_link_libraries(BiDirectionalCpp PUBLIC $<BUILD_INTERFACE:LEMON::LEMON>
                                              $<INSTALL_INTERFACE:lemon::lemon>)

add_library(${PROJECT_NAME}::BiDirectionalCpp ALIAS BiDirectionalCpp)

# Install
include(GNUInstallDirs)
install(
  TARGETS BiDirectionalCpp
  EXPORT ${PROJECT_NAME}Targets
  ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
  LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR} # RUNTIME DESTINATION
          # ${CMAKE_INSTALL_BINDIR}
)
install(
  FILES bidirectional.h
        digraph.h
        labelling.h
        params.h
        preprocessing.h
        ref_callback.h
        search.h
        ${CMAKE_CURRENT_BINARY_DIR}/config.h
  DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}/cspy/src/cc)
