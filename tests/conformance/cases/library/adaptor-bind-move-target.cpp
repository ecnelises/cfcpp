/* cf-test
purpose = "An rvalue-qualified callable is forwarded as an rvalue with its owned state"
clauses = ["func.bind.partial","func.require"]
mode = "run"
result = 42
hosted = true
[cxx20]
clauses = ["func.bind.front","func.require"]
*/
#include <functional>
#include <memory>
struct Op {
  std::unique_ptr<int> k;
  int operator()(int x) && { return *k + x; }
};
int main() {
  auto f = std::bind_front(Op{std::make_unique<int>(40)});
  return std::move(f)(2);
}
