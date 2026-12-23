/* cf-test
purpose = "Check both C++26 constexpr list feature macros."
clauses = ["forward.list.syn"]
mode = "run"
result = 42
hosted = true
years = [26]
*/
#include <forward_list>
#include <iterator>
#include <type_traits>
#include <utility>
#include <version>
static_assert(__cpp_lib_constexpr_list >= 202502L);
static_assert(__cpp_lib_constexpr_forward_list >= 202502L);
int main() { return 42; }
