/* cf-test
purpose = "Report the mdspan and aligned accessor features in the corresponding language modes."
clauses = ["mdspan.syn", "version.syn"]
mode = "run"
result = 42
years = [23, 26]
hosted = true
*/
#include <version>
#if __cplusplus >= 202603L
static_assert(__cpp_lib_mdspan == 202406L);
static_assert(__cpp_lib_aligned_accessor == 202411L);
static_assert(__cpp_lib_submdspan == 202603L);
static_assert(__cpp_lib_freestanding_mdspan == 202311L);
#else
static_assert(__cpp_lib_mdspan == 202207L);
#if defined(__cpp_lib_aligned_accessor) || defined(__cpp_lib_submdspan)
#error C++26 accessor available too early
#endif
#endif
#include <mdspan>
int main() { return 42; }
