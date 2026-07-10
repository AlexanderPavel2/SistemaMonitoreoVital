# Additional clean files
cmake_minimum_required(VERSION 3.16)

if("${CONFIG}" STREQUAL "" OR "${CONFIG}" STREQUAL "")
  file(REMOVE_RECURSE
  "CMakeFiles\\SistemaMonitoreoVital_autogen.dir\\AutogenUsed.txt"
  "CMakeFiles\\SistemaMonitoreoVital_autogen.dir\\ParseCache.txt"
  "SistemaMonitoreoVital_autogen"
  )
endif()
