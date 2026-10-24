# PC-s (Linux/Windows/macOS) fordítás: unit tesztek, ISOBUS-szimulátor, object pool ellenőrzés.
# Az ESP32 firmware-t NEM ez fordítja, hanem a PlatformIO (platformio.ini).
#
#   cmake -S host -B build-host -DCMAKE_BUILD_TYPE=Release
#   cmake --build build-host -j
#   ctest --test-dir build-host --output-on-failure
cmake_minimum_required(VERSION 3.16)
project(sprayer_host CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(ROOT ${CMAKE_CURRENT_SOURCE_DIR}/..)

option(SPRAYER_WITH_ISOBUS "AgIsoStack++ alapú ISOBUS réteg és szimulátor fordítása" ON)
set(AGISOSTACK_DIR "" CACHE PATH "Helyi AgIsoStack-plus-plus forrás (üres = letöltés)")

file(GLOB CORE_SRC ${ROOT}/src/core/*.cpp)
add_library(sprayer_core STATIC ${CORE_SRC})
target_include_directories(sprayer_core PUBLIC ${ROOT}/include)
if(MSVC)
  target_compile_options(sprayer_core PRIVATE /W4)
else()
  target_compile_options(sprayer_core PRIVATE -Wall -Wextra -Wpedantic -Werror=return-type)
endif()

enable_testing()
add_executable(test_core ${ROOT}/tests/host/test_core.cpp)
target_link_libraries(test_core sprayer_core)
add_test(NAME core COMMAND test_core)

if(SPRAYER_WITH_ISOBUS)
  include(FetchContent)
  if(AGISOSTACK_DIR)
    FetchContent_Declare(isobus SOURCE_DIR ${AGISOSTACK_DIR})
  else()
    # ugyanaz a rögzített verzió, mint a platformio.ini-ben
    FetchContent_Declare(isobus
      GIT_REPOSITORY https://github.com/Open-Agriculture/AgIsoStack-plus-plus.git
      GIT_TAG 3e37ba629b53b565fa80c63feaed027a9156d3b9)
  endif()
  set(CAN_DRIVER "VirtualCAN" CACHE STRING "" FORCE)
  set(BUILD_TESTING OFF CACHE BOOL "" FORCE)
  set(BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
  FetchContent_MakeAvailable(isobus)

  file(GLOB APP_SRC ${ROOT}/src/app/*.cpp)
  add_library(sprayer_app STATIC ${APP_SRC})
  target_include_directories(sprayer_app PUBLIC ${ROOT}/include ${ROOT}/src/app ${ROOT}/generated)
  target_link_libraries(sprayer_app PUBLIC sprayer_core isobus::Isobus isobus::HardwareIntegration isobus::Utility)

  # Object pool ellenőrzése az AgIsoStack++ saját VT-szerver parserével
  add_executable(iop_check ${ROOT}/tests/host/iop_check.cpp)
  target_link_libraries(iop_check isobus::Isobus isobus::HardwareIntegration isobus::Utility)
  add_test(NAME object_pool COMMAND iop_check ${ROOT}/generated/object_pool.iop)

  # Teljes ISOBUS-szimuláció virtuális CAN-en: saját ECU + TC szerver + VT szerver-teszt
  add_executable(isobus_sim ${ROOT}/tests/host/isobus_sim.cpp)
  target_link_libraries(isobus_sim sprayer_app)
  add_test(NAME isobus_sim COMMAND isobus_sim ${ROOT}/generated/object_pool.iop)
endif()

# Webes felület demószerver (opcionális, a cpp-httplib fejlécet letölti)
option(SPRAYER_WEB_DEMO "Webes demószerver fordítása" OFF)
set(HTTPLIB_DIR "" CACHE PATH "Helyi cpp-httplib könyvtár (üres = letöltés)")
if(SPRAYER_WITH_ISOBUS AND SPRAYER_WEB_DEMO)
  if(HTTPLIB_DIR)
    set(httplib_SOURCE_DIR ${HTTPLIB_DIR})
  else()
    FetchContent_Declare(httplib GIT_REPOSITORY https://github.com/yhirose/cpp-httplib.git GIT_TAG v0.18.3)
    FetchContent_Populate(httplib)
  endif()
  add_executable(web_demo ${ROOT}/tests/host/web_demo.cpp)
  target_include_directories(web_demo PRIVATE ${httplib_SOURCE_DIR})
  target_compile_definitions(web_demo PRIVATE WEB_DIR="${ROOT}/web")
  target_link_libraries(web_demo sprayer_app isobus::Isobus isobus::HardwareIntegration)
endif()
