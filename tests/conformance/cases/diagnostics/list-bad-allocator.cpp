/* cf-test
purpose = "Match the allocator value type to the list element."
clauses = ["list.overview","container.requirements.general"]
mode = "diagnose"
code = "E.static_assert"
*/
#include <list>
#include <forward_list>
#include <iterator>
#include <type_traits>
#include <utility>
#include <memory>
int main() { std::list<int, std::allocator<long>> l; } // cf-fail
