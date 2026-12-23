/* cf-test
purpose = "Verify priority queue type aliases and access signatures."
clauses = ["priqueue.overview"]
mode = "run"
result = 42
hosted = true
*/
#include <queue>
#include <stack>
#include <type_traits>
#include <deque>
#include <functional>
#include <utility>
#include <vector>
#include <memory>
using Q = std::priority_queue<int>;
static_assert(std::is_same_v<Q::container_type, std::vector<int>>);
static_assert(std::is_same_v<Q::value_compare, std::less<int>>);
static_assert(std::is_same_v<decltype(std::declval<Q &>().top()), const int &>);
static_assert(std::is_void_v<decltype(std::declval<Q &>().emplace(1))>);
int main() { return 42; }
