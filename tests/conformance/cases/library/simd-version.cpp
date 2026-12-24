/* cf-test
purpose = "Publish each SIMD feature-test macro only in C++26."
clauses = ["support.limits.general"]
mode = "run"
result = 42
hosted = true
*/
#include <version>
#if __cplusplus >= 202603L
static_assert(__cpp_lib_simd == 202603L);
static_assert(__cpp_lib_simd_complex == 202502L);
static_assert(__cpp_lib_simd_permutations == 202506L);
#elif defined(__cpp_lib_simd) || defined(__cpp_lib_simd_complex) ||            \
    defined(__cpp_lib_simd_permutations)
#error unexpected SIMD macro
#endif
int main() { return 42; }
