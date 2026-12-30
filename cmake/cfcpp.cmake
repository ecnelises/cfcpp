# Experimental native C++ builds with cfcpp and the Ninja generator.
# Keep compiler identification and ABI detection enabled. The host toolset
# supplies the linker and archiver.
if(NOT CMAKE_CXX_COMPILER)
  set(CMAKE_CXX_COMPILER cfcpp)
endif()
# CMake's built-in compiler ID source does not know cfcpp. Use the
# selected driver's own identity, leaving CMake's compile, link and ABI
# probes enabled. A project using C and C++ may have a different C driver.
if(NOT CMAKE_CXX_COMPILER_ID)
  execute_process(COMMAND "${CMAKE_CXX_COMPILER}" --version --json
                  OUTPUT_VARIABLE _cfcpp_info RESULT_VARIABLE _cfcpp_status
                  TIMEOUT 15 ERROR_QUIET)
  if(_cfcpp_status STREQUAL "0")
    string(JSON _cfcpp_id ERROR_VARIABLE _cfcpp_error GET "${_cfcpp_info}" name)
    if(_cfcpp_id STREQUAL "cfcpp")
      string(JSON CMAKE_CXX_COMPILER_VERSION GET "${_cfcpp_info}" version)
      set(CMAKE_CXX_COMPILER_ID "${_cfcpp_id}")
      set(CMAKE_CXX_COMPILER_ID_RUN TRUE)
    endif()
    unset(_cfcpp_error)
    unset(_cfcpp_id)
  endif()
  unset(_cfcpp_info)
  unset(_cfcpp_status)
endif()
set(CMAKE_DEPFILE_FLAGS_CXX "-MD -MT <DEP_TARGET> -MF <DEP_FILE>")
set(CMAKE_CXX_DEPFILE_FORMAT gcc)
set(CMAKE_CXX_STANDARD_DEFAULT 23)
set(CMAKE_CXX_EXTENSIONS_DEFAULT OFF)
foreach(edition IN ITEMS 20 23 26)
  set(CMAKE_CXX${edition}_STANDARD_COMPILE_OPTION "-std=c++${edition}")
  set(CMAKE_CXX${edition}_EXTENSION_COMPILE_OPTION "-std=c++${edition}")
endforeach()

# Ninja consumes the P1689 report, then writes a Clang-style response
# file to describe the module files. Their contents are cfcpp interfaces.
if(CMAKE_GENERATOR MATCHES "^Ninja" AND CMAKE_VERSION VERSION_GREATER_EQUAL 3.28)
  string(CONCAT CMAKE_CXX_SCANDEP_SOURCE
    "<CMAKE_CXX_COMPILER> <DEFINES> <INCLUDES> <FLAGS>"
    " --scan-deps --scan-object <OBJECT> -MD -MQ <DYNDEP_FILE> -MF <DEP_FILE>"
    " -o <DYNDEP_FILE> <SOURCE>")
  set(CMAKE_CXX_MODULE_MAP_FORMAT "clang")
  set(CMAKE_CXX_MODULE_MAP_FLAG "@<MODULE_MAP_FILE>")
  set(CMAKE_CXX_COMPILE_BMI
      "<CMAKE_CXX_COMPILER> <DEFINES> <INCLUDES> <FLAGS> --precompile -o <OBJECT> <SOURCE>")
endif()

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
