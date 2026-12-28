# fepor pc port: every src/game unit as one static library built against aurora's sdk, and a host executable.
# configure and build from wsl with tools/port_build.sh, or directly:
#   cmake -S port -B port/build -G Ninja -DAURORA_DIR=<aurora checkout> && cmake --build port/build
cmake_minimum_required(VERSION 3.25)
project(fepor_port LANGUAGES C CXX)

set(CMAKE_C_STANDARD 11)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

get_filename_component(FEPOR_ROOT "${CMAKE_CURRENT_SOURCE_DIR}/.." ABSOLUTE)
set(FEPOR_DATA_DIR "${FEPOR_ROOT}/build/port_data" CACHE PATH "generated game data schema")
if (NOT EXISTS "${FEPOR_DATA_DIR}/stamp")
  find_package(Python3 COMPONENTS Interpreter REQUIRED)
  message(STATUS "fepor: generating static data schema with tools/port_data.py")
  execute_process(
    COMMAND "${Python3_EXECUTABLE}" "${FEPOR_ROOT}/tools/port_data.py" --out "${FEPOR_DATA_DIR}"
    WORKING_DIRECTORY "${FEPOR_ROOT}"
    RESULT_VARIABLE _port_data_rc
  )
  if (NOT _port_data_rc EQUAL 0)
    message(FATAL_ERROR "fepor: tools/port_data.py failed (exit ${_port_data_rc})")
  endif ()
endif ()
set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS "${FEPOR_DATA_DIR}/stamp")
file(GLOB _data_paths CONFIGURE_DEPENDS "${FEPOR_DATA_DIR}/data_*.c")
if (NOT _data_paths)
  message(FATAL_ERROR "fepor: generated data schema sources are missing. Run python3 tools/port_data.py")
endif ()
set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS ${_data_paths})
foreach (DATA_SOURCE IN LISTS _data_paths)
  file(SHA256 "${DATA_SOURCE}" DATA_SHA256)
  set_property(SOURCE "${DATA_SOURCE}" APPEND PROPERTY COMPILE_DEFINITIONS "FEPOR_DATA_SHA256_${DATA_SHA256}")
endforeach ()

set(AURORA_DIR "${FEPOR_ROOT}/extern/aurora" CACHE PATH "aurora checkout")
# units left out of fepor_game, one path per line, for real api differences that don't compile yet
set(FEPOR_SKIP_LIST "${CMAKE_CURRENT_SOURCE_DIR}/skip_units.txt" CACHE FILEPATH "units to leave out")

if (NOT EXISTS "${AURORA_DIR}/CMakeLists.txt")
  message(FATAL_ERROR "fepor: no aurora at ${AURORA_DIR}, pass -DAURORA_DIR=<checkout>")
endif ()
set(AURORA_ENABLE_TESTS OFF CACHE BOOL "" FORCE)
set(AURORA_ENABLE_EXAMPLES OFF CACHE BOOL "" FORCE)
add_subdirectory("${AURORA_DIR}" aurora EXCLUDE_FROM_ALL)
include("${CMAKE_CURRENT_SOURCE_DIR}/aurora_device_lock.cmake")
include("${AURORA_DIR}/cmake/AuroraCopyRuntimeDLLs.cmake")

# game units. a unit with #pragma cplusplus on compiles whole as c++, the rest as c
# every src/game file is a unit ninja builds. they are listed in the order of the binary (config/GFEP01/splits.txt), because the
# linker lays the library out in this order, so no file name or folder changes the exe. files without code there come last
file(GLOB_RECURSE _found_paths CONFIGURE_DEPENDS RELATIVE "${FEPOR_ROOT}" "${FEPOR_ROOT}/src/game/*.c")
set(_splits "${FEPOR_ROOT}/config/GFEP01/splits.txt")
set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS "${_splits}")
file(STRINGS "${_splits}" _split_lines REGEX "^[^ \t]|^[ \t]+\\.text[ \t]")
set(_unit "")
set(_unit_keys "")
foreach (_line IN LISTS _split_lines)
  if (_line MATCHES "^(game/.+\\.c):")
    set(_unit "src/${CMAKE_MATCH_1}")
  elseif (_line MATCHES "^[^ \t]")
    set(_unit "")
  elseif (_unit AND _line MATCHES "start:0x([0-9A-F]+)")
    list(APPEND _unit_keys "${CMAKE_MATCH_1} ${_unit}")
  endif ()
endforeach ()
list(SORT _unit_keys)
list(TRANSFORM _unit_keys REPLACE "^[0-9A-F]+ " "" OUTPUT_VARIABLE _unit_paths)
list(REMOVE_ITEM _found_paths ${_unit_paths})
list(SORT _found_paths)
list(APPEND _unit_paths ${_found_paths})
set(_skip "")
if (EXISTS "${FEPOR_SKIP_LIST}")
  set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS "${FEPOR_SKIP_LIST}")
  file(STRINGS "${FEPOR_SKIP_LIST}" _skip REGEX "^src/")
endif ()
set(FEPOR_GAME_SOURCES "")
set(_n_cxx 0)
foreach (_unit IN LISTS _unit_paths)
  if (_unit IN_LIST _skip)
    continue ()
  endif ()
  set(_path "${FEPOR_ROOT}/${_unit}")
  file(STRINGS "${_path}" _cpp REGEX "^[ \t]*#[ \t]*pragma[ \t]+cplusplus[ \t]+on" LIMIT_COUNT 1)
  if (_cpp)
    set_source_files_properties("${_path}" PROPERTIES LANGUAGE CXX)
    math(EXPR _n_cxx "${_n_cxx} + 1")
  endif ()
  list(APPEND FEPOR_GAME_SOURCES "${_path}")
endforeach ()
if (NOT MSVC)
  # lx1: gcc may optimise on undefined behaviour that msvc leaves alone, and the decomp code relies on it. one loop reads a
  # word past its array as the original does (DrawCapacityDial), which -faggressive-loop-optimizations takes as its end
  add_compile_options(-fno-strict-aliasing -fwrapv -fcommon -ffp-contract=off -fno-lifetime-dse
    -fno-delete-null-pointer-checks -fno-aggressive-loop-optimizations)
  # the windows build's /Ob1: only functions declared inline are inlined, and nothing is reshaped across functions. the
  # game calls some functions through casts to other prototypes, and gcc would inline those by position and lose the
  # hidden result pointer (StrConcatChars in the adept and wide battle cases)
  add_compile_options(-fno-inline-functions -fno-inline-small-functions -fno-inline-functions-called-once
    -fno-indirect-inlining -fno-partial-inlining -fno-ipa-cp -fno-ipa-sra -fno-ipa-icf -fno-ipa-ra -fno-ipa-bit-cp -fno-ipa-vrp)
endif ()
if (MSVC AND CMAKE_C_COMPILER_ARCHITECTURE_ID STREQUAL "x64")
  enable_language(ASM_MASM)
  # pf2: the _penter hook at every function entry is only read by the coverage build, a normal exe paid for it
  if (FEPOR_COVERAGE_MAP)
    set_source_files_properties(${FEPOR_GAME_SOURCES} PROPERTIES COMPILE_OPTIONS /Gh)
  endif ()
endif ()
# host-only game code: the vm builtin thunks tools/port_vm.py generates
list(APPEND FEPOR_GAME_SOURCES "${CMAKE_CURRENT_SOURCE_DIR}/src/vm_natives.c")
# host bodies for what the dol gets from the sdk, msl, musyx and the mwcc runtime
file(GLOB _host_paths CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/src/host/*.c" "${CMAKE_CURRENT_SOURCE_DIR}/src/host/*.cpp")
list(APPEND FEPOR_GAME_SOURCES ${_host_paths} ${_data_paths})
# aurora's input header needs c++20, the rest of the host code builds as c++17
if (MSVC)
  set_source_files_properties("${CMAKE_CURRENT_SOURCE_DIR}/src/host/port_controls.cpp" PROPERTIES COMPILE_OPTIONS /std:c++20)
  set_source_files_properties("${CMAKE_CURRENT_SOURCE_DIR}/src/host/port_textures.cpp" PROPERTIES COMPILE_OPTIONS /std:c++20)
  set_source_files_properties("${CMAKE_CURRENT_SOURCE_DIR}/src/host/port_button_icons.cpp" PROPERTIES COMPILE_OPTIONS /std:c++20)
  set_source_files_properties("${CMAKE_CURRENT_SOURCE_DIR}/src/host/port_page.cpp" PROPERTIES COMPILE_OPTIONS /std:c++20)
  # ct2
  set_source_files_properties("${CMAKE_CURRENT_SOURCE_DIR}/src/host/port_pad.cpp" "${CMAKE_CURRENT_SOURCE_DIR}/src/host/port_rumble.cpp"
    PROPERTIES COMPILE_OPTIONS /std:c++20)
else ()
  set_source_files_properties("${CMAKE_CURRENT_SOURCE_DIR}/src/host/port_controls.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/host/port_textures.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/host/port_page.cpp" "${CMAKE_CURRENT_SOURCE_DIR}/src/host/port_button_icons.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/host/port_pad.cpp" "${CMAKE_CURRENT_SOURCE_DIR}/src/host/port_rumble.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/host/port_capture.cpp" PROPERTIES COMPILE_OPTIONS -std=gnu++20)
endif ()
# what the Help page calls this build. tools/port_build.sh gives the date and the commit
set(FEPOR_VERSION "" CACHE STRING "name of this build, shown on the Help page")
if (FEPOR_VERSION)
  set_property(SOURCE "${CMAKE_CURRENT_SOURCE_DIR}/src/host/port_page_text.cpp" APPEND PROPERTY COMPILE_DEFINITIONS "FEPOR_VERSION=\"${FEPOR_VERSION}\"")
endif ()
list(LENGTH FEPOR_GAME_SOURCES _n_units)
list(LENGTH _skip _n_skip)
message(STATUS "fepor: ${_n_units} game units (${_n_cxx} c++), ${_n_skip} skipped")

set(MUSYX_ROOT "${FEPOR_ROOT}/libs/musyx")
set(MUSYX_RUNTIME "${MUSYX_ROOT}/src/musyx/runtime")
file(GLOB MUSYX_SOURCES CONFIGURE_DEPENDS
  "${MUSYX_RUNTIME}/*.c" "${MUSYX_RUNTIME}/*/*.c")
list(REMOVE_ITEM MUSYX_SOURCES "${MUSYX_RUNTIME}/dsp_import.c")

add_library(fepor_game STATIC ${FEPOR_GAME_SOURCES} ${MUSYX_SOURCES})
# fz1: the address and undefined behaviour sanitizers on the game and host code, not on aurora or dawn. a report does not end
# the run. alignment and shifts of negative values are left out, the original code has both everywhere and neither matters on
# x64 or ppc. the vptr check needs type records that some game classes don't have. common symbols get no red zones, so they become plain definitions
option(FEPOR_SANITIZE "build the game with address and undefined behaviour sanitizers (gcc)" OFF)
if (FEPOR_SANITIZE)
  target_compile_definitions(fepor_game PRIVATE FEPOR_SANITIZE)
  target_compile_options(fepor_game PRIVATE -fno-common -fno-omit-frame-pointer -fsanitize=address -fsanitize-recover=address
    -fsanitize=undefined,float-cast-overflow -fno-sanitize=alignment,shift-base,vptr)
  # which functions a run reached (port_coverage.cpp). the host's classes count too, since the linker may take a class method of a
  # header from any file
  set_property(SOURCE ${FEPOR_GAME_SOURCES} APPEND PROPERTY COMPILE_OPTIONS -finstrument-functions)
  set(_plain_paths ${_host_paths})
  list(FILTER _plain_paths EXCLUDE REGEX "/(rt_(bases|debug|map|menu|objects|order|sound|startup|string|texdb|ui|visitor|widget)[a-z_]*|port_(state|fixture|pc|page|corner)[a-z_]*)\\.cpp$")
  set_property(SOURCE ${_plain_paths} APPEND PROPERTY COMPILE_OPTIONS -fno-instrument-functions)
  # the units that keep or read the heap's own block headers, which the build poisons for everyone else (port_asan.cpp)
  set_property(SOURCE "${FEPOR_ROOT}/src/game/system/arena.c" "${FEPOR_ROOT}/src/game/system/arena_alloc_block.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/host/port_runtime.cpp" "${CMAKE_CURRENT_SOURCE_DIR}/src/host/port_wide_buffers.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/host/port_asan.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/host/port_late_free.cpp" "${CMAKE_CURRENT_SOURCE_DIR}/src/host/port_coverage.cpp" APPEND PROPERTY COMPILE_OPTIONS -fno-sanitize=address)
  # the hook takes the address of c99 inline functions that no object holds. the plain build links without this
  target_link_options(fepor_game PUBLIC -fsanitize=address -fsanitize=undefined
    -Wl,--unresolved-symbols=ignore-in-object-files)
endif ()
# the two files that need aurora's own headers: its record of the gx registers and the check of its shader lists. they build as aurora's
# gx library does and touch nothing of the game
add_library(fepor_aurora STATIC src/aurora/port_gx_record.cpp src/aurora/port_shader_list.cpp)
target_compile_features(fepor_aurora PRIVATE cxx_std_20)
target_include_directories(fepor_aurora PRIVATE "${AURORA_DIR}" "${FEPOR_ROOT}/include")
target_compile_definitions(fepor_aurora PRIVATE WEBGPU_DAWN)
target_link_libraries(fepor_aurora PRIVATE aurora::gx absl::flat_hash_map sqlite3 Tracy::TracyClient)
if (MSVC)
  target_compile_options(fepor_aurora PRIVATE /Zc:__cplusplus /utf-8)
endif ()
target_link_libraries(fepor_game PUBLIC fepor_aurora)
# sd1: aurora checks each draw as it does in a debug build (validate_shader_config) and names the stage that reads what no draw made
option(FEPOR_VALIDATE_DRAWS "build aurora's gx library with its debug checks" OFF)
if (FEPOR_VALIDATE_DRAWS)
  target_compile_options(aurora_gx PRIVATE $<IF:$<BOOL:${MSVC}>,/UNDEBUG,-UNDEBUG>)
endif ()
target_include_directories(fepor_game PRIVATE "${MUSYX_ROOT}/include" "${MUSYX_RUNTIME}")
target_compile_definitions(fepor_game PRIVATE MUSY_TARGET=MUSY_TARGET_PC MUSY_VERSION_PATCH=3)
if (MSVC)
  target_compile_definitions(fepor_game PRIVATE _USE_MATH_DEFINES)
endif ()
# aurora's sdk headers come first, then fepor's own. no msl and no libs/dolphin.
# aurora's gba.h includes <types.h>, which include/dolphin at the end provides
target_include_directories(fepor_game PRIVATE "${AURORA_DIR}/include" "${FEPOR_ROOT}/include" "${FEPOR_ROOT}/src"
  "${AURORA_DIR}/include/dolphin")
# the build's version defines. PORT_AURORA makes the prelude take the sdk types and declarations from aurora
target_compile_definitions(fepor_game PRIVATE BUILD_VERSION=0 VERSION_GFEP01 VERSION=1 NDEBUG=1 PORT_AURORA FEPOR_RUNTIME)
if (MSVC)
  # the crt's posix names (itoa, unlink) are game function names here
  target_compile_definitions(fepor_game PRIVATE _CRT_DECLARE_NONSTDC_NAMES=0 _CRT_SECURE_NO_WARNINGS)
endif ()
# aurora::core brings TARGET_PC=1 and AURORA
target_link_libraries(fepor_game PUBLIC aurora::core)
# mo1: port_disc_direct.cpp includes nod's header, which comes with aurora's disc library
target_link_libraries(fepor_game PRIVATE aurora::dvd)
if (MSVC)
  # c4068 unknown pragma. /Zc:__cplusplus so aurora's types.h sees c++17
  target_compile_options(fepor_game PRIVATE /W3 /wd4068 /Zc:__cplusplus /bigobj /utf-8)
endif ()

if (NOT MSVC)
  # keep zero-initialized const globals at distinct addresses so the runtime dol loader can populate them
  set_property(SOURCE ${_data_paths} APPEND PROPERTY COMPILE_OPTIONS -fno-merge-constants)
  # msvc only warns about these pointer and integer mixes, gcc 14 stops on them
  target_compile_options(fepor_game PRIVATE $<$<COMPILE_LANGUAGE:CXX>:-fpermissive>
    $<$<COMPILE_LANGUAGE:C>:-Wno-error=incompatible-pointer-types -Wno-error=int-conversion>)
  # the host's own c++ files get no such leave: msvc stops on a dropped const and on a void * passed as another pointer
  set(_strict_paths ${_host_paths})
  list(FILTER _strict_paths INCLUDE REGEX "\\.cpp$")
  set_property(SOURCE ${_strict_paths} APPEND PROPERTY COMPILE_OPTIONS -fno-permissive)
endif ()

add_executable(fepor src/main.c)
target_include_directories(fepor PRIVATE "${FEPOR_ROOT}/include")
if (MSVC AND CMAKE_C_COMPILER_ARCHITECTURE_ID STREQUAL "x64")
  # keep aurora's transitive c++ compiler options out of ml64
  add_library(fepor_coverage OBJECT src/host/port_coverage.asm)
  target_sources(fepor PRIVATE $<TARGET_OBJECTS:fepor_coverage>)
endif ()
if (WIN32)
  target_link_libraries(fepor PRIVATE dbghelp d3d11 dwmapi ole32 runtimeobject windowscodecs)
else ()
  find_package(X11 REQUIRED)
  # port_capture.cpp waits for the render worker through aurora's gfx.hpp, which includes dawn's headers
  target_link_libraries(fepor_game PRIVATE dawn::dawncpp_headers X11::X11 PNG::PNG ${CMAKE_DL_LIBS} m)
  # port_linux.cpp aligns the game's main memory
  target_link_options(fepor PRIVATE -Wl,--wrap=calloc)
endif ()
target_link_libraries(fepor PRIVATE fepor_game aurora::main aurora::core aurora::gx aurora::gd aurora::mtx aurora::os
  aurora::pad aurora::si aurora::vi aurora::dvd aurora::card aurora::thp)
# opt-in for the coverage build (see tools/port_build.sh): the map file names each function's object
option(FEPOR_COVERAGE_MAP "write fepor.map next to the exe" OFF)
if (MSVC AND FEPOR_COVERAGE_MAP)
  target_link_options(fepor PRIVATE /MAP)
  # the normal build leaves the musyx sources unhooked, the coverage build hooks them too
  if (CMAKE_C_COMPILER_ARCHITECTURE_ID STREQUAL "x64")
    set_source_files_properties(${MUSYX_SOURCES} PROPERTIES COMPILE_OPTIONS /Gh)
  endif ()
endif ()
aurora_copy_runtime_dlls(fepor)
