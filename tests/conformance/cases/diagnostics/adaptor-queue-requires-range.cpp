/* cf-test
purpose = "Exclude a scalar argument from queue range insertion."
clauses = ["queue.mod"]
mode = "diagnose"
code = "E.overload.none"
years = [23,26]
reference_requires = {__cpp_lib_containers_ranges = 202202}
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
  std::queue<int> q;
  q.push_range(42); // cf-fail
}
