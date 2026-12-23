/* cf-test
purpose = "Check C++20 ordered container feature macros from the set header."
clauses = ["associative.set.syn"]
mode = "run"
result = 42
hosted = true
*/
#include <set>
static_assert(__cpp_lib_generic_associative_lookup >= 201304L);
static_assert(__cpp_lib_node_extract >= 201606L);
static_assert(__cpp_lib_erase_if >= 202002L);
int main() { return 42; }
