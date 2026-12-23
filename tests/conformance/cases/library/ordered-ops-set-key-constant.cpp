/* cf-test
purpose = "Observe constant keys through bidirectional set iterators."
clauses = ["set.overview","associative.reqmts"]
mode = "run"
result = 42
hosted = true
*/
#include <set>
#include <type_traits>
#include <iterator>
using S = std::set<int>;
static_assert(
    std::is_same_v<decltype(*std::declval<S &>().begin()), const int &>);
static_assert(std::bidirectional_iterator<S::iterator>);
int main() { return 42; }
