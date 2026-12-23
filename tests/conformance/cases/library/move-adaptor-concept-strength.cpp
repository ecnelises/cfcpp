/* cf-test
purpose = "Promote the iterator concept and return a const reference to the base since C++23"
clauses = ["move.iterator","move.iter.op.conv"]
mode = "run"
result = 42
hosted = true
years = [23,26]
*/
#include <iterator>
using M = std::move_iterator<int *>;
static_assert(std::random_access_iterator<M>);
static_assert(
    std::same_as<decltype(std::declval<const M &>().base()), int *const &>);
static_assert(noexcept(std::declval<const M &>().base()));
int main() { return 42; }
