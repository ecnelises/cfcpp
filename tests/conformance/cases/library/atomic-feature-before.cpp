/* cf-test
purpose = "Omit reduction, extremum and constexpr macros before C++26."
clauses = ["version.syn", "atomics.syn"]
mode = "run"
result = 42
years = [20, 23]
*/
#include <atomic>
#include <version>
#if defined(__cpp_lib_constexpr_atomic) ||                                     \
    defined(__cpp_lib_atomic_reductions) || defined(__cpp_lib_atomic_min_max)
#error premature feature
#endif
static_assert(__cpp_lib_atomic_ref == 201806L);
static_assert(__cpp_lib_atomic_value_initialization == 201911L);
static_assert(__cpp_lib_atomic_float == 201711L);
int main() { return 42; }
