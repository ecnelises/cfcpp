/* cf-test
purpose = "Maintain exclusive ownership across a list move."
clauses = ["list.cons"]
mode = "run"
result = 42
hosted = true
*/
#include <list>
#include <iterator>
#include <type_traits>
#include <utility>
#include <memory>
int main() {
  std::list<std::unique_ptr<int>> xs;
  xs.push_back(std::make_unique<int>(20));
  xs.emplace_front(new int(22));
  auto b = std::move(xs);
  return *b.front() + *b.back();
}
