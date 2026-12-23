/* cf-test
purpose = "Expose the advertised numeric features only in their specified language editions."
clauses = ["version.syn","numeric.ops.overview"]
mode = "constexpr"
*/
#include <numeric>
static_assert(__cpp_lib_constexpr_numeric == 201911L);
static_assert(__cpp_lib_gcd_lcm == 201606L);
static_assert(__cpp_lib_interpolate == 201902L);
#if __cplusplus >= 202302L
static_assert(__cpp_lib_ranges_iota == 202202L);
#elif defined(__cpp_lib_ranges_iota)
#error ranges iota requires C++23
#endif
#if __cplusplus >= 202603L
static_assert(__cpp_lib_saturation_arithmetic == 202603L);
#elif defined(__cpp_lib_saturation_arithmetic)
#error saturation arithmetic requires C++26
#endif
