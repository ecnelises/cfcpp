/* cf-test
purpose = "Moving a binder forwards ownership of a stored argument and an lvalue call is disabled"
clauses = ["func.bind.partial","func.require"]
mode = "run"
result = 42
hosted = true
[cxx20]
clauses = ["func.bind.front","func.require"]
*/
#include <functional>
#include <memory>
int main() {
  auto f = std::bind_front([](std::unique_ptr<int> p) { return *p; },
                           std::make_unique<int>(42));
  static_assert(!std::is_invocable_v<decltype(f) &>);
  return std::move(f)();
}
