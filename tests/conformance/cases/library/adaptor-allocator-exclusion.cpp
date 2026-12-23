/* cf-test
purpose = "Reject arguments incompatible with the underlying allocator."
clauses = ["container.adaptors.general"]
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
struct A {};
static_assert(!std::is_constructible_v<std::queue<int>, A>);
static_assert(!std::is_constructible_v<std::stack<int>, A>);
static_assert(!std::is_constructible_v<std::priority_queue<int>, A>);
int main() { return 42; }
