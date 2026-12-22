/* cf-test
purpose = "Smart pointers to unbounded arrays hash the stored element pointer"
clauses = ["util.smartptr.hash"]
mode = "run"
result = 42
hosted = true
*/
#include <functional>
#include <memory>
int main() {
  auto u = std::make_unique<int[]>(4);
  auto s = std::make_shared<int[]>(4);
  auto h = std::hash<int *>{};
  return std::hash<decltype(u)>{}(u) == h(u.get()) &&
                 std::hash<decltype(s)>{}(s) == h(s.get())
             ? 42
             : 0;
}
