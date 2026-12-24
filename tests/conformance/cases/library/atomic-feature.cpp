/* cf-test
purpose = "Expose C++26 constant evaluation, min and max, qualified references and reductions."
clauses = ["version.syn", "atomics.syn"]
mode = "run"
result = 42
years = [26]
*/
#include <version>
static_assert(__cpp_lib_constexpr_atomic == 202411L);
static_assert(__cpp_lib_atomic_min_max == 202506L);
static_assert(__cpp_lib_atomic_reductions == 202506L);
#include <atomic>
static_assert(__cpp_lib_atomic_ref == 202603L);
static_assert(__cpp_lib_atomic_flag_test == 201907L);
int main() { return 42; }
