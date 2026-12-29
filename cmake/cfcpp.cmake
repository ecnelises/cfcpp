# Experimental native C++ builds with cfcpp and the Ninja generator.
# Keep compiler identification and ABI detection enabled. The host toolset
# supplies the linker and archiver.
if(NOT CMAKE_CXX_COMPILER)
  set(CMAKE_CXX_COMPILER cfcpp)
endif()
set(CMAKE_DEPFILE_FLAGS_CXX "-MD -MT <DEP_TARGET> -MF <DEP_FILE>")
set(CMAKE_CXX_DEPFILE_FORMAT gcc)
set(CMAKE_CXX_STANDARD_DEFAULT 23)
set(CMAKE_CXX_EXTENSIONS_DEFAULT OFF)
foreach(edition IN ITEMS 20 23 26)
  set(CMAKE_CXX${edition}_STANDARD_COMPILE_OPTION "-std=c++${edition}")
  set(CMAKE_CXX${edition}_EXTENSION_COMPILE_OPTION "-std=c++${edition}")
endforeach()
