/* cf-test
purpose = "Check C++20 ordered container feature macros from the version header."
clauses = ["version.syn"]
mode = "run"
result = 42
hosted = true
*/
#include <version>
static_assert(__cpp_lib_generic_associative_lookup >= 201304L);
static_assert(__cpp_lib_node_extract >= 201606L);
static_assert(__cpp_lib_erase_if >= 202002L);
static_assert(__cpp_lib_map_try_emplace >= 201411L);
int main() { return 42; }
