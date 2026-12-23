/* cf-test
purpose = "Verify iterator category and one-way const conversion."
clauses = ["forward.list.iter"]
mode = "run"
result = 42
hosted = true
[cxx20]
clauses = ["forwardlist.iter"]
*/
#include <forward_list>
#include <iterator>
#include <type_traits>
#include <utility>
using L = std::forward_list<int>;
static_assert(std::forward_iterator<L::iterator>);
static_assert(std::forward_iterator<L::const_iterator>);
static_assert(!std::bidirectional_iterator<L::iterator>);
static_assert(std::is_convertible_v<L::iterator, L::const_iterator>);
static_assert(!std::is_convertible_v<L::const_iterator, L::iterator>);
int main() { return 42; }
