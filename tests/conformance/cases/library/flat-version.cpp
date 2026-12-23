/* cf-test
purpose = "Report flat adaptor and constant evaluation features for each language mode."
clauses = ["flat.set.syn", "flat.map.syn"]
mode = "run"
result = 42
years = [23, 26]
hosted = true
*/
#include <version>
#if __cplusplus >= 202603L
static_assert(__cpp_lib_flat_map == 202511L && __cpp_lib_flat_set == 202511L);
static_assert(__cpp_lib_constexpr_flat_map == 202502L &&
              __cpp_lib_constexpr_flat_set == 202502L);
#else
static_assert(__cpp_lib_flat_map == 202207L && __cpp_lib_flat_set == 202207L);
#if defined(__cpp_lib_constexpr_flat_map) ||                                   \
    defined(__cpp_lib_constexpr_flat_set)
#error premature constant evaluation support
#endif
#endif
#include <flat_map>
#include <flat_set>
int main() { return 42; }
