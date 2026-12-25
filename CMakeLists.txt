cmake_minimum_required(VERSION 3.28)
project(cfcpp LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)

set(_default_modules OFF)
if(CMAKE_GENERATOR MATCHES "Ninja" AND NOT CMAKE_CXX_COMPILER_ID STREQUAL "AppleClang")
  set(_default_modules ON)
endif()
option(CFCPP_BUILD_MODULES "Build C++23 named module wrappers (requires Ninja and Clang/GCC with scan-deps)" ${_default_modules})

find_package(Threads REQUIRED)
find_package(Python3 3.11 COMPONENTS Interpreter)

# Refresh generated/revision.hpp only when HEAD changes to preserve incremental builds.
set(CFCPP_REVISION_HEADER "${CMAKE_BINARY_DIR}/generated/revision.hpp")
execute_process(
  COMMAND git rev-parse --verify HEAD
  WORKING_DIRECTORY "${CMAKE_SOURCE_DIR}"
  OUTPUT_VARIABLE CFCPP_GIT_REVISION
  OUTPUT_STRIP_TRAILING_WHITESPACE
  ERROR_QUIET
  RESULT_VARIABLE CFCPP_GIT_RESULT
)
if(NOT CFCPP_GIT_RESULT EQUAL 0 OR "${CFCPP_GIT_REVISION}" STREQUAL "")
  set(CFCPP_GIT_REVISION "unknown")
endif()
file(MAKE_DIRECTORY "${CMAKE_BINARY_DIR}/generated")
set(_revision_content "#define CFCPP_REVISION \"${CFCPP_GIT_REVISION}\"\n")
if(EXISTS "${CFCPP_REVISION_HEADER}")
  file(READ "${CFCPP_REVISION_HEADER}" _existing_revision)
else()
  set(_existing_revision "")
endif()
if(NOT "${_existing_revision}" STREQUAL "${_revision_content}")
  file(WRITE "${CFCPP_REVISION_HEADER}" "${_revision_content}")
endif()

file(GLOB CFCPP_BASE_SOURCES CONFIGURE_DEPENDS "${CMAKE_SOURCE_DIR}/src/base/*.cpp")
file(GLOB CFCPP_FRONT_SOURCES CONFIGURE_DEPENDS "${CMAKE_SOURCE_DIR}/src/front/*.cpp")
file(GLOB CFCPP_IR_SOURCES CONFIGURE_DEPENDS "${CMAKE_SOURCE_DIR}/src/ir/*.cpp")
file(GLOB CFCPP_ENGINE_SOURCES CONFIGURE_DEPENDS "${CMAKE_SOURCE_DIR}/src/engine/*.cpp")
file(GLOB CFCPP_BACKEND_SOURCES CONFIGURE_DEPENDS "${CMAKE_SOURCE_DIR}/src/backend/*.cpp")
file(GLOB CFCPP_TOOL_SOURCES CONFIGURE_DEPENDS "${CMAKE_SOURCE_DIR}/src/tools/*.cpp")

set(CFCPP_WARNINGS -Wall -Wextra -Wpedantic -Wno-missing-field-initializers)

function(cfcpp_layer target)
  set_target_properties(${target} PROPERTIES CXX_SCAN_FOR_MODULES OFF)
  target_include_directories(${target} PUBLIC "${CMAKE_SOURCE_DIR}/src")
  target_compile_options(${target} PRIVATE ${CFCPP_WARNINGS})
endfunction()

add_library(cfcpp_base OBJECT ${CFCPP_BASE_SOURCES})
cfcpp_layer(cfcpp_base)

add_library(cfcpp_ir OBJECT ${CFCPP_IR_SOURCES})
cfcpp_layer(cfcpp_ir)
set_source_files_properties("${CMAKE_SOURCE_DIR}/src/ir/eval.cpp"
  PROPERTIES COMPILE_OPTIONS "-frounding-math"
)

add_library(cfcpp_front OBJECT ${CFCPP_FRONT_SOURCES})
cfcpp_layer(cfcpp_front)

add_library(cfcpp_engine OBJECT ${CFCPP_ENGINE_SOURCES})
cfcpp_layer(cfcpp_engine)
set_source_files_properties("${CMAKE_SOURCE_DIR}/src/engine/protocol.cpp"
  PROPERTIES COMPILE_OPTIONS "-include;${CFCPP_REVISION_HEADER}"
)

add_library(cfcpp_core STATIC
  $<TARGET_OBJECTS:cfcpp_base>
  $<TARGET_OBJECTS:cfcpp_ir>
  $<TARGET_OBJECTS:cfcpp_front>
  $<TARGET_OBJECTS:cfcpp_engine>
)
set_target_properties(cfcpp_core PROPERTIES
  OUTPUT_NAME cfcpp
  ARCHIVE_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/lib"
  CXX_SCAN_FOR_MODULES OFF
)
target_include_directories(cfcpp_core PUBLIC "${CMAKE_SOURCE_DIR}/src")

add_library(cfcpp_backend STATIC ${CFCPP_BACKEND_SOURCES})
cfcpp_layer(cfcpp_backend)
target_link_libraries(cfcpp_backend PUBLIC cfcpp_core)

add_executable(cfcpp ${CFCPP_TOOL_SOURCES})
set_target_properties(cfcpp PROPERTIES
  RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin"
  CXX_SCAN_FOR_MODULES OFF
)
target_compile_options(cfcpp PRIVATE ${CFCPP_WARNINGS})
target_link_libraries(cfcpp PRIVATE cfcpp_backend cfcpp_core)

set(CFCPP_TOOL_SYMLINKS cfcpp-fe cfcpp-opt cfcpp-codegen cfcpp-vm cfcpp-scan-deps cfcpp-check)
foreach(_tool ${CFCPP_TOOL_SYMLINKS})
  add_custom_command(TARGET cfcpp POST_BUILD
    COMMAND "${CMAKE_COMMAND}" -E create_symlink cfcpp "$<TARGET_FILE_DIR:cfcpp>/${_tool}"
  )
endforeach()
add_custom_command(TARGET cfcpp POST_BUILD
  COMMAND "${CMAKE_COMMAND}" -E copy_if_different "${CMAKE_SOURCE_DIR}/scripts/sysroot.py" "$<TARGET_FILE_DIR:cfcpp>/cfcpp-sysroot"
  COMMAND "${CMAKE_COMMAND}" -E copy_if_different "${CMAKE_SOURCE_DIR}/scripts/verify.py" "$<TARGET_FILE_DIR:cfcpp>/cfcpp-verify"
  COMMAND chmod 755 "$<TARGET_FILE_DIR:cfcpp>/cfcpp-sysroot" "$<TARGET_FILE_DIR:cfcpp>/cfcpp-verify"
)

add_executable(embedding tests/embedding.cpp)
set_target_properties(embedding PROPERTIES CXX_SCAN_FOR_MODULES OFF)
target_compile_options(embedding PRIVATE ${CFCPP_WARNINGS})
target_link_libraries(embedding PRIVATE cfcpp_core)

add_executable(providers tests/providers.cpp src/tools/files.cpp)
set_target_properties(providers PROPERTIES CXX_SCAN_FOR_MODULES OFF)
target_compile_options(providers PRIVATE ${CFCPP_WARNINGS})
target_link_libraries(providers PRIVATE cfcpp_core)

add_executable(wire tests/wire.c)
target_link_libraries(wire PRIVATE cfcpp_core Threads::Threads)

if(CFCPP_BUILD_MODULES)
  add_library(cfcpp_base_modules STATIC)
  target_sources(cfcpp_base_modules
    PUBLIC
      FILE_SET CXX_MODULES FILES
        src/base/cfcpp.base-core.cppm
        src/base/cfcpp.base-project.cppm
        src/base/cfcpp.base-observe.cppm
        src/base/cfcpp.base.cppm
  )
  target_compile_options(cfcpp_base_modules PRIVATE ${CFCPP_WARNINGS})
  target_link_libraries(cfcpp_base_modules PUBLIC cfcpp_core)

  add_library(cfcpp_ir_modules STATIC)
  target_sources(cfcpp_ir_modules
    PUBLIC
      FILE_SET CXX_MODULES FILES
        src/ir/cfcpp.ir-model.cppm
        src/ir/cfcpp.ir-analysis.cppm
        src/ir/cfcpp.ir-vm.cppm
        src/ir/cfcpp.ir.cppm
  )
  target_compile_options(cfcpp_ir_modules PRIVATE ${CFCPP_WARNINGS})
  target_link_libraries(cfcpp_ir_modules PUBLIC cfcpp_base_modules)

  add_library(cfcpp_front_modules STATIC)
  target_sources(cfcpp_front_modules
    PUBLIC
      FILE_SET CXX_MODULES FILES
        src/front/cfcpp.front-pp.cppm
        src/front/cfcpp.front-ast.cppm
        src/front/cfcpp.front-reflection.cppm
        src/front/cfcpp.front-odr.cppm
        src/front/cfcpp.front-parser.cppm
        src/front/cfcpp.front-modules.cppm
        src/front/cfcpp.front-lower.cppm
        src/front/cfcpp.front.cppm
  )
  target_compile_options(cfcpp_front_modules PRIVATE ${CFCPP_WARNINGS})
  target_link_libraries(cfcpp_front_modules PUBLIC cfcpp_ir_modules)

  add_library(cfcpp_tools_modules STATIC
    src/tools/files.cpp
    src/tools/link.cpp
    src/tools/services.cpp
    src/tools/process.cpp
  )
  set_source_files_properties(
    src/tools/files.cpp
    src/tools/link.cpp
    src/tools/services.cpp
    src/tools/process.cpp
    PROPERTIES CXX_SCAN_FOR_MODULES OFF
  )
  target_sources(cfcpp_tools_modules
    PUBLIC
      FILE_SET CXX_MODULES FILES
        src/tools/cfcpp.tools-fs.cppm
        src/tools/cfcpp.tools-link.cppm
        src/tools/cfcpp.tools.cppm
  )
  target_compile_options(cfcpp_tools_modules PRIVATE ${CFCPP_WARNINGS})
  target_link_libraries(cfcpp_tools_modules PUBLIC cfcpp_backend_modules)

  add_library(cfcpp_backend_modules STATIC)
  target_sources(cfcpp_backend_modules
    PUBLIC
      FILE_SET CXX_MODULES FILES
        src/backend/cfcpp.backend-object.cppm
        src/backend/cfcpp.backend-codegen.cppm
        src/backend/cfcpp.backend.cppm
  )
  target_compile_options(cfcpp_backend_modules PRIVATE ${CFCPP_WARNINGS})
  target_link_libraries(cfcpp_backend_modules PUBLIC cfcpp_ir_modules cfcpp_backend)

  add_library(cfcpp_engine_modules STATIC)
  target_sources(cfcpp_engine_modules
    PUBLIC
      FILE_SET CXX_MODULES FILES
        src/engine/cfcpp-engine.cppm
        src/engine/cfcpp-protocol.cppm
        src/engine/cfcpp.cppm
  )
  target_compile_options(cfcpp_engine_modules PRIVATE ${CFCPP_WARNINGS})
  target_link_libraries(cfcpp_engine_modules PUBLIC cfcpp_ir_modules)

  add_library(cfcpp_modules INTERFACE)
  target_link_libraries(cfcpp_modules INTERFACE
    cfcpp_base_modules
    cfcpp_ir_modules
    cfcpp_front_modules
    cfcpp_backend_modules
    cfcpp_engine_modules
  )

  add_executable(embedding_module tests/embedding_module.cpp)
  target_compile_options(embedding_module PRIVATE ${CFCPP_WARNINGS})
  target_link_libraries(embedding_module PRIVATE cfcpp_engine_modules)

  add_executable(backend_module tests/backend_module.cpp)
  target_compile_options(backend_module PRIVATE ${CFCPP_WARNINGS})
  target_link_libraries(backend_module PRIVATE cfcpp_backend_modules)

  add_executable(frontend_module tests/frontend_module.cpp)
  target_compile_options(frontend_module PRIVATE ${CFCPP_WARNINGS})
  target_link_libraries(frontend_module PRIVATE
    cfcpp_front_modules
    cfcpp_engine_modules
    cfcpp_tools_modules
  )

  add_executable(providers_module tests/providers_module.cpp)
  target_compile_options(providers_module PRIVATE ${CFCPP_WARNINGS})
  target_link_libraries(providers_module PRIVATE
    cfcpp_front_modules
    cfcpp_engine_modules
    cfcpp_tools_modules
  )

  add_executable(reflection_module tests/reflection_module.cpp)
  target_compile_options(reflection_module PRIVATE ${CFCPP_WARNINGS})
  target_link_libraries(reflection_module PRIVATE
    cfcpp_front_modules
    cfcpp_engine_modules
  )

  add_executable(native_module tests/native_module.cpp)
  target_compile_options(native_module PRIVATE ${CFCPP_WARNINGS})
  target_link_libraries(native_module PRIVATE
    cfcpp_front_modules
    cfcpp_tools_modules
  )

  add_executable(pipeline_module tests/pipeline_module.cpp)
  target_compile_options(pipeline_module PRIVATE ${CFCPP_WARNINGS})
  target_link_libraries(pipeline_module PRIVATE cfcpp_modules)
endif()

enable_testing()
add_test(NAME embedding COMMAND embedding)
if(CFCPP_BUILD_MODULES)
  add_test(NAME embedding_module COMMAND embedding_module)
  add_test(NAME backend_module COMMAND backend_module)
  add_test(NAME frontend_module COMMAND frontend_module)
  add_test(NAME providers_module COMMAND providers_module WORKING_DIRECTORY "${CMAKE_SOURCE_DIR}")
  add_test(NAME reflection_module COMMAND reflection_module WORKING_DIRECTORY "${CMAKE_SOURCE_DIR}")
  add_test(NAME native_module COMMAND native_module WORKING_DIRECTORY "${CMAKE_SOURCE_DIR}")
  add_test(NAME pipeline_module COMMAND pipeline_module)
endif()
if(Python3_Interpreter_FOUND)
  add_test(
    NAME protocol
    COMMAND "${Python3_EXECUTABLE}" "${CMAKE_SOURCE_DIR}/tests/protocol.py"
      --bin "$<TARGET_FILE_DIR:cfcpp>"
      --consumer "$<TARGET_FILE:wire>"
  )
  add_test(
    NAME modules
    COMMAND "${Python3_EXECUTABLE}" "${CMAKE_SOURCE_DIR}/tests/run.py"
      "$<TARGET_FILE_DIR:cfcpp>" Modules
  )
  add_test(
    NAME incremental
    COMMAND "${Python3_EXECUTABLE}" "${CMAKE_SOURCE_DIR}/tests/run.py"
      "$<TARGET_FILE_DIR:cfcpp>" Incremental
  )
endif()
