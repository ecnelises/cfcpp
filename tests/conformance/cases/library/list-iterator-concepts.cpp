/* cf-test
purpose = "Check bidirectional and const iterator requirements."
clauses = ["list.overview"]
mode = "run"
result = 42
hosted = true
*/
#include <list>
#include <iterator>
#include <type_traits>
#include <utility>
using L = std::list<int>;
static_assert(std::bidirectional_iterator<L::iterator>);
static_assert(std::bidirectional_iterator<L::const_iterator>);
static_assert(!std::random_access_iterator<L::iterator>);
static_assert(std::is_convertible_v<L::iterator, L::const_iterator>);
static_assert(!std::is_convertible_v<L::const_iterator, L::iterator>);
int main() { return 42; }
