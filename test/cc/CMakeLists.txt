if(BUILD_PYTHON)
  return()
endif()

set(NAME BiDirectional_test)

if(BENCHMARK_TESTS)
  # cspy benchmarks, optionally together with boost and / or PathWyse
  set(BENCHMARK_SOURCES main.cc test_benchmarks.cc utils.cc)

  if(BENCHMARK_BOOST)
    find_package(Boost REQUIRED)
    list(APPEND BENCHMARK_SOURCES test_benchmarks_boost.cc)
  endif()

  if(BENCHMARK_PATHWYSE)
    # PathWyse is GPLv3: it is fetched (pinned commit) and built from source, it
    # is not distributed with cspy. Only used for benchmarking. SOURCE_SUBDIR
    # points to a non existing directory so that its CMake project is not added
    # (we compile the library ourselves, it needs C++20).
    include(FetchContent)
    FetchContent_Declare(
      pathwyse
      GIT_REPOSITORY "https://github.com/pathwyse/pathwyse.git"
      GIT_TAG "052580e0fbd2b0d42196591e2eae907dcc5b706c"
      SOURCE_SUBDIR "none")
    FetchContent_MakeAvailable(pathwyse)
    file(GLOB_RECURSE PATHWYSE_SOURCES ${pathwyse_SOURCE_DIR}/src/core/*.cpp)
    add_library(pathwyse_core STATIC ${PATHWYSE_SOURCES})
    target_compile_features(pathwyse_core PUBLIC cxx_std_20)
    target_compile_options(pathwyse_core PRIVATE -O3 -w -pthread)
    target_compile_definitions(pathwyse_core PRIVATE NDEBUG)
    target_include_directories(pathwyse_core
                               PUBLIC ${pathwyse_SOURCE_DIR}/src/core)
    list(APPEND BENCHMARK_SOURCES test_benchmarks_pathwyse.cc)
  endif()

  add_executable(${NAME} ${BENCHMARK_SOURCES})
  if(BENCHMARK_BOOST)
    target_include_directories(${NAME} PUBLIC ${Boost_INCLUDE_DIRS})
    target_link_libraries(${NAME} ${Boost_LIBRARIES})
  endif()
  if(BENCHMARK_PATHWYSE)
    target_link_libraries(${NAME} pathwyse_core pthread)
  endif()
else()
  # Unit tests
  add_executable(
    ${NAME}
    main.cc
    utils.cc
    test_labelling.cc
    test_bidirectional.cc
    test_issue17.cc
    test_issue22.cc
    test_issue38.cc
    test_issue41.cc
    test_issue52.cc
    test_issue69.cc
    test_issue89.cc
    test_issue90.cc
    test_issue91.cc
    test_issue94.cc
    test_issue103.cc
    test_issue104.cc
    test_issue114.cc)
endif()

# note: macOS is APPLE and also UNIX !
if(APPLE)
  set_target_properties(
    ${NAME} PROPERTIES INSTALL_RPATH "@loader_path/../${CMAKE_INSTALL_LIBDIR}")
elseif(UNIX AND NOT APPLE)
  set_target_properties(${NAME} PROPERTIES INSTALL_RPATH
                                           "$ORIGIN/../${CMAKE_INSTALL_LIBDIR}")
endif()

target_include_directories(
  ${NAME}
  PUBLIC ${PROJECT_SOURCE_DIR}/src/cc/
         $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
         $<INSTALL_INTERFACE:include>)

target_link_libraries(${NAME} gtest ${PROJECT_NAME}::BiDirectionalCpp lemon)

add_test(NAME ${NAME} COMMAND $<TARGET_FILE:${NAME}>)
