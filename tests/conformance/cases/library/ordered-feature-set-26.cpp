/* cf-test
purpose = "Check C++26 ordered container feature macros from the set header."
clauses = ["associative.set.syn"]
mode = "run"
result = 42
hosted = true
years = [26]
*/
#include <set>
static_assert(__cpp_lib_associative_heterogeneous_insertion >= 202306L);
static_assert(__cpp_lib_constexpr_set >= 202502L);
int main() { return 42; }
