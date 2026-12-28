# aurora calls one dawn device from several threads without dawn's lock for it (ImplicitDeviceSynchronization). on d3d12 a bind group
# that is made while a submitted frame drops an old one then reads a freed entry of dawn's sampler cache, and the game crashes or
# hangs. this builds aurora's gpu.cpp from a copy that asks for the lock. the checkout stays as it is
set(_from "${AURORA_DIR}/lib/webgpu/gpu.cpp")
set(_to "${CMAKE_CURRENT_BINARY_DIR}/aurora_patched/gpu.cpp")
set(_last_feature "feature == wgpu::FeatureName::DualSourceBlending) {\n        if (")
set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS "${_from}")
file(READ "${_from}" _text)
string(REPLACE "\r\n" "\n" _text "${_text}")
string(FIND "${_text}" "ImplicitDeviceSynchronization" _has_lock)
if (_has_lock EQUAL -1)
  string(FIND "${_text}" "${_last_feature}" _at)
  get_target_property(_sources aurora_core SOURCES)
  set(_kept ${_sources})
  list(FILTER _kept EXCLUDE REGEX "(^|/)lib/webgpu/gpu\\.cpp$")
  list(LENGTH _sources _count)
  list(LENGTH _kept _count_kept)
  math(EXPR _taken "${_count} - ${_count_kept}")
  if (_at EQUAL -1 OR NOT _taken EQUAL 1)
    # another aurora than the one release.yml names. it builds, but the rare crash is back
    message(WARNING "fepor: this aurora differs from the one fepor is tested with, so dawn's device lock stays off and the game can "
      "crash now and then on Direct3D 12. See port/aurora_device_lock.cmake")
    return()
  endif ()
  string(REPLACE "${_last_feature}"
    "feature == wgpu::FeatureName::DualSourceBlending ||\n          feature == wgpu::FeatureName::ImplicitDeviceSynchronization) {\n        if ("
    _text "${_text}")
  # an unchanged copy keeps its time, so a new configure doesn't compile it again
  set(_old "")
  if (EXISTS "${_to}")
    file(READ "${_to}" _old)
  endif ()
  if (NOT _old STREQUAL _text)
    file(WRITE "${_to}" "${_text}")
  endif ()
  set_property(TARGET aurora_core PROPERTY SOURCES ${_kept} "${_to}")
  # the copy includes its neighbours by relative paths
  set_source_files_properties("${_to}" TARGET_DIRECTORY aurora_core PROPERTIES INCLUDE_DIRECTORIES "${AURORA_DIR}/lib/webgpu")
  message(STATUS "fepor: aurora's gpu.cpp is built with dawn's device lock")
else ()
  message(STATUS "fepor: aurora asks for dawn's device lock itself, port/aurora_device_lock.cmake can go")
endif ()
