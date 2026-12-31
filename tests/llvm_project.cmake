# Loaded by LLVM's project() after CMake has enabled C and C++.
# The cl C compiler sets MSVC in this directory. LLVM uses that value
# for C++ options too, including /GR- and /EHs-c-.
if(CMAKE_CXX_COMPILER_ID STREQUAL "cfcpp" AND CMAKE_C_COMPILER_ID STREQUAL "MSVC")
  set(MSVC FALSE)

  # CheckAtomic only probes GCC-compatible and XL C++ drivers after its
  # MSVC branch. ORC treats an unset 64-bit result as a dependency on
  # libatomic. Test the selected C++ mode with the actual executable linker.
  include(CheckCXXSourceCompiles)
  function(cfcpp_llvm_check_atomics)
    set(CMAKE_TRY_COMPILE_TARGET_TYPE EXECUTABLE)
    check_cxx_source_compiles([=[
      #include <atomic>
      std::atomic<char> a{0};
      std::atomic<short> b{0};
      std::atomic<int> c{0};
      int main() { return ++a + ++b + ++c != 3; }
    ]=] HAVE_CXX_ATOMICS_WITHOUT_LIB)
    check_cxx_source_compiles([=[
      #include <atomic>
      #include <cstdint>
      std::atomic<std::uint64_t> counter{0};
      int main() {
        counter.fetch_add(1, std::memory_order_relaxed);
        return counter.load(std::memory_order_relaxed) != 1;
      }
    ]=] HAVE_CXX_ATOMICS64_WITHOUT_LIB)
  endfunction()
  cfcpp_llvm_check_atomics()

  # LLVM appends GNU section switches to CMAKE_C_FLAGS and CMAKE_CXX_FLAGS
  # together. Translate only the two standalone switches passed to cl.
  function(cfcpp_llvm_c_sections name access value file stack)
    if(access STREQUAL "MODIFIED_ACCESS" AND value MATCHES "-f(function|data)-sections")
      string(REGEX REPLACE "(^|[ \t])-ffunction-sections([ \t]|$)" "\\1/Gy\\2" flags "${value}")
      string(REGEX REPLACE "(^|[ \t])-fdata-sections([ \t]|$)" "\\1/Gw\\2" flags "${flags}")
      set("${name}" "${flags}" PARENT_SCOPE)
    endif()
  endfunction()
  variable_watch(CMAKE_C_FLAGS cfcpp_llvm_c_sections)

  # Host.cpp calls the GNU x86 interface, but only includes its header
  # for __GNUC__ or __clang__. Keep the compiler identity intact.
  function(cfcpp_llvm_x86_headers)
    if(TARGET LLVMTargetParser)
      set_property(SOURCE "${LLVM_MAIN_SRC_DIR}/lib/TargetParser/Host.cpp"
                   TARGET_DIRECTORY LLVMTargetParser APPEND
                   PROPERTY COMPILE_OPTIONS -include cpuid.h)
    endif()
  endfunction()
  cmake_language(DEFER CALL cfcpp_llvm_x86_headers)
endif()
