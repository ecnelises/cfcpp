/* cf-test
purpose = "Observe a mutable mapped value and an immutable key."
clauses = ["map.overview","associative.reqmts"]
mode = "run"
result = 42
hosted = true
*/
#include <map>
#include <type_traits>
#include <iterator>
#include <utility>
using M = std::map<int, long>;
static_assert(std::is_same_v<M::value_type, std::pair<const int, long>>);
static_assert(
    std::is_same_v<decltype(*std::declval<M &>().begin()), M::value_type &>);
static_assert(std::bidirectional_iterator<M::const_iterator>);
int main() { return 42; }
