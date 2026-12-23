/* cf-test
purpose = "Check list removal and nonmember erasure feature macros."
clauses = ["forward.list.syn"]
mode = "run"
result = 42
hosted = true
*/
#include <forward_list>
#include <iterator>
#include <type_traits>
#include <utility>
#include <version>
static_assert(__cpp_lib_list_remove_return_type >= 201806L);
static_assert(__cpp_lib_erase_if >= 202002L);
int main() { return 42; }
