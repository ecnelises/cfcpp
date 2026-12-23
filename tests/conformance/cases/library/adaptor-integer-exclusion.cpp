/* cf-test
purpose = "Exclude integer arguments from iterator pair constructors."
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
static_assert(!std::is_constructible_v<std::queue<int>, int, int>);
static_assert(!std::is_constructible_v<std::stack<int>, int, int>);
static_assert(!std::is_constructible_v<std::priority_queue<int>, int, int>);
int main() { return 42; }
