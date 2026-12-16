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

# Hidraulikamodul (Waveshare) vezérlőmagja és tesztjei
file(GLOB HYDRO_SRC ${ROOT}/hidraulika/src/core/*.cpp)
add_library(hydro_core STATIC ${HYDRO_SRC})
target_include_directories(hydro_core PUBLIC ${ROOT}/hidraulika/include)
if(MSVC)
  target_compile_options(hydro_core PRIVATE /W4)
else()
  target_compile_options(hydro_core PRIVATE -Wall -Wextra -Wpedantic -Werror=return-type)
endif()
add_executable(test_hydro ${ROOT}/hidraulika/tests/test_hydro.cpp)
target_link_libraries(test_hydro hydro_core)
add_test(NAME hydro COMMAND test_hydro)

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
  target_include_directories(sprayer_app PUBLIC ${ROOT}/include ${ROOT}/src/app ${ROOT}/generated ${ROOT}/protocol)
  target_link_libraries(sprayer_app PUBLIC sprayer_core hydro_core isobus::Isobus isobus::HardwareIntegration isobus::Utility)

  # Hidraulikamodul ISOBUS-oldala + kapcsolat-szimuláció (permetezővezérlő ↔ modul virtuális CAN-en)
  file(GLOB HYDRO_APP_SRC ${ROOT}/hidraulika/src/app/*.cpp)
  add_library(hydro_app STATIC ${HYDRO_APP_SRC})
  target_include_directories(hydro_app PUBLIC ${ROOT}/hidraulika/src/app)
  target_link_libraries(hydro_app PUBLIC hydro_core isobus::Isobus isobus::HardwareIntegration isobus::Utility)
  add_executable(hydro_link_sim ${ROOT}/hidraulika/tests/hydro_link_sim.cpp)
  target_link_libraries(hydro_link_sim hydro_app sprayer_app)
  add_test(NAME hydro_link_sim COMMAND hydro_link_sim)

  # AUX-N hozzárendelések + Touch Joystick címkék (protocol/aux_label_protocol.h)
  add_executable(test_aux ${ROOT}/tests/host/test_aux.cpp)
  target_link_libraries(test_aux sprayer_app isobus::Isobus isobus::HardwareIntegration)
  add_test(NAME aux_labels COMMAND test_aux)

  # A pool saját méretezésének unit tesztjei
  add_executable(test_scaler ${ROOT}/tests/host/test_scaler.cpp)
  target_link_libraries(test_scaler sprayer_app isobus::Isobus isobus::HardwareIntegration)
  target_compile_definitions(test_scaler PRIVATE SPRAYER_POOL_FILE="${ROOT}/generated/object_pool.iop")
  add_test(NAME pool_scaler COMMAND test_scaler)

  # Object pool ellenőrzése az AgIsoStack++ saját VT-szerver parserével
  add_executable(iop_check ${ROOT}/tests/host/iop_check.cpp)
  target_link_libraries(iop_check isobus::Isobus isobus::HardwareIntegration isobus::Utility)
  add_test(NAME object_pool COMMAND iop_check ${ROOT}/generated/object_pool.iop)

  # Teljes ISOBUS-szimuláció virtuális CAN-en: saját ECU + TC szerver + VT szerver-teszt
  add_executable(isobus_sim ${ROOT}/tests/host/isobus_sim.cpp)
  target_link_libraries(isobus_sim sprayer_app)
  add_test(NAME isobus_sim_480 COMMAND isobus_sim ${ROOT}/generated/object_pool.iop 480 80 80)
  # Müller BASIC (400×400, 120×80 softkey)
  add_test(NAME isobus_sim_basic_400 COMMAND isobus_sim ${ROOT}/generated/object_pool.iop 400 120 80)
  # négyzetes / kisebb softkey-k (pl. Dammann HD12 / Touch1200 jellegű terminál)
  add_test(NAME isobus_sim_hd12_square COMMAND isobus_sim ${ROOT}/generated/object_pool.iop 576 80 80)
  add_test(NAME isobus_sim_wide_keys COMMAND isobus_sim ${ROOT}/generated/object_pool.iop 600 100 64)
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
  target_compile_definitions(web_demo PRIVATE WEB_DIR="${ROOT}/web" POOL_FILE="${ROOT}/generated/object_pool.iop")
  target_link_libraries(web_demo sprayer_app isobus::Isobus isobus::HardwareIntegration)
endif()
