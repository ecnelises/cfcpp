# A Git archive expands the archive-revision.txt marker. Never take a revision from an
# unrelated repository in an ancestor of an unpacked source tree.
function(cfcpp_write_revision)
  if(EXISTS "${CMAKE_CURRENT_FUNCTION_LIST_DIR}/../.git")
    execute_process(
      COMMAND git rev-parse --verify HEAD
      WORKING_DIRECTORY "${CMAKE_CURRENT_FUNCTION_LIST_DIR}/.."
      OUTPUT_VARIABLE revision OUTPUT_STRIP_TRAILING_WHITESPACE
      ERROR_QUIET RESULT_VARIABLE status
    )
    if(NOT status EQUAL 0)
      set(revision "unknown")
    endif()
  else()
    file(READ "${CMAKE_CURRENT_FUNCTION_LIST_DIR}/archive-revision.txt" revision)
    string(STRIP "${revision}" revision)
  endif()
  if(NOT revision MATCHES "^[0-9a-f]+$")
    set(revision "unknown")
  endif()
  file(CONFIGURE OUTPUT "${CFCPP_REVISION_HEADER}"
       CONTENT "#define CFCPP_REVISION \"@revision@\"\n" @ONLY)
endfunction()

if(CMAKE_SCRIPT_MODE_FILE)
  cfcpp_write_revision()
else()
  set(CFCPP_REVISION_HEADER "${CMAKE_BINARY_DIR}/generated/revision.hpp")
  cfcpp_write_revision()
  # git commit, checkout, packed refs and linked worktrees can all
  # change HEAD without touching a CMake input. Recheck at build time.
  # file(CONFIGURE) keeps the previous timestamp for unchanged content.
  add_custom_target(cfcpp_revision
    COMMAND "${CMAKE_COMMAND}" "-DCFCPP_REVISION_HEADER=${CFCPP_REVISION_HEADER}"
            -P "${CMAKE_CURRENT_LIST_FILE}"
    BYPRODUCTS "${CFCPP_REVISION_HEADER}"
    VERBATIM
  )
endif()
