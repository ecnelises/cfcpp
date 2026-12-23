/* cf-test
purpose = "Check C++23 ordered container feature macros from the set header."
clauses = ["associative.set.syn"]
mode = "run"
result = 42
hosted = true
years = [23,26]
reference_requires = {__cpp_lib_associative_heterogeneous_erasure = 202110}
*/
#include <set>
static_assert(__cpp_lib_associative_heterogeneous_erasure >= 202110L);
int main() { return 42; }
