/* cf-test
purpose = "Match the allocator value type to the forward list element."
clauses = ["forward.list.syn","container.requirements.general"]
mode = "diagnose"
code = "E.static_assert"
*/
#include <list>
#include <forward_list>
#include <iterator>
#include <type_traits>
#include <utility>
#include <memory>
int main() { std::forward_list<int, std::allocator<long>> l; } // cf-fail
