#----------------------------------------------------------------------------------------
# Global project settings
#----------------------------------------------------------------------------------------

cmake_minimum_required( VERSION 3.15 )

project(streamtosink LANGUAGES C CXX VERSION 0.0.1)

#----------------------------------------------------------------------------------------
# Dependency
#----------------------------------------------------------------------------------------

find_package(asio)
find_package(GTest REQUIRED)

#----------------------------------------------------------------------------------------
# The library itself and usage example
#----------------------------------------------------------------------------------------
add_library(streamtosink_lib
  src/streamer.cpp
  src/asio_receiver.cpp
  src/router.cpp
)

target_include_directories(streamtosink_lib
PUBLIC
  ${CMAKE_CURRENT_SOURCE_DIR}/include
PRIVATE
  ${CMAKE_CURRENT_SOURCE_DIR}/src
)

target_link_libraries(streamtosink_lib 
PUBLIC
  asio::asio
)

if(WIN32)
  target_compile_definitions(streamtosink_lib PUBLIC _WIN32_WINNT=0x0A00)
  target_link_libraries(streamtosink_lib PUBLIC ws2_32)
endif()

target_compile_features(streamtosink_lib
PUBLIC
  cxx_std_20
)

target_compile_options(streamtosink_lib
PRIVATE
  -Wall
  -Wextra
  -Werror
)


# example of usage
add_executable(streamtosink
  main.cpp
)

target_link_libraries(streamtosink
PRIVATE
  streamtosink_lib
  asio::asio
)

target_compile_features(streamtosink
PRIVATE
  cxx_std_20
)


#----------------------------------------------------------------------------------------
# Tests
#----------------------------------------------------------------------------------------
enable_testing()
add_subdirectory(tests)