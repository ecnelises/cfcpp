/* cf-test
purpose = "Compare stacks by their underlying containers."
clauses = ["stack.ops"]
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
int main() {
  std::stack<int> x, y;
  x.push(20);
  y.push(22);
  return x < y && x != y && (x <=> y) < 0 ? 42 : 1;
}
