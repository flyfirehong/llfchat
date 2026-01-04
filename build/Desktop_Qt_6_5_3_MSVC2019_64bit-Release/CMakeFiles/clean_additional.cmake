# Additional clean files
cmake_minimum_required(VERSION 3.16)

if("${CONFIG}" STREQUAL "" OR "${CONFIG}" STREQUAL "Release")
  file(REMOVE_RECURSE
  "CMakeFiles\\llfchat_autogen.dir\\AutogenUsed.txt"
  "CMakeFiles\\llfchat_autogen.dir\\ParseCache.txt"
  "llfchat_autogen"
  )
endif()
