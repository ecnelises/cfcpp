/* cf-test
purpose = "Unique and shared pointers hash the stored raw pointer"
clauses = ["util.smartptr.hash"]
mode = "run"
result = 42
hosted = true
*/
#include <functional>
#include <memory>
int main() {
  auto u = std::make_unique<int>(42);
  auto p = std::make_shared<int>(3);
  auto h = std::hash<int *>{};
  return h(u.get()) == std::hash<decltype(u)>{}(u) &&
                 h(p.get()) == std::hash<decltype(p)>{}(p)
             ? 42
             : 1;
}
