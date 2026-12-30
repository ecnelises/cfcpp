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

# CMake's fallback for an unknown compiler runs "ar qc". A Windows
# developer shell supplies the COFF librarian, which has its own syntax.
# Honor custom archive rules and use the caller's archiver if specified.
if(CMAKE_HOST_WIN32 AND (NOT CMAKE_SYSTEM_NAME OR CMAKE_SYSTEM_NAME STREQUAL "Windows")
   AND NOT DEFINED CMAKE_CXX_CREATE_STATIC_LIBRARY
   AND NOT DEFINED CMAKE_CXX_ARCHIVE_CREATE)
  find_program(CMAKE_AR NAMES lib.exe llvm-lib.exe)
  get_filename_component(_cfcpp_librarian "${CMAKE_AR}" NAME)
  string(TOLOWER "${_cfcpp_librarian}" _cfcpp_librarian)
  if(_cfcpp_librarian MATCHES "^(llvm-)?lib([.]exe)?$")
    set(CMAKE_CXX_CREATE_STATIC_LIBRARY
        "<CMAKE_AR> /nologo <LINK_FLAGS> /out:<TARGET> <OBJECTS>")
  endif()
  unset(_cfcpp_librarian)
endif()
